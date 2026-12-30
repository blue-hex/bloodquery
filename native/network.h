// libcurl easy API. Credentials and request bodies remain in memory.
#define CURL_API(X) \
 X(void*,curl_easy_init,(void)) X(void,curl_easy_cleanup,(void*)) X(void,curl_easy_reset,(void*)) \
 X(int,curl_easy_setopt,(void*,int,...)) X(int,curl_easy_perform,(void*)) X(int,curl_easy_getinfo,(void*,int,...)) \
 X(void*,curl_slist_append,(void*,const char*)) X(void,curl_slist_free_all,(void*)) X(const char*,curl_easy_strerror,(int))
CURL_API(DECLARE)
static void *curl;
static int system_only;
static void http_call(void){
    if(!curl){
#ifdef __APPLE__
        void *lib=library("/usr/lib/libcurl.4.dylib");
#else
        void *lib=CLIENT("","libcurl.so.4","libcurl.dll");
#endif
        if(!lib && system_only){fail("HTTPS is not available");return;}
        if(!lib)lib=auto_client("http");
        if(!lib)return;
        CURL_API(RESOLVE)
        curl=curl_easy_init();
        if(!curl){fail("Cannot initialize HTTPS");return;}
    }
    curl_easy_reset(curl);
    void *headers=NULL;
    for(int i=2;i<7;i++){
        if(!args[i] || !*args[i])continue;
        if(strpbrk(args[i],"\r\n")){fail("Invalid HTTP header");goto end;}
        void *next=curl_slist_append(headers,args[i]);
        if(!next){fail("Header allocation failed");goto end;}
        headers=next;
    }
#define SET(k,v) if(curl_easy_setopt(curl,k,v)){fail("Required libcurl option unavailable");goto end;}
    SET(10002,args[0])
    SET(20011,append_bytes)
    SET(10023,headers)
    SET(99,1L)
    SET(78,10L)
    SET(13,45L)
    if(*args[1]){SET(10015,args[1])}
    if(args[7] && *args[7]){
        SET(10305,args[7])
        SET(10005,args[8])
    }
#undef SET
    int rc=curl_easy_perform(curl);
    long status=0;
    if(rc && !*error)fail(curl_easy_strerror(rc));
    else if(!rc && (curl_easy_getinfo(curl,0x200002,&status) || status<200 || status>=300))
        snprintf(error,sizeof error,"HTTP %ld. Check endpoint, access and query.",status);
end:
    curl_slist_free_all(headers);
}

// Hiredis 1.x layout. Command arguments are passed separately to preserve quoting.
typedef struct RedisReply {
    int type;long long integer;double number;size_t len;char *str;char subtype[4];
    size_t size;struct RedisReply **children;
} RedisReply;
#define REDIS(X) \
 X(void*,redisConnect,(const char*,int)) X(void,redisFree,(void*)) \
 X(RedisReply*,redisCommandArgv,(void*,int,const char**,const size_t*)) X(void,freeReplyObject,(void*))
