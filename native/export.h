// A single export belongs to the UI thread. Never truncate a database or an
// existing destination, even if the path changes after the save dialog.
#ifdef _WIN32
#include <io.h>
#include <sys/stat.h>
#else
#include <unistd.h>
#endif
#include <fcntl.h>
static FILE *export_file;
int32_t bq_export_open(const char *path, size_t n) {
    if (export_file || !n || n>131072 || memchr(path,0,n)) return 0;
#ifdef _WIN32
    wchar_t *name=calloc(n+1,sizeof *name);
    if (!name) return 0;
    int ok=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,path,(int)n,name,(int)n);
    int fd=ok?_wopen(name,_O_CREAT|_O_EXCL|_O_WRONLY|_O_BINARY|_O_NOINHERIT,_S_IREAD|_S_IWRITE):-1;
    free(name);
    if(fd<0)return 0;
    export_file=_fdopen(fd,"wb");
    if(!export_file)_close(fd);
#else
    char *name=malloc(n+1);
    if(!name)return 0;
    memcpy(name,path,n); name[n]=0;
    int fd=open(name,O_WRONLY|O_CREAT|O_EXCL|O_CLOEXEC,0600);
    free(name);
    if(fd<0)return 0;
    export_file=fdopen(fd,"wb");
    if(!export_file)close(fd);
#endif
    return export_file!=NULL;
}
int32_t bq_export_write(const char *bytes,size_t n) {
    return export_file && (!n || fwrite(bytes,1,n,export_file)==n);
}
int32_t bq_export_close(void) {
    FILE *out=export_file;
    export_file=NULL;
    return out && fclose(out)==0;
}
