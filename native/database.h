// Stable 64-bit DuckDB C ABI. No link-time dependency.
typedef struct {uint64_t columns,rows,changes;void *data,*message,*internal;} DuckResult;
#define DUCK(X) \
 X(int,duckdb_open,(const char*,void**)) X(int,duckdb_connect,(void*,void**)) \
 X(void,duckdb_close,(void**)) X(void,duckdb_disconnect,(void**)) \
 X(int,duckdb_query,(void*,const char*,DuckResult*)) X(void,duckdb_destroy_result,(DuckResult*)) \
 X(const char*,duckdb_result_error,(DuckResult*)) X(uint64_t,duckdb_row_count,(DuckResult*)) \
 X(uint64_t,duckdb_column_count,(DuckResult*)) X(const char*,duckdb_column_name,(DuckResult*,uint64_t)) \
 X(char*,duckdb_value_varchar,(DuckResult*,uint64_t,uint64_t)) X(void,duckdb_free,(void*))
DUCK(DECLARE)
static void *duck_db,*duck_conn;
static void duck_query(void){
    if(!duck_conn){
        void *lib=CLIENT("duckdb/lib/libduckdb.dylib","libduckdb.so","duckdb.dll");
#ifdef __APPLE__
        if(!lib && getenv("HOME")){
            char path[8192];
            snprintf(path,sizeof path,"%s/.bloodquery/lib/libduckdb.dylib",getenv("HOME"));
            lib=library(path);
        }
#endif
        if(!lib)lib=auto_client("duck");
        if(!lib)return;
        DUCK(RESOLVE)
        if(duckdb_open(args[0],&duck_db) || duckdb_connect(duck_db,&duck_conn)){
            fail("Cannot open DuckDB database");return;
        }
    }
    DuckResult r={0};
    if(duckdb_query(duck_conn,args[1],&r))fail(duckdb_result_error(&r));
    else {
        bq_grid(duckdb_column_count(&r),duckdb_row_count(&r));
        for(uint64_t i=0;i<width;i++)put(i,duckdb_column_name(&r,i));
        for(uint64_t j=0;j<height && !*error;j++){
            for(uint64_t i=0;i<width;i++){
                char *s=duckdb_value_varchar(&r,i,j);
                put((j+1)*width+i,s);
                if(s)duckdb_free(s);
            }
        }
        if(args[2] && !strcmp(args[2],"update") && height!=1)fail("Row changed. Discard and refresh.");
    }
    duckdb_destroy_result(&r);
}

// ODBC 3 driver manager ABI for 64-bit desktop targets.
#define ODBC(X) \
 X(short,SQLAllocHandle,(short,void*,void**)) X(short,SQLFreeHandle,(short,void*)) \
 X(short,SQLSetEnvAttr,(void*,int,void*,int)) X(short,SQLDisconnect,(void*)) \
 X(short,SQLDriverConnect,(void*,void*,char*,short,char*,short,short*,unsigned short)) \
 X(short,SQLExecDirect,(void*,char*,int)) X(short,SQLNumResultCols,(void*,short*)) \
 X(short,SQLDescribeCol,(void*,unsigned short,char*,short,short*,short*,uint64_t*,short*,short*)) \
 X(short,SQLFetch,(void*)) X(short,SQLGetData,(void*,unsigned short,short,void*,int64_t,int64_t*)) \
 X(short,SQLRowCount,(void*,int64_t*)) X(short,SQLGetDiagRec,(short,void*,short,char*,int*,char*,short,short*))
ODBC(DECLARE)
static void *odbc_env,*odbc;
static void odbc_query(void){
    if(!odbc){
        void *lib=CLIENT("unixodbc/lib/libodbc.2.dylib","libodbc.so.2","odbc32.dll");
        if(!lib)lib=auto_client("odbc");
        if(!lib)return;
        ODBC(RESOLVE)
        if(SQLAllocHandle(1,NULL,&odbc_env)<0 || SQLSetEnvAttr(odbc_env,200,(void*)3,0)<0 ||
           SQLAllocHandle(2,odbc_env,&odbc)<0 || SQLDriverConnect(odbc,NULL,args[0],-3,NULL,0,NULL,0)<0){
            fail("ODBC connection failed. Check the DSN, native driver and credentials.");return;
        }
    }
    void *stmt=NULL;
    short count=0;
    char value[65536]={0};
    if(SQLAllocHandle(3,odbc,&stmt)<0){fail("Cannot allocate ODBC statement");return;}
    if(SQLExecDirect(stmt,args[1],-3)<0 || SQLNumResultCols(stmt,&count)<0)goto bad;
    if(args[2] && !strcmp(args[2],"update")){
        int64_t changed=-1;
        if(SQLRowCount(stmt,&changed)<0 || changed!=1)fail("Unexpected affected row count. Refresh before continuing.");
    }
    width=count;
    for(unsigned i=0;i<width;i++){
        if(SQLDescribeCol(stmt,i+1,value,4096,NULL,NULL,NULL,NULL,NULL)!=0)goto bad;
        put(i,value);
    }
    while(width && !*error){
        int rc=SQLFetch(stmt);
        if(rc==100)break;
        if(rc<0)goto bad;
        if(height>=10000){fail("Too many rows. Narrow your query.");break;}
        for(unsigned i=0;i<width;i++){
            int64_t len=0;
            rc=SQLGetData(stmt,i+1,1,value,sizeof value,&len);
            if(rc<0)goto bad;
            if(rc!=0 || len>=(int64_t)sizeof value){fail("ODBC cell exceeds preview size.");break;}
            put((height+1)*width+i,len==-1?NULL:value);
        }
        height++;
    }
    SQLFreeHandle(3,stmt);return;
bad:
    value[0]=0; if(SQLGetDiagRec(3,stmt,1,NULL,NULL,value,2048,NULL)>=0 && *value)fail(value);
    else fail("ODBC statement failed");
    SQLFreeHandle(3,stmt);
}
