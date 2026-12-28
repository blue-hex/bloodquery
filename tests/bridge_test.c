#define BQ_TEST_WORKER
#include <assert.h>
#include "../driver.c"
static void request(int mode,const char *path,const char *body){
    bq_start(mode,path,strlen(path),body,strlen(body));
    while(!bq_ready()){}
    if(*error && !strstr(path,"nonexistent"))fprintf(stderr,"%s\n",error);
}
int main(void){
    if(getenv("BQ_TEST_NATIVE")){assert(load_pg());assert(load_my());}
    bq_demo();
    request(16,":memory:","");
    assert(!*error && active.process);
    request(0,"","{\"op\":\"query\",\"sql\":\"CREATE TABLE items AS SELECT i, 'hello' AS note FROM range(1000000) t(i)\"}");
    assert(!*error);
    request(0,"","{\"op\":\"catalog\"}");
    assert(!*error && height==1 && !strcmp(arena+cells[width],"items"));
    request(0,"","{\"op\":\"data\",\"table\":\"items\",\"page\":2,\"sort\":1,\"desc\":false}");
    assert(!*error && height==101 && !strcmp(arena+cells[2],"200"));
    printf("DuckDB 1M rows, sorted page: %llu us\n",(unsigned long long)elapsed);
    request(16,"/nonexistent/directory/x.duckdb","");
    assert(*error && active.process);
    request(0,"","{\"op\":\"query\",\"sql\":\"SELECT count(*) FROM items\"}");
    assert(!*error && !strcmp(arena+cells[1],"1000000"));
    request(0,"","{\"op\":\"query\",\"sql\":\"CREATE TABLE notes(id INT PRIMARY KEY,note VARCHAR)\"}");
    assert(!*error);
    request(0,"","{\"op\":\"query\",\"sql\":\"INSERT INTO notes VALUES (1,'abc')\"}");
    assert(!*error);
    request(0,"","{\"op\":\"update\",\"table\":\"notes\",\"keys\":[\"id\"],\"values\":[\"1\"],\"field\":\"note\",\"before\":\"abc\",\"after\":\"changed\",\"make_null\":false}");
    assert(!*error);
    request(0,"","{\"op\":\"query\",\"sql\":\"SELECT note FROM notes\"}");
    assert(!*error && !strcmp(arena+cells[1],"changed"));
    request(1,"","SELECT count(*) FROM projects");
    assert(!*error && !active.process && !strcmp(arena+cells[1],"320"));
    close_db();
}
