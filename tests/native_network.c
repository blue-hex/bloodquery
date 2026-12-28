#define BQ_TEST_WORKER
#include <assert.h>
#include <netinet/in.h>
#include "../driver.c"

// Exercise the real worker and libcurl against a loopback-only fixture.
static int server;
static const char *fixtures[]={
    "{\"meta\":[{\"name\":\"name\"}],\"data\":[[\"demo\"]]}",
    "{\"meta\":[{\"name\":\"n\"}],\"data\":[[42]]}",
    "{\"results\":[{\"type\":\"ok\",\"response\":{\"result\":{\"cols\":[{\"name\":\"name\"}],\"rows\":[[{\"type\":\"text\",\"value\":\"demo\"}]]}}}]}",
    "[{\"index\":\"demo\"}]",
    "{\"hits\":{\"hits\":[{\"_id\":\"abc\",\"_source\":{\"note\":1}}]}}",
    "{\"buckets\":[{\"name\":\"demo\"}]}",
    ",result,table,_value\r\n,,0,42\r\n"
};
static void *serve(void *arg){
    (void)arg;
    for(size_t i=0;i<sizeof fixtures/sizeof *fixtures;i++){
        int fd=accept(server,NULL,NULL);assert(fd>=0);
        char request[8192]={0},msg[4096];int count=0;
        while(count<8191){
            int n=read(fd,request+count,8191-count);
            assert(n>0);count+=n;
            char *end=strstr(request,"\r\n\r\n"),*len=strstr(request,"Content-Length:");
            if(end && (!len || count>=(end-request)+4+atoi(len+15)))break;
        }
        if(i==0)assert(strstr(request,"SHOW TABLES"));
        if(i==1)assert(strstr(request,"LIMIT 101 OFFSET 0"));
        if(i==2)assert(strstr(request,"/v2/pipeline"));
        if(i==6)assert(strstr(request,"range(start: -1h)"));
        int n=snprintf(msg,sizeof msg,"HTTP/1.1 200 OK\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n%s",strlen(fixtures[i]),fixtures[i]);
        assert(write(fd,msg,n)==n);close(fd);
    }
    return NULL;
}
static void query(int mode,const char *name,const char *body,const char *expected){
    bq_start(mode,name,strlen(name),body,strlen(body));
    while(!bq_ready()){struct timespec nap={0,1000000};nanosleep(&nap,NULL);}
    if(*error)fprintf(stderr,"engine %d %s: %s\n",mode,name,error);
    assert(!*error && height && width);
    if(expected)assert(!strcmp(arena+cells[width],expected));
}
int main(void){
    alarm(30);
    server=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in a={.sin_family=AF_INET,.sin_addr.s_addr=htonl(INADDR_LOOPBACK)};
    assert(bind(server,(void*)&a,sizeof a)==0 && listen(server,8)==0);
    socklen_t size=sizeof a;
    assert(getsockname(server,(void*)&a,&size)==0);
    char path[4096];
    snprintf(path,sizeof path,"%s/.bloodquery/profiles.json",getenv("HOME"));
    FILE *f=fopen(path,"wx");assert(f);
    fputs("{",f);
    const char *names[]={"clickhouse","libsql","elasticsearch","influxdb"};
    for(int i=0;i<4;i++)fprintf(f,"\"%s\":{\"engine\":\"%s\",\"token\":\"example\",\"org\":\"example\",\"url\":\"http://127.0.0.1:%d\"},",names[i],names[i],ntohs(a.sin_port));
    fprintf(f,"\"cache\":{\"engine\":\"redis\",\"url\":\"unix://%s/cache.sock\"}}",getenv("HOME"));
    fclose(f);
    pthread_t t;assert(!pthread_create(&t,NULL,serve,NULL));
    const char *read_page="{\"op\":\"data\",\"table\":\"demo\",\"page\":0}";
    query(19,names[0],"","demo");
    query(0,"",read_page,"42");
    query(17,names[1],"","demo");
    query(26,names[2],"","demo");
    query(0,"",read_page,"abc");
    query(27,names[3],"","demo");
    query(0,"",read_page,NULL);
    assert(!strcmp(arena+cells[width+3],"42"));
    pthread_join(t,NULL);close(server);
    puts("ClickHouse, libSQL, Elasticsearch, InfluxDB fixtures passed");
    if(getenv("TEST_REDIS")){
        query(25,"cache","","Keys");
        query(0,"","{\"op\":\"query\",\"sql\":\"SET item 'two words'\"}","OK");
        query(0,"","{\"op\":\"query\",\"sql\":\"GET item\"}","two words");
        query(0,"",read_page,"item");
        puts("Redis passed");
    }
    stop_bridge(&active);
}
