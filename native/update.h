// Replaces the installed app with a newer release. Only the worker process calls this, and only
// after the user pressed Install. Nothing is swapped in unless the download matches GitHub's
// checksum, carries this project's Apple signature and notarization, and is the named version.
#ifdef __APPLE__
#include <spawn.h>
#include <mach-o/dyld.h>
#include <crt_externs.h>
#include <sys/wait.h>
// The folder that holds Contents/MacOS/BloodQuery, or 0 when the program runs on its own.
static int app_bundle(char *out,size_t cap){
    char raw[4096],real[4096];
    uint32_t n=sizeof raw;
    if(_NSGetExecutablePath(raw,&n) || !realpath(raw,real))return 0;
    static const char tail[]=".app/Contents/MacOS/BloodQuery";
    size_t len=strlen(real),t=sizeof tail-1;
    if(len<=t || strcmp(real+len-t,tail) || len>=cap)return 0;
    memcpy(out,real,len-t+4);out[len-t+4]=0;
    return 1;
}
static int run_script(char *const argv[],pid_t *child){
    posix_spawnattr_t attr;
    posix_spawnattr_init(&attr);
    posix_spawnattr_setflags(&attr,POSIX_SPAWN_SETSID|POSIX_SPAWN_CLOEXEC_DEFAULT);
    posix_spawn_file_actions_t files;
    posix_spawn_file_actions_init(&files);
    for(int i=0;i<3;i++)posix_spawn_file_actions_addopen(&files,i,"/dev/null",i?1:0,0);
    int bad=posix_spawn(child,"/bin/sh",&files,&attr,argv,*_NSGetEnviron());
    posix_spawn_file_actions_destroy(&files);
    posix_spawnattr_destroy(&attr);
    return bad;
}
// Developer ID team of the project's published releases.
#ifndef BQ_TEAM
#define BQ_TEAM "MMUC56L9T2"
#endif
static void update_call(void){
    static const char script[]=
        "set -efu\nPATH=/usr/bin:/bin:/usr/sbin:/sbin; export PATH\numask 022\n"
        "app=$1; url=$2; sha=$3; version=$4; team=$5\n"
        "d=$(mktemp -d \"$(dirname \"$app\")/.BloodQuery.XXXXXXXX\") || exit 16\n"
        "keep=\ncleanup(){ hdiutil detach -force -quiet \"$d/m\" || true; [ -n \"$keep\" ] || rm -rf \"$d\"; }\n"
        "trap cleanup EXIT\nmkdir \"$d/m\"\n"
        "curl -q -fsSL --proto '=https' --proto-redir '=https' --connect-timeout 12 --max-time 600 "
        "--max-filesize 268435456 -o \"$d/pkg.dmg\" \"$url\" || exit 11\n"
        "[ \"$(shasum -a 256 \"$d/pkg.dmg\" | cut -d' ' -f1)\" = \"$sha\" ] || exit 12\n"
        "hdiutil attach -quiet -readonly -nobrowse -mountpoint \"$d/m\" \"$d/pkg.dmg\" || exit 13\n"
        "[ -d \"$d/m/BloodQuery.app\" ] && [ ! -L \"$d/m/BloodQuery.app\" ] || exit 13\n"
        "ditto \"$d/m/BloodQuery.app\" \"$d/new.app\" || exit 13\n"
        "codesign --verify --deep --strict -R=\"anchor apple generic and identifier \\\"org.bloodquery.desktop\\\" "
        "and certificate leaf[subject.OU] = \\\"$team\\\"\" \"$d/new.app\" || exit 14\n"
        "spctl --assess --type execute \"$d/new.app\" || exit 14\n"
        "[ \"$(plutil -extract CFBundleShortVersionString raw \"$d/new.app/Contents/Info.plist\")\" = \"$version\" ] || exit 15\n"
        "mv \"$app\" \"$d/old.app\" || exit 16\n"
        // Put the working copy back if the new one cannot take its place.
        "mv \"$d/new.app\" \"$app\" || { mv \"$d/old.app\" \"$app\" || keep=1; exit 16; }\n";
    char app[4096];
    if(!app_bundle(app,sizeof app) || strstr(app,"/AppTranslocation/")){
        fail("Move BloodQuery to your Applications folder, open it from there and try again.");return;
    }
    char *argv[]={"sh","-c",(char*)script,"update",app,args[0],args[1],args[2],BQ_TEAM,NULL};
    pid_t child;
    int status=0;
    if(run_script(argv,&child)){fail("Cannot start the installer.");return;}
    while(waitpid(child,&status,0)<0)if(errno!=EINTR){fail("The installer stopped.");return;}
    switch(WIFEXITED(status)?WEXITSTATUS(status):1){
        case 0:return;
        case 11:fail("The download failed. Check your internet connection.");return;
        case 12:fail("The download was damaged, so nothing was installed.");return;
        case 13:fail("The downloaded disk image could not be opened.");return;
        case 14:fail("The download is not signed by BloodQuery's developer, so nothing was installed.");return;
        case 15:fail("The download is a different version, so nothing was installed.");return;
        case 16:fail("BloodQuery cannot replace itself in this folder. Download it from the release page.");return;
        default:fail("The update did not finish. Nothing was changed.");
    }
}
// Opens the app again once this process has gone.
int32_t bq_relaunch(void){
    static const char script[]="while kill -0 \"$1\" 2>/dev/null; do sleep 0.1; done; exec /usr/bin/open -n \"$2\"";
    char app[4096],me[24];
    if(!app_bundle(app,sizeof app))return 0;
    snprintf(me,sizeof me,"%d",(int)getpid());
    char *argv[]={"sh","-c",(char*)script,"relaunch",me,app,NULL};
    pid_t child;
    return !run_script(argv,&child);
}
#else
static void update_call(void){fail("Download the update from the release page.");}
int32_t bq_relaunch(void){return 0;}
#endif
