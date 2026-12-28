// Invoked off the UI thread after system lookup. All package data is compiled in.
typedef struct {const char *sha,*url,*files;} Archive;
typedef struct {const char *id,*version,*entry; const Archive *parts[8];} Bundle;
#include "releases.h"
#ifndef _WIN32
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#include <errno.h>
#ifdef __APPLE__
#include <crt_externs.h>
#else
extern char **environ;
#endif
static int install_bundle(const Bundle *b){
    static const char script[]=
        "set -efu\nPATH=/usr/bin:/bin; export PATH; unset TAR_OPTIONS GZIP\n"
        "umask 077\nroot=\"$HOME/.bloodquery/drivers\"\nmkdir -p \"$root\"\ncd \"$root\"\n"
        "d=$(mktemp -d .install.XXXXXXXX)\ntrap 'rm -rf \"$d\"' EXIT\n"
        "version=$1; entry=$2; shift 2\n"
        "while [ $# -gt 0 ]; do\n"
        " curl -q -fsSL --proto '=https' --proto-redir '=https' --connect-timeout 12 "
        "--max-time 240 --max-filesize 268435456 -o \"$d/pkg\" \"$1\" || exit 11\n"
#ifdef __APPLE__
        " hash=$(shasum -a 256 \"$d/pkg\") || exit 12\n"
#else
        " hash=$(sha256sum \"$d/pkg\") || exit 12\n"
#endif
        " [ \"$(echo \"$hash\" | cut -d' ' -f1)\" = \"$2\" ] || exit 12\n"
        " tar -xzf \"$d/pkg\" -C \"$d\" $3 || exit 13\n"
        " rm \"$d/pkg\"\n shift 3\n"
        "done\ntest -f \"$d/$entry\"\n"
        "if mkdir \"$version.lock\" 2>/dev/null; then\n"
        " trap 'rm -rf \"$d\"; rmdir \"$version.lock\"' EXIT\n"
        " if [ ! -d \"$version\" ]; then mv \"$d\" \"$version\"; fi\n"
        "else sleep 1; fi\ntest -f \"$version/$entry\"\n";
    char *argv[32]={"sh","-c",(char*)script,"install",(char*)b->version,(char*)b->entry};
    int n=6;
    for(int i=0;b->parts[i];i++){
        argv[n++]=(char*)b->parts[i]->url;
        argv[n++]=(char*)b->parts[i]->sha;
        argv[n++]=(char*)b->parts[i]->files;
    }
#ifdef __APPLE__
    char **env=*_NSGetEnviron();
#else
    char **env=environ;
#endif
    pid_t child;
    if(posix_spawn(&child,"/bin/sh",NULL,NULL,argv,env))return 1;
    int status;
    while(waitpid(child,&status,0)<0)if(errno!=EINTR)return 1;
    return WIFEXITED(status)?WEXITSTATUS(status):1;
}
#else
static int install_bundle(const Bundle *b){
    char exe[MAX_PATH],cmd[16384];
    UINT len=GetSystemDirectoryA(exe,MAX_PATH);
    if(!len || len>=MAX_PATH-64)return 1;
    strcat(exe,"\\WindowsPowerShell\\v1.0\\powershell.exe");
    snprintf(cmd,sizeof cmd,
        "powershell.exe -NoLogo -NoProfile -NonInteractive -Command \""
        "$ErrorActionPreference='Stop';$root=Join-Path $env:LOCALAPPDATA 'BloodQuery\\drivers';"
        "$dst=Join-Path $root '%s';$d=Join-Path $root ([guid]::NewGuid().ToString());"
        "[void][IO.Directory]::CreateDirectory($d);$pkg=Join-Path $d 'pkg';"
        "function fetch($url,$sha,$files){"
        "& $env:SystemRoot\\System32\\curl.exe -q -fsSL --proto '=https' --proto-redir '=https' --connect-timeout 12 --max-time 240 --max-filesize 268435456 -o $pkg $url;"
        "if($LASTEXITCODE){exit 11};if((Get-FileHash -LiteralPath $pkg -Algorithm SHA256).Hash -ne $sha){exit 12};"
        "$list=$files.Split(' ');& $env:SystemRoot\\System32\\tar.exe -xzf $pkg -C $d @list;"
        "if($LASTEXITCODE){exit 13};[IO.File]::Delete($pkg)};try{",b->version);
    for(int i=0;b->parts[i];i++){
        const Archive *a=b->parts[i];
        size_t n=strlen(cmd);
        snprintf(cmd+n,sizeof cmd-n,"fetch '%s' '%s' '%s';",a->url,a->sha,a->files);
    }
    strcat(cmd,"if(![IO.Directory]::Exists($dst)){[IO.Directory]::Move($d,$dst)}}finally{if([IO.Directory]::Exists($d)){[IO.Directory]::Delete($d,$true)}}\"");
    STARTUPINFOA si={0};si.cb=sizeof si;
    PROCESS_INFORMATION p={0};
    if(!CreateProcessA(exe,cmd,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&si,&p))return 1;
    CloseHandle(p.hThread);
    WaitForSingleObject(p.hProcess,INFINITE);
    DWORD code=1;GetExitCodeProcess(p.hProcess,&code);CloseHandle(p.hProcess);
    return (int)code;
}
#endif

static void *auto_client(const char *id){
    const Bundle *b=bundles;
    while(b->id && strcmp(id,b->id))b++;
    if(!b->id){fail("No automatic driver for this platform. Install the native client.");return NULL;}
#ifdef _WIN32
    const char *home=getenv("LOCALAPPDATA"),*prefix="BloodQuery/drivers";
#else
    const char *home=getenv("HOME"),*prefix=".bloodquery/drivers";
    if(home && *home!='/')home=NULL;
#endif
    char path[8192];
    if(!home || !*home || snprintf(path,sizeof path,"%s/%s/%s/%s",home,prefix,b->version,b->entry)>=(int)sizeof path){
        fail("Cannot locate the driver cache.");return NULL;
    }
    FILE *f=fopen(path,"rb");
    if(f)fclose(f);
    else {
        if(getenv("BQ_OFFLINE")){fail("Driver missing. Unset BQ_OFFLINE to download it.");return NULL;}
        int result=install_bundle(b);
        if(result){
            fail(result==11?"Driver download failed. Check GitHub access and retry.":
                 result==12?"Driver checksum verification failed. Download discarded.":
                 result==13?"Driver extraction failed. Check tar and disk space.":
                 "Driver install failed. Check cache permissions and system tools.");
            return NULL;
        }
    }
#ifdef _WIN32
    void *handle=LoadLibraryExA(path,NULL,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
#else
    void *handle=library(path);
#endif
    if(!handle)snprintf(error,sizeof error,"Cannot load %s. Check native dependencies or clear the driver cache.",b->version);
    return handle;
}
