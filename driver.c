// One request at a time per session. Only read result memory after bq_ready acquires it.
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdatomic.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#include <winsqlite/winsqlite3.h>
#define symbol GetProcAddress
#define library(name) LoadLibraryExA(name,NULL,LOAD_LIBRARY_SEARCH_DEFAULT_DIRS)
#else
#include <sqlite3.h>
#include <pthread.h>
#include <dlfcn.h>
#define symbol dlsym
#define library(name) dlopen(name,RTLD_LOCAL|RTLD_NOW)
#endif

#include "native/session.h"
void bq_more(void){has_more=1;}
int32_t bq_is_null(uint64_t i){return i<65536 && nulls[i];}
static void fail(const char *message) {
    snprintf(error,sizeof error,"%s",message ? message : "Database error");
}
#include "native/install.h"
#include "native/export.h"
#include "native/images.h"
static void put(size_t i,const char *s) {
    if (*error) return;
    if(i<65536)nulls[i]=!s;
    if (!s) s="NULL";
    size_t n=strlen(s)+1;
    if (i>=CELLS || n>sizeof arena-used) {
        fail("Result exceeds preview memory. Select fewer or smaller columns.");
        return;
    }
    cells[i]=(uint32_t)used;
    memcpy(arena+used,s,n);
    used+=n;
}
static void put_type(size_t i,const char *name) {
    if(i<TYPED)snprintf(cur->types[i],sizeof cur->types[i],"%s",name?name:"");
}
static void sqlite_query(void) {
    sqlite3_stmt *q=NULL;
    const char *tail;
    if(sqlite3_prepare_v2(db,sql,-1,&q,&tail)!=SQLITE_OK){fail(sqlite3_errmsg(db));return;}
    if(!q){fail("Enter a statement.");return;}
    if(tail[strspn(tail," \r\n\t;")]) {
        fail("Run one statement at a time.");sqlite3_finalize(q);return;
    }
    width=sqlite3_column_count(q);
    for(unsigned i=0;i<width;i++){
        put(i,sqlite3_column_name(q,i));
        put_type(i,sqlite3_column_decltype(q,i));
    }
    int rc;
    while((rc=sqlite3_step(q))==SQLITE_ROW) {
        if(height==10000){fail("Add LIMIT to preview up to 10,000 rows.");break;}
        for(unsigned i=0;i<width;i++){
            const char *value=sqlite3_column_type(q,i)==SQLITE_BLOB?"[BLOB]":(const char*)sqlite3_column_text(q,i);
            if(value && sqlite3_column_type(q,i)==SQLITE_TEXT && strlen(value)!=(size_t)sqlite3_column_bytes(q,i))value="[binary]";
            put((height+1)*width+i,value);
        }
        if(*error)break;
        height++;
    }
    if(rc!=SQLITE_DONE && !*error) fail(sqlite3_errmsg(db));
    sqlite3_finalize(q);
}

// Optional system libpq. No server driver is loaded for SQLite users.
#define PQ_API(X) \
 X(void*,PQconnectdbParams,(const char*const*,const char*const*,int)) X(int,PQstatus,(void*)) X(void,PQfinish,(void*)) \
 X(char*,PQerrorMessage,(void*)) X(int,PQsetSingleRowMode,(void*)) X(void*,PQgetResult,(void*)) X(int,PQsendQueryParams,(void*,const char*,int,const unsigned*,const char*const*,const int*,const int*,int)) \
 X(int,PQresultStatus,(void*)) X(int,PQnfields,(void*)) X(int,PQntuples,(void*)) \
 X(void*,PQgetCancel,(void*)) X(int,PQcancel,(void*,char*,int)) X(void,PQfreeCancel,(void*)) X(unsigned,PQftype,(void*,int)) \
 X(char*,PQfname,(void*,int)) X(int,PQgetisnull,(void*,int,int)) X(char*,PQgetvalue,(void*,int,int)) X(void,PQclear,(void*))
