// Load the native client only on request. Read credentials from its client
// option group rather than storing passwords in BloodQuery's UI or history.
#define MY_API(X) \
 X(unsigned long long,mysql_affected_rows,(void*)) X(void*,mysql_init,(void*)) X(void,mysql_close,(void*)) \
 X(int,mysql_options,(void*,int,const void*)) \
 X(void*,mysql_real_connect,(void*,const char*,const char*,const char*,const char*,unsigned,const char*,unsigned long)) \
 X(int,mysql_query,(void*,const char*)) X(void*,mysql_use_result,(void*)) \
 X(unsigned long*,mysql_fetch_lengths,(void*)) X(char**,mysql_fetch_row,(void*)) X(void,mysql_free_result,(void*)) \
 X(unsigned,mysql_num_fields,(void*)) X(void*,mysql_fetch_field_direct,(void*,unsigned)) \
 X(char*,mysql_error,(void*)) X(unsigned,mysql_errno,(void*)) \
 X(int,mysql_set_character_set,(void*,const char*)) X(void,mysql_thread_end,(void)) X(int,mysql_thread_init,(void))
MY_API(DECLARE)
static int find_my(void){
    static void *lib;
    if(!lib){
#ifdef __APPLE__
        lib=library("/opt/homebrew/opt/mariadb-connector-c/lib/libmariadb.dylib");
        if(!lib)lib=library("/opt/homebrew/opt/mysql-client/lib/libmysqlclient.dylib");
        if(!lib)lib=library("/opt/homebrew/opt/mysql/lib/libmysqlclient.dylib");
#elif defined(_WIN32)
        lib=library("libmariadb.dll");
        if(!lib)lib=library("libmysql.dll");
#else
        lib=library("libmariadb.so.3");
        if(!lib)lib=library("libmysqlclient.so.21");
        if(!lib)lib=library("libmysqlclient.so.24");
#endif
    }
    if(!lib)lib=auto_client("my");
    if(!lib)return 0;
    MY_API(LOAD)
    return 1;
}
static int load_my(void){
    lock_clients();
    int found=find_my();
    unlock_clients();
    return found;
}
static void connect_my(void){
    void *conn=mysql_init(NULL);
    if(!conn){fail("Client initialization failed");return;}
    unsigned timeout=8;
    // MYSQL_OPT_CONNECT_TIMEOUT and MYSQL_READ_DEFAULT_GROUP.
    mysql_options(conn,0,&timeout);
    mysql_options(conn,5,"bloodquery");
    // The form sends host, port, user, password and database split by 0x1F.
    // A plain database name relies on the [bloodquery] client option group.
    char *part[5]={NULL,NULL,NULL,NULL,address};
    char *rest_of=address;
    if(strchr(address,31))for(int i=0;i<5;i++){
        part[i]=rest_of;
        if(rest_of && (rest_of=strchr(rest_of,31)))*rest_of++=0;
    }
    for(int i=0;i<5;i++)if(part[i] && !*part[i])part[i]=NULL;
    if(!mysql_real_connect(conn,part[0],part[2],part[3],part[4],part[1]?(unsigned)atoi(part[1]):0,NULL,0) ||
        mysql_set_character_set(conn,"utf8mb4")){
        fail(mysql_error(conn));mysql_close(conn);return;
    }
    my=conn;db=NULL;pg=NULL;
}
static void mysql_query_grid(void){
    if(mysql_query(my,sql)){fail(mysql_error(my));return;}
    void *r=mysql_use_result(my);
    if(!r){if(mysql_errno(my))fail(mysql_error(my));return;}
    width=mysql_num_fields(r);
    for(unsigned i=0;i<width;i++){
        // MYSQL_FIELD starts with char *name on both connectors.
        char *name;
        memcpy(&name,mysql_fetch_field_direct(r,i),sizeof name);
        put(i,name);
    }
    char **row;
    while(!*error && (row=mysql_fetch_row(r))){
        if(height==10000){fail("Add LIMIT to preview up to 10,000 rows.");break;}
        unsigned long *lengths=mysql_fetch_lengths(r);
        for(unsigned i=0;i<width;i++){
            const char *value=row[i];
            if(value && strlen(value)!=lengths[i])value="[binary]";
            put((height+1)*width+i,value);
        }
        height++;
    }
    if(mysql_errno(my))fail(mysql_error(my));
    mysql_free_result(r);
}
