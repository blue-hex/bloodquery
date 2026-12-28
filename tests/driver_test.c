#include <assert.h>
#include "../driver.c"
static void run(const char *q) {
    bq_start(0,"",0,q,strlen(q));
    while(!bq_ready()) {
#ifdef _WIN32
        Sleep(1);
#else
        struct timespec pause={0,50000};
        nanosleep(&pause,NULL);
#endif
    }
    if(*error)fprintf(stderr,"%s\n",error);
    assert(!*error);
}
static int compare(const void *a,const void *b){
    uint64_t x=*(const uint64_t*)a,y=*(const uint64_t*)b;
    return (x>y)-(x<y);
}
int main(int argc, char **argv){
    bq_demo();
    assert(!*error && height==101 && width==5);
    assert(strcmp(arena+cells[9],"2026-12-28 10:47:00")==0);
    run("PRAGMA table_info('projects')");
    assert(height==5);
    run("PRAGMA index_list('projects')");
    assert(height==1);
    run("CREATE TABLE records(id INTEGER PRIMARY KEY,value TEXT)");
    run("WITH RECURSIVE x(i) AS (VALUES(1) UNION ALL SELECT i+1 FROM x WHERE i<1000000) INSERT INTO records SELECT i,printf('record %d',i) FROM x");
    run("SELECT count(*) FROM records");
    assert(!strcmp(arena+cells[1],"1000000"));
    uint64_t times[101];
    for(int i=0;i<101;i++){
        char query[128];
        snprintf(query,sizeof query,"SELECT * FROM records WHERE id > %d ORDER BY id LIMIT 101",i*9876);
        run(query);
        assert(height==101 && atoi(arena+cells[2])==i*9876+1);
        times[i]=elapsed;
    }
    qsort(times,101,sizeof(uint64_t),compare);
    printf("1M rows, 101 indexed page reads, worker p50 %llu us, p95 %llu us\n",(unsigned long long)times[50],(unsigned long long)times[95]);
    run("SELECT * FROM records LIMIT 101 OFFSET 900000");
    printf("OFFSET 900000: %llu us\n",(unsigned long long)elapsed);
    const char *bulk="UPDATE projects SET name='wrong' WHERE id<=2";
    bq_start(-1,"",0,bulk,strlen(bulk));
    while(!bq_ready()){}
    assert(*error);
    run("SELECT name FROM projects WHERE id=1");
    assert(!strcmp(arena+cells[1],"Atlas 001"));
    run("BEGIN");
    run("DELETE FROM records WHERE id=1");
    run("ROLLBACK");
    run("SELECT id FROM records WHERE id=1");
    assert(height==1);
    if(argc>1){
        const char *path=argv[1], *q="SELECT name FROM sqlite_schema";
        bq_start(3,path,strlen(path),q,strlen(q));
        while(!bq_ready()){}
        assert(!*error && height==0);
        run("CREATE TABLE saved(id INTEGER PRIMARY KEY)");
        run("INSERT INTO saved VALUES (32)");
        bq_start(6,path,strlen(path),q,strlen(q));
        while(!bq_ready()){}
        assert(!*error && height==1);
        run("SELECT * FROM saved");
        assert(!strcmp(arena+cells[1],"32"));
        q="SELECT * FROM missing";
        bq_start(6,path,strlen(path),q,strlen(q));
        while(!bq_ready()){}
        assert(*error);
        run("SELECT * FROM saved");
        assert(height==1);
    }
    close_db();
}
