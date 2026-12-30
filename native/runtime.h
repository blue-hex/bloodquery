// The process runs a single Blood session. Reuse the same bounded result arena
// as the main application; keep client handles entirely inside the child.
#ifdef _WIN32
#include <fcntl.h>
#endif
static char *args[10];
static char *response;
static size_t response_size;
static void reset_response(void){
    free(response);response=NULL;response_size=0;
}
static size_t append_bytes(char *src,size_t size,size_t count,void *context){
    (void)context;
    size_t n=size*count;
    if(n>8388608-response_size){fail("Response too large. Narrow your query.");return 0;}
    char *next=realloc(response,response_size+n+1);
    if(!next){fail("Out of memory");return 0;}
    response=next;
    memcpy(next+response_size,src,n);
    response_size+=n;response[response_size]=0;
    return n;
}
static void respond(const char *s){append_bytes((char*)s,1,strlen(s),NULL);}
static int32_t input_code;
static FILE *output;
int32_t bq_next(void){
    if(!output){
#ifdef _WIN32
        _setmode(0,_O_BINARY);_setmode(1,_O_BINARY);
        output=_fdopen(_dup(1),"wb");_dup2(2,1);
#else
        output=fdopen(dup(1),"wb");dup2(2,1);
#endif
    }
    uint32_t h[3];
    if(!output || fread(h,1,sizeof h,stdin)!=sizeof h ||
        h[1]>=sizeof address || h[2]>=sizeof sql ||
        fread(address,1,h[1],stdin)!=h[1] || fread(sql,1,h[2],stdin)!=h[2])return -1;
    address[h[1]]=0;sql[h[2]]=0;
    error[0]=0;has_more=0;width=height=used=0;
    if(h[0])input_code=h[0];
    return h[0];
}
uint64_t bq_input(int32_t which,char *dest,size_t cap){
    const char *s=which==0?address:which==1?sql:which==2?response:error;
    size_t n=which==2?response_size:strlen(s);
    if(n && n<=cap)memcpy(dest,s,n);
    return n;
}
void bq_arg(int32_t slot,const char *s,size_t n){
    if(slot<0 || slot>=10 || n>8388608 || (n && memchr(s,0,n))){fail("Invalid native argument");return;}
    free(args[slot]);args[slot]=malloc(n+1);
    if(!args[slot]){fail("Allocation failed");return;}
    if(n)memcpy(args[slot],s,n);
    args[slot][n]=0;
}
void bq_grid(uint64_t w,uint64_t h){
    if(w>65536 || h>10000 || w*(h+1)>65536){fail("Preview limit exceeded");return;}
    width=w;height=h;
}
void bq_add(const char *s,size_t n){
    if(*error)return;
    if(n>=sizeof arena-used || (n && memchr(s,0,n))){fail("Preview too large or contains binary data");return;}
    if(n)memcpy(arena+used,s,n);
    used+=n;arena[used++]=0;
}
void bq_flush(const char *msg,size_t n){
    if(n && !*error)snprintf(error,sizeof error,"%.*s",(int)(n>2047?2047:n),msg);
    uint32_t h[3]={(uint32_t)width,(uint32_t)height | ((uint32_t)has_more<<31),(uint32_t)used};
    if(*error){h[0]=UINT32_MAX;h[1]=0;h[2]=(uint32_t)strlen(error)+1;}
    fwrite(h,1,sizeof h,output);
    fwrite(*error?error:arena,1,h[2],output);fflush(output);
    reset_response();
    for(int i=0;i<10;i++){free(args[i]);args[i]=NULL;}
}

#ifdef _WIN32
#define CLIENT(mac,linux_name,win) library(win)
#elif defined(__APPLE__)
#define CLIENT(mac,linux_name,win) library("/opt/homebrew/opt/" mac)
#else
#define CLIENT(mac,linux_name,win) library(linux_name)
#endif
#define RESOLVE(t,n,a) n=(t(*)a)symbol(lib,#n);if(!n){fail("Missing client symbol: " #n);return;}
#include "database.h"
#include "network.h"
#include "update.h"
int32_t bq_call(int32_t op){
    reset_response();
    if(*error)return -1;
    switch(op){
        case 1: duck_query();break;
        case 2: odbc_query();break;
        case 3: http_call();break;
        case 4: redis_call();break;
        case 5: mongo_call();break;
        // Looking for updates never downloads a client library.
        case 7: system_only=1;http_call();system_only=0;break;
        case 8: update_call();break;
        case 6:
#ifdef _WIN32
            Sleep(250);
#else
            {struct timespec nap={0,250000000};nanosleep(&nap,NULL);}
#endif
            break;
        default:fail("Unknown native operation");
    }
    return *error?-1:0;
}
void bq_close_native(void){
    if(duck_conn)duckdb_disconnect(&duck_conn);
    if(duck_db)duckdb_close(&duck_db);
    if(odbc){SQLDisconnect(odbc);SQLFreeHandle(2,odbc);}
    if(odbc_env)SQLFreeHandle(1,odbc_env);
    if(redis_ctx)redisFree(redis_ctx);
    if(mongo){mongoc_client_destroy(mongo);mongoc_cleanup();}
    if(curl)curl_easy_cleanup(curl);
}
