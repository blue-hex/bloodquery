// Private, inherited pipes. No listening port or credentials in process arguments.
// Request: three little-endian uint32s (engine, profile bytes, command bytes)
// followed by UTF-8 strings. Response: width, height, bytes, NUL-separated cells.
#ifdef _WIN32
#include <io.h>
static void kill_bridge(Bridge *b){TerminateProcess(b->process,1);}
static void stop_bridge(Bridge *b){
    if(!b->process)return;
    CloseHandle(b->input);CloseHandle(b->output);
    if(WaitForSingleObject(b->process,500)==WAIT_TIMEOUT)TerminateProcess(b->process,1);
    CloseHandle(b->process);*b=(Bridge){0};
}
static int launch(Bridge *b){
    wchar_t root[4096],cmd[8192];
    DWORD n=GetModuleFileNameW(NULL,root,4096);
    if(!n || n>=4096)return 0;
    swprintf(cmd,8192,L"\"%ls\" --driver-worker",root);
    SECURITY_ATTRIBUTES sa={sizeof(sa),NULL,TRUE};
    HANDLE in=NULL,out=NULL;
    PROCESS_INFORMATION p={0};
    STARTUPINFOW si={0};si.cb=sizeof(si);si.dwFlags=STARTF_USESTDHANDLES;
    if(!CreatePipe(&in,&b->input,&sa,0) || !CreatePipe(&b->output,&out,&sa,0)
        || !SetHandleInformation(b->input,HANDLE_FLAG_INHERIT,0)
        || !SetHandleInformation(b->output,HANDLE_FLAG_INHERIT,0))goto done;
    si.hStdInput=in;si.hStdOutput=out;si.hStdError=GetStdHandle(STD_ERROR_HANDLE);
    if(CreateProcessW(root,cmd,NULL,NULL,TRUE,CREATE_NO_WINDOW,NULL,NULL,&si,&p)){
        CloseHandle(p.hThread);b->process=p.hProcess;
    }
done:
    if(in)CloseHandle(in);
    if(out)CloseHandle(out);
    if(!b->process){
        if(b->input)CloseHandle(b->input);
        if(b->output)CloseHandle(b->output);
        return 0;
    }
    return 1;
}
#else
#include <unistd.h>
#include <spawn.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <crt_externs.h>
#else
extern char **environ;
#endif
static void kill_bridge(Bridge *b){kill(b->process,SIGKILL);}
static void stop_bridge(Bridge *b){
    if(!b->process)return;
    close(b->fd);
    // Give the client a chance to close cleanly, then reap a stuck worker.
    for(int i=0;i<50;i++){
        pid_t r=waitpid(b->process,NULL,WNOHANG);
        if(r>0 || (r<0 && errno==ECHILD)){b->process=0;return;}
        struct timespec pause={0,10000000};nanosleep(&pause,NULL);
    }
    kill(b->process,SIGKILL);
    while(waitpid(b->process,NULL,0)<0 && errno==EINTR){}
    b->process=0;
}
static int launch(Bridge *b){
    char root[4096];
#ifdef __APPLE__
    uint32_t size=sizeof root;
    if(_NSGetExecutablePath(root,&size))return 0;
    char **env=*_NSGetEnviron();
#else
    ssize_t n=readlink("/proc/self/exe",root,sizeof root-1);
    if(n<=0)return 0;
    root[n]=0;
    char **env=environ;
#endif
#ifdef BQ_TEST_WORKER
    if(!realpath("./bloodquery",root))return 0;
#endif
    char *args[]={root,"--driver-worker",NULL};
    int pair[2];
    if(socketpair(AF_UNIX,SOCK_STREAM,0,pair))return 0;
    fcntl(pair[0],F_SETFD,FD_CLOEXEC);
#ifdef __APPLE__
    int on=1;setsockopt(pair[0],SOL_SOCKET,SO_NOSIGPIPE,&on,sizeof on);
#endif
    posix_spawn_file_actions_t a;
    posix_spawn_file_actions_init(&a);
    posix_spawn_file_actions_adddup2(&a,pair[1],0);
    posix_spawn_file_actions_adddup2(&a,pair[1],1);
    if(pair[1]>1)posix_spawn_file_actions_addclose(&a,pair[1]);
    int rc=posix_spawn(&b->process,root,&a,NULL,args,env);
    posix_spawn_file_actions_destroy(&a);
    close(pair[1]);
    if(rc){close(pair[0]);return 0;}
    b->fd=pair[0];return 1;
}
#endif

static int transfer(Bridge *b,void *data,size_t len,int send_data){
    char *p=data;
    while(len){
#ifdef _WIN32
        DWORD n=0;
        if(!(send_data?WriteFile(b->input,p,(DWORD)len,&n,NULL):ReadFile(b->output,p,(DWORD)len,&n,NULL)))return 0;
#else
        ssize_t n=send_data?send(b->fd,p,len,MSG_NOSIGNAL):read(b->fd,p,len);
        if(n<0 && errno==EINTR)continue;
#endif
        if(n<=0)return 0;
        p+=n;len-=n;
    }
    return 1;
}
static void exchange_grid(Bridge *b){
    uint32_t head[3]={engine,(uint32_t)strlen(address),(uint32_t)strlen(sql)};
    if(!transfer(b,head,sizeof head,1) || !transfer(b,address,head[1],1)
        || !transfer(b,sql,head[2],1) || !transfer(b,head,sizeof head,0))goto broken;
    if(head[2]>sizeof arena || !transfer(b,arena,head[2],0))goto broken;
    if(head[0]==UINT32_MAX){
        if(!head[2] || arena[head[2]-1])goto broken;
        fail(arena);return;
    }
    width=head[0];has_more=head[1]>>31;height=head[1]&0x7fffffff;
    if(height>10000 || width*(height+1)>65536)goto broken;
    for(size_t i=0;i<width*(height+1);i++){
        if(used>=head[2])goto broken;
        char *end=memchr(arena+used,0,head[2]-used);
        if(!end)goto broken;
        cells[i]=(uint32_t)used;
        used=(size_t)(end-arena)+1;
    }
    if(used==head[2])return;
broken:
    fail("Driver stopped. Reconnect and check the driver environment.");
    stop_bridge(b);
}