#define DECLARE(t,n,a) static t (*n)a;
PQ_API(DECLARE)
static int find_pg(void){
    static void *lib;
    if(!lib){
#ifdef __APPLE__
        lib=library("/opt/homebrew/opt/libpq/lib/libpq.5.dylib");
        if(!lib)lib=library("/usr/local/opt/libpq/lib/libpq.5.dylib");
#elif defined(_WIN32)
        lib=library("libpq.dll");
#else
        lib=library("libpq.so.5");
#endif
    }
    if(!lib)lib=auto_client("pg");
    if(!lib)return 0;
#define LOAD(t,n,a) n=(t(*)a)symbol(lib,#n);if(!n)return 0;
    PQ_API(LOAD)
    return 1;
}
static int load_pg(void){
    lock_clients();
    int found=find_pg();
    unlock_clients();
    return found;
}
static const char *pg_type(unsigned oid){
    switch(oid){
        case 16:return "boolean";case 17:return "bytea";case 20:return "bigint";case 21:return "smallint";
        case 23:return "integer";case 25:return "text";case 26:return "oid";case 114:return "json";
        case 700:return "real";case 701:return "double";case 1042:return "char";case 1043:return "varchar";
        case 1082:return "date";case 1083:return "time";case 1114:return "timestamp";case 1184:return "timestamptz";
        case 1186:return "interval";case 1700:return "numeric";case 2950:return "uuid";case 3802:return "jsonb";
        case 1007:return "integer[]";case 1009:return "text[]";case 1016:return "bigint[]";default:return "";
    }
}
static void postgres_query(void) {
    if(!PQsendQueryParams(pg,sql,0,NULL,NULL,NULL,NULL,0)){
        fail(PQerrorMessage(pg));return;
    }
    PQsetSingleRowMode(pg);
    void *r;
    while((r=PQgetResult(pg))){
        int status=PQresultStatus(r);
        if(status==3 || status==4 || status==8){
            PQclear(r);PQfinish(pg);pg=NULL;
            fail("COPY streams require a separate client. Reconnect to continue.");
            return;
        }
        if(status!=1 && status!=2 && status!=9)fail(PQerrorMessage(pg));
        if(!width && !*error){
            width=PQnfields(r);
            for(unsigned i=0;i<width;i++){put(i,PQfname(r,i));put_type(i,pg_type(PQftype(r,i)));}
        }
        for(int j=0;j<PQntuples(r) && !*error;j++){
            if(height==10000){fail("Add LIMIT to preview up to 10,000 rows.");break;}
            for(unsigned i=0;i<width;i++)
                put((height+1)*width+i,PQgetisnull(r,j,i)?NULL:PQgetvalue(r,j,i));
            height++;
        }
        PQclear(r);
    }
}
#include "mysql.h"
#include "bridge.h"
static void close_db(void) {
    if(my)mysql_close(my);
    my=NULL;
    if(db)sqlite3_close(db);
    if(pg)PQfinish(pg);
    pg=NULL;db=NULL;
}
static void connect_db(void) {
    if(engine==8){connect_my();return;}
    if(engine==2 || engine==7){
        if(!load_pg()){if(!*error)fail("Incompatible libpq.");return;}
        const char *keys[]={"connect_timeout","dbname","dbname",NULL};
        const char *values[]={"8",engine==2?address:pg_profile,engine==7?address:NULL,NULL};
        void *next=PQconnectdbParams(keys,values,1);
        if(!next || PQstatus(next)!=0){
            fail(next?PQerrorMessage(next):"Connection failed");
            if(next)PQfinish(next);
            return;
        }
        pg=next;db=NULL;my=NULL;return;
    }
    sqlite3 *next=NULL;
    int flags=SQLITE_OPEN_READWRITE | (engine==3 || engine==1 ? SQLITE_OPEN_CREATE:0);
    if(sqlite3_open_v2(engine==1?":memory:":address,&next,flags,NULL)!=SQLITE_OK) {
        fail(sqlite3_errmsg(next));sqlite3_close(next);return;
    }
    sqlite3_busy_timeout(next,2500);
    sqlite3_exec(next,"PRAGMA foreign_keys=ON",NULL,NULL,NULL);
    if(engine==1 && sqlite3_exec(next,
        "CREATE TABLE projects(id INTEGER PRIMARY KEY, name TEXT, owner TEXT, status TEXT, updated_at TEXT);"
        "CREATE TABLE users(id INTEGER PRIMARY KEY, name TEXT UNIQUE, email TEXT);"
        "INSERT INTO users VALUES(1,'Maya Chen','maya@example.com'),(2,'Sam Rivera','sam@example.com'),(3,'Alex Kim','alex@example.com');"
        "CREATE TABLE project_user(project_id INTEGER REFERENCES projects, user_id INTEGER REFERENCES users,is_lead INTEGER,PRIMARY KEY(project_id,user_id));"
        "CREATE TABLE sessions(id TEXT PRIMARY KEY,user_id INTEGER,last_activity TEXT);"
        "CREATE TABLE jobs(id INTEGER PRIMARY KEY,queue TEXT,attempts INTEGER);"
        "CREATE INDEX project_status ON projects(status);"
        "WITH RECURSIVE seq(n) AS (VALUES(1) UNION ALL SELECT n+1 FROM seq WHERE n<320)"
        " INSERT INTO projects SELECT n, printf('%s %03d',CASE n%5 WHEN 1 THEN 'Atlas' WHEN 2 THEN 'Orchard' WHEN 3 THEN 'Horizon' WHEN 4 THEN 'Harbor' ELSE 'Meridian' END,n),"
        "(SELECT name FROM users WHERE id=1+(n-1)%3),CASE n%4 WHEN 0 THEN 'Draft' WHEN 3 THEN 'In review' ELSE 'Active' END,datetime('2026-12-28 12:00','-'||(n*73)||' minutes') FROM seq;"
        "CREATE VIEW active_projects AS SELECT * FROM projects WHERE status='Active';",NULL,NULL,NULL)!=SQLITE_OK){
        fail(sqlite3_errmsg(next));sqlite3_close(next);return;
    }
    db=next;pg=NULL;my=NULL;
}
static uint64_t micros(void){
    struct timespec ts;
    timespec_get(&ts,TIME_UTC);
    return (uint64_t)ts.tv_sec*1000000+ts.tv_nsec/1000;
}
static TASK release(void *data){
    cur=data;
    stop_bridge(&active);
    close_db();
    if(cur==&first)memset(&first,0,sizeof first);
    else free(cur);
    return 0;
}
// Closing waits for the worker: whichever side takes `busy` last frees the session.
static void finish_request(void){
    Session *s=cur;
    atomic_store(&busy,0);
    if(atomic_load(&s->closed) && !atomic_exchange(&s->pending,1))release(s);
}
static TASK worker(void *data)
{
    cur=data;
    uint64_t start=micros();
    // Publish a connection only once the catalog read also succeeds.
    void *old_pg=pg;
    sqlite3 *old_db=db;
    void *old_my=my;
    int use_my=my!=NULL || (opening && engine==8);
    if(use_my && !load_my() && !*error)fail("Incompatible MySQL client.");
    int initialized=use_my && !*error && !mysql_thread_init();
    if(use_my && !initialized && !*error)fail("MySQL thread initialization failed.");
    if(!*error && opening && engine>=13){
        Bridge candidate={0};
        if(!launch(&candidate))fail("Could not start the native driver process.");
        else {
            exchange_grid(&candidate);
            if(*error)stop_bridge(&candidate);
            else {
                stop_bridge(&active);
                close_db();
                memset(pg_profile,0,sizeof pg_profile);
                active=candidate;
            }
        }
        goto done;
    }
    if(!opening && active.process){exchange_grid(&active);goto done;}
    if(opening && !*error)connect_db();
    if(!*error){
        if(pg)atomic_store(&cur->pg_cancel,PQgetCancel(pg));
        if(my)mysql_query_grid();
        else if(pg)postgres_query();
        else if(db && engine==-1){
            // A changed schema must never turn one cell edit into a bulk write.
            if(sqlite3_exec(db,"SAVEPOINT bq_cell",NULL,NULL,NULL)!=SQLITE_OK)
                fail(sqlite3_errmsg(db));
            else {
                sqlite_query();
                if(!*error && sqlite3_changes(db)!=1)
                    fail("Row changed. Discard and refresh.");
                if(*error)sqlite3_exec(db,"ROLLBACK TO bq_cell",NULL,NULL,NULL);
                if(sqlite3_exec(db,"RELEASE bq_cell",NULL,NULL,NULL)!=SQLITE_OK){
                    if(!*error)fail(sqlite3_errmsg(db));
                    sqlite3_exec(db,"ROLLBACK TO bq_cell; RELEASE bq_cell",NULL,NULL,NULL);
                }
            }
        }
        else if(db)sqlite_query();
        else fail("Open a connection first.");
    }
    if(engine==-1 && !*error){
        uint64_t changes=db?(uint64_t)sqlite3_changes(db):my?mysql_affected_rows(my):height;
        if(changes!=1)fail("Row changed or no change applied. Discard and refresh.");
    }
    if(opening && (my!=old_my || pg!=old_pg || db!=old_db)){
        if(*error){close_db();my=old_my;pg=old_pg;db=old_db;}
        else {
            stop_bridge(&active);
            if(old_my)mysql_close(old_my);
            if(old_db)sqlite3_close(old_db);
            if(old_pg)PQfinish(old_pg);
            if(engine==2)strcpy(pg_profile,address);
            if(!pg)memset(pg_profile,0,sizeof pg_profile);
        }
    }
done:
    if(initialized)mysql_thread_end();
    // A late cancel must not reach the next query on this connection.
    while(atomic_load(&cur->cancelling))rest();
    void *token=atomic_exchange(&cur->pg_cancel,NULL);
    if(token)PQfreeCancel(token);
    if(atomic_load(&cur->cancelled) && *error)fail(active.process || pg || db?"Stopped.":"Stopped. Reconnect to continue.");
    memset(address,0,sizeof address);
    elapsed=micros()-start;
    finish_request();
    return 0;
}
void bq_start(int32_t mode,const char *path,size_t n,const char *query,size_t len){
    if(atomic_exchange(&busy,1))return;
    has_more=0;width=height=used=elapsed=0;
    atomic_store(&cur->cancelled,0);
    memset(cur->types,0,sizeof cur->types);
    if(mode>=13 || (mode==0 && active.process))memset(nulls,0,sizeof nulls);
    error[0]=0;
    if(n>=sizeof address || len>=sizeof sql || (n && memchr(path,0,n))||memchr(query,0,len)){
        fail("Invalid or oversized connection or query.");atomic_store(&busy,0);return;
    }
    if(mode>0 && n)memcpy(address,path,n);
    address[n]=0;
    memcpy(sql,query,len);sql[len]=0;
    opening=mode>0;
    engine=mode;
    if(start_task(worker,cur))return;
    fail("Cannot start database thread.");atomic_store(&busy,0);
}
// The UI thread works with one session at a time. A slot is created on first use.
int32_t bq_select(int32_t slot){
    if(slot<0 || slot>=SESSIONS)return 0;
    if(!sessions[slot])sessions[slot]=calloc(1,sizeof(Session));
    if(!sessions[slot])return 0;
    cur=sessions[slot];
    return 1;
}
void bq_drop(int32_t slot){
    if(slot<0 || slot>=SESSIONS || !sessions[slot])return;
    Session *s=sessions[slot];
    sessions[slot]=NULL;
    if(cur==s)cur=NULL;
    atomic_store(&s->closed,1);
    if(!atomic_exchange(&s->pending,1) && !start_task(release,s))release(s);
}
static TASK send_cancel(void *data){
    Session *s=data;
    char reason[256];
    void *token=atomic_exchange(&s->pg_cancel,NULL);
    if(token){PQcancel(token,reason,sizeof reason);PQfreeCancel(token);}
    atomic_store(&s->cancelling,0);
    return 0;
}
// Returns zero when this kind of connection cannot stop a query midway.
int32_t bq_cancel(void){
    if(!atomic_load(&busy) || opening || my)return 0;
    if(atomic_exchange(&cur->cancelling,1))return 1;
    atomic_store(&cur->cancelled,1);
    if(db)sqlite3_interrupt(db);
    else if(pg && start_task(send_cancel,cur))return 1;
    else if(active.process)kill_bridge(&active);
    atomic_store(&cur->cancelling,0);
    return 1;
}
int32_t bq_ready(void){return !atomic_load(&busy);}
uint64_t bq_info(int32_t k){return k==0?width:k==1?height:k==3?has_more:elapsed;}
uint64_t bq_read(uint64_t i,char *dest,size_t n){
    if(i && (i>65536 || i>(height+1)*width || *error))return 0;
    const char *s=i==0?error:arena+cells[i-1];
    size_t len=strlen(s);
    if(len<=n)memcpy(dest,s,len);
    return len;
}
uint64_t bq_type(uint64_t i,char *dest,size_t n){
    size_t len=i<TYPED?strlen(cur->types[i]):0;
    if(len<=n)memcpy(dest,i<TYPED?cur->types[i]:"",len);
    return len;
}
void bq_demo(void){
    width=height=used=0;error[0]=0;engine=1;opening=1;
    strcpy(sql,"SELECT * FROM projects LIMIT 101");
    worker(cur);
}

#include "native/runtime.h"
