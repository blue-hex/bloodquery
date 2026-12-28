#include <assert.h>
#include "../driver.c"
static void query(int mode,const char *profile,const char *q){
    bq_start(mode,profile,strlen(profile),q,strlen(q));
    while(!bq_ready()){}
    if(*error)fprintf(stderr,"%s\n",error);
    assert(!*error);
}
int main(int argc,char **argv){
    assert(argc==2);
    query(2,argv[1],"CREATE TABLE public.items(id INT PRIMARY KEY, note TEXT)");
    query(0,"","INSERT INTO items VALUES(42,'initial')");
    query(0,"","SELECT t.table_name,'',COALESCE((SELECT json_agg(k.column_name)::text FROM information_schema.key_column_usage k JOIN information_schema.table_constraints p USING(constraint_catalog,constraint_schema,constraint_name,table_schema,table_name) WHERE p.constraint_type='PRIMARY KEY' AND k.table_schema=t.table_schema AND k.table_name=t.table_name),'[]') FROM information_schema.tables t WHERE t.table_schema='public' ORDER BY 1");
    assert(height==1 && !strcmp(arena+cells[5],"[\"id\"]"));
    query(-1,"","UPDATE public.items SET note=E'O''Brien' WHERE id=E'42' AND CAST(note AS TEXT)=E'initial' RETURNING 1");
    query(0,"","SELECT * FROM items");
    assert(height==1 && !strcmp(arena+cells[3],"O'Brien"));
    query(7,"postgres","SELECT 42");
    assert(height==1);
    puts("PostgreSQL catalog, edit and database switching passed");
    close_db();
}
