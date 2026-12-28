#include "../driver.c"
#include <assert.h>
int main(int argc,char **argv){
    assert(argc==2);
    if(!strcmp(argv[1],"bad-hash")){
        const Bundle *b=bundles;
        while(b->id && strcmp(b->id,"redis"))b++;
        assert(b->id);
        Archive bad=*b->parts[0];
        bad.sha="invalid";
        Bundle test={"test","invalid",b->entry,{&bad}};
        assert(install_bundle(&test)==12);
        return 0;
    }
    void *lib=auto_client(argv[1]);
    if(!lib){
        fprintf(stderr,"%s\n",error);
#ifndef _WIN32
        const char *why=dlerror();
        if(why)fprintf(stderr,"%s\n",why);
#endif
        return 1;
    }
    if(!strcmp(argv[1],"mongo"))assert(symbol(lib,"bson_new"));
    printf("%s loaded\n",argv[1]);
}
