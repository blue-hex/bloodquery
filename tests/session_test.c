// Two databases stay open, answer at the same time, and stop without harm.
#include <assert.h>
#include "../driver.c"
static void begin(int slot,int mode,const char *path,const char *q){
    assert(bq_select(slot));
    bq_start(mode,path,strlen(path),q,strlen(q));
}
static void finish(int slot){
    assert(bq_select(slot));
    while(!bq_ready())rest();
}
static const char *endless="WITH RECURSIVE x(i) AS (SELECT 1 UNION ALL SELECT i+1 FROM x) SELECT count(*) FROM x";
int main(int argc,char **argv){
    assert(argc>2);
    begin(1,3,argv[1],"CREATE TABLE a(n INTEGER,label TEXT)");
    begin(2,3,argv[2],"CREATE TABLE b(n INTEGER)");
    finish(1);assert(!*error);
    finish(2);assert(!*error);
    begin(1,0,"","INSERT INTO a VALUES(41,'left')");
    begin(2,0,"","INSERT INTO b VALUES(42)");
    finish(1);finish(2);
    // A long query in one database must not hold up another.
    begin(1,0,"",endless);
    begin(2,0,"","SELECT n FROM b");
    finish(2);
    assert(!*error && !strcmp(arena+cells[1],"42"));
    bq_select(1);assert(!bq_ready());
    assert(bq_cancel());
    finish(1);assert(!strcmp(error,"Stopped."));
    begin(1,0,"","SELECT n,label FROM a");
    finish(1);
    char type[24]={0};
    assert(!*error && !strcmp(arena+cells[2],"41"));
    assert(bq_type(0,type,sizeof type)==7 && !strcmp(type,"INTEGER"));
    // Closing while a query runs frees the slot at once; the worker cleans up.
    begin(1,0,"",endless);
    bq_cancel();
    bq_drop(1);
    begin(1,6,argv[1],"SELECT n FROM a");
    finish(1);
    assert(!*error && !strcmp(arena+cells[1],"41"));
    bq_drop(1);bq_drop(2);bq_drop(2);
    assert(!bq_select(-1) && !bq_select(SESSIONS));
    puts("Concurrent sessions, cancel and close passed");
}
