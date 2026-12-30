// Every open database owns a Session: its connection, worker thread and result
// memory. The UI thread selects one before each call; a worker only ever sees
// its own. Large buffers are zero pages until a result needs them.
#ifdef _WIN32
typedef struct { HANDLE input,output,process; } Bridge;
#else
// System headers come first: the short names below are macros from here on.
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#ifdef __APPLE__
#include <crt_externs.h>
#include <mach-o/dyld.h>
#endif
typedef struct { int fd; pid_t process; } Bridge;
#endif
enum { SESSIONS=32, CELLS=65536, ARENA=4*1024*1024, TYPED=512 };
typedef struct {
    sqlite3 *db;
    void *pg,*my;
    Bridge active;
    atomic_int pending,closed,cancelled,cancelling;
    _Atomic(void*) pg_cancel;
    char pg_profile[4096],address[4096],sql[65536],error[2048];
    int opening,engine,has_more;
    uint64_t width,height,elapsed;
    size_t used;
    uint32_t cells[CELLS];
    unsigned char nulls[CELLS];
    char types[TYPED][24];
    char arena[ARENA];
} Session;
static Session first;
static Session *sessions[SESSIONS]={&first};
static _Thread_local Session *cur=&first;
#define db (cur->db)
#define pg (cur->pg)
#define my (cur->my)
#define active (cur->active)
#define busy (cur->pending)
#define pg_profile (cur->pg_profile)
#define address (cur->address)
#define sql (cur->sql)
#define error (cur->error)
#define opening (cur->opening)
#define engine (cur->engine)
#define has_more (cur->has_more)
#define width (cur->width)
#define height (cur->height)
#define elapsed (cur->elapsed)
#define used (cur->used)
#define cells (cur->cells)
#define nulls (cur->nulls)
#define arena (cur->arena)

// Client libraries load once and are shared by every session.
#ifdef _WIN32
static SRWLOCK clients=SRWLOCK_INIT;
static void lock_clients(void){AcquireSRWLockExclusive(&clients);}
static void unlock_clients(void){ReleaseSRWLockExclusive(&clients);}
#define TASK DWORD WINAPI
static int start_task(DWORD (WINAPI *run)(void*),void *data){
    HANDLE t=CreateThread(NULL,0,run,data,0,NULL);
    if(t)CloseHandle(t);
    return t!=NULL;
}
static void rest(void){Sleep(1);}
#else
static pthread_mutex_t clients=PTHREAD_MUTEX_INITIALIZER;
static void lock_clients(void){pthread_mutex_lock(&clients);}
static void unlock_clients(void){pthread_mutex_unlock(&clients);}
#define TASK void *
static int start_task(void *(*run)(void*),void *data){
    pthread_t t;
    if(pthread_create(&t,NULL,run,data))return 0;
    pthread_detach(t);
    return 1;
}
static void rest(void){struct timespec pause={0,1000000};nanosleep(&pause,NULL);}
#endif