REDIS(DECLARE)
#ifndef _WIN32
static void *(*unix_connect)(const char*);
#endif
static void *redis_ctx;
static void redis_json(RedisReply *r,int depth){
    if(*error)return;
    if(depth>32){fail("Redis reply too deeply nested");return;}
    if(r->type==2 || r->type==9 || r->type==10 || r->type==12){
        respond("[");
        for(size_t i=0;i<r->size && !*error;i++){
            if(i)respond(",");
            redis_json(r->children[i],depth+1);
        }
        respond("]");
    }else if(r->type==3 || r->type==8){
        char value[32];snprintf(value,sizeof value,"%lld",r->integer);respond(value);
    }else if(r->str){
        respond("\"");
        size_t start=0;
        for(size_t i=0;i<r->len;i++){
            unsigned char c=r->str[i];
            if(c<32 || c==34 || c==92){
                append_bytes(r->str+start,1,i-start,NULL);
                char code[8];snprintf(code,sizeof code,"\\u%04x",c);respond(code);start=i+1;
            }
        }
        append_bytes(r->str+start,1,r->len-start,NULL);respond("\"");
    }else respond("null");
}
static void redis_call(void){
    if(!redis_ctx){
        void *lib=CLIENT("hiredis/lib/libhiredis.dylib","libhiredis.so.1","hiredis.dll");
#ifndef _WIN32
        if(!lib)lib=library("libhiredis.so");
#endif
        if(!lib)lib=auto_client("redis");
        if(!lib)return;
        REDIS(RESOLVE)
#ifndef _WIN32
        if(args[0][0]=='/'){
            unix_connect=(void*(*)(const char*))symbol(lib,"redisConnectUnix");
            if(unix_connect)redis_ctx=unix_connect(args[0]);
        }else
#endif
        redis_ctx=redisConnect(args[0],atoi(args[1]));
        if(!redis_ctx){fail("Redis connection failed");return;}
    }
    const char *argv[256];int n=0;
    char *start=args[2];
    for(;;){
        if(n==256){fail("Too many Redis arguments");return;}
        argv[n++]=start;
        char *sep=strchr(start,'\n');
        if(!sep)break;
        *sep=0;start=sep+1;
    }
    RedisReply *r=redisCommandArgv(redis_ctx,n,argv,NULL);
    if(!r){fail("Redis connection failed");return;}
    if(r->type==6)fail(r->str);
    else redis_json(r,0);
    freeReplyObject(r);
}

typedef struct {uint32_t domain,code;char message[504];} MongoError;
#define MONGO(X) \
 X(void,mongoc_init,(void)) X(void,mongoc_cleanup,(void)) \
 X(void*,mongoc_client_new,(const char*)) X(void,mongoc_client_destroy,(void*)) \
 X(_Bool,mongoc_client_command_simple,(void*,const char*,const void*,const void*,void*,MongoError*)) \
 X(void*,bson_new,(void)) X(void*,bson_new_from_json,(const void*,intptr_t,MongoError*)) \
 X(char*,bson_as_relaxed_extended_json,(const void*,size_t*)) X(void,bson_destroy,(void*)) X(void,bson_free,(void*))
MONGO(DECLARE)
static void *mongo;
static void mongo_call(void){
    if(!mongo){
        void *lib=CLIENT("mongo-c-driver/lib/libmongoc2.dylib","libmongoc2.so.2","mongoc2.dll");
        if(!lib)lib=CLIENT("mongo-c-driver/lib/libmongoc-1.0.dylib","libmongoc-1.0.so.0","mongoc-1.0.dll");
        if(!lib)lib=auto_client("mongo");
        if(!lib)return;
#ifdef _WIN32
        HMODULE bson=GetModuleHandleA("libbson-1.0.dll");
        if(!bson)bson=GetModuleHandleA("bson2.dll");
#define MONGO_RESOLVE(t,n,a) n=(t(*)a)symbol(lib,#n);if(!n && bson)n=(t(*)a)symbol(bson,#n);if(!n){fail("Missing MongoDB symbol: " #n);return;}
        MONGO(MONGO_RESOLVE)
#undef MONGO_RESOLVE
#else
        MONGO(RESOLVE)
#endif
        mongoc_init();mongo=mongoc_client_new(args[0]);
        if(!mongo){fail("Check MongoDB URI");return;}
    }
    MongoError err={0};
    void *cmd=bson_new_from_json(args[2],-1,&err);
    if(!cmd){fail("Invalid MongoDB command");return;}
    void *reply=bson_new();
    if(mongoc_client_command_simple(mongo,args[1],cmd,NULL,reply,&err)){
        char *json=bson_as_relaxed_extended_json(reply,NULL);
        if(json){respond(json);bson_free(json);}else fail("Cannot decode MongoDB response");
    }else fail(err.message);
    bson_destroy(cmd);bson_destroy(reply);
}
