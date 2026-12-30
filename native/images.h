// Artwork is compiled in, so it is never missing from a package.
#include "logos.h"
static int nibble(char c){return c<='9'?c-'0':c-'a'+10;}
static int byte_at(const char *hex,size_t i){return nibble(hex[2*i])<<4 | nibble(hex[2*i+1]);}
// Image 0 is the 128px app mark. Each engine has a 64px and then a 24px mask.
// `ink` is 0xRRGGBB. Returns the side length, or zero when there is no such image.
uint64_t bq_image(uint64_t i,uint32_t ink,unsigned char *rgba,size_t n){
    if(i==0){
        if(n<128*128*4)return 0;
        for(size_t p=0;p<128*128;p++)for(size_t c=0;c<4;c++)
            rgba[4*p+c]=(unsigned char)byte_at(mark_colours,4*(size_t)byte_at(mark_pixels,p)+c);
        return 128;
    }
    size_t side=i%2?64:24,skip=(i-1)/2*side*side;
    const char *set=i%2?logos_64:logos_24;
    if(n<side*side*4 || skip+side*side>strlen(set))return 0;
    for(size_t p=0;p<side*side;p++){
        rgba[4*p]=(unsigned char)(ink>>16);rgba[4*p+1]=(unsigned char)(ink>>8);rgba[4*p+2]=(unsigned char)ink;
        rgba[4*p+3]=(unsigned char)(17*nibble(set[skip+p]));
    }
    return side;
}
// Asked once, on first launch, before the user has picked a theme.
int32_t bq_prefers_dark(void){
#ifdef __APPLE__
    char style[8]={0};
    FILE *p=popen("/usr/bin/defaults read -g AppleInterfaceStyle 2>/dev/null","r");
    if(!p)return 0;
    if(!fgets(style,sizeof style,p))style[0]=0;
    pclose(p);
    return !strncmp(style,"Dark",4);
#else
    return 0;
#endif
}
// Window buttons are hidden in full screen, so the tab bar can use their space.
// AppKit is looked up at run time: the driver itself never links it.
#ifdef __APPLE__
#include <dlfcn.h>
typedef struct { double x,y; } BqPoint;
// Lets macOS move the window from here on, as its own title bar would. macOS may keep the
// button release to itself, so one is posted for the interface.
int32_t bq_drag_window(void){
    void *(*type)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"objc_getClass");
    void *(*name)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"sel_registerName");
    void *send=dlsym(RTLD_DEFAULT,"objc_msgSend");
    void *app=type?type("NSApplication"):NULL;
    if(!app || !name || !send)return 0;
    void *(*get)(void *,void *)=(void *(*)(void *,void *))send;
    long (*num)(void *,void *)=(long (*)(void *,void *))send;
    app=get(app,name("sharedApplication"));
    void *event=get(app,name("currentEvent"));
    long kind=event?num(event,name("type")):0;
    void *window=(kind==1 || kind==6)?get(event,name("window")):NULL;
    if(!window)return 0;
    BqPoint at=((BqPoint (*)(void *,void *))send)(event,name("locationInWindow"));
    double when=((double (*)(void *,void *))send)(event,name("timestamp"));
    long number=num(event,name("windowNumber"));
    ((void (*)(void *,void *,void *))send)(window,name("performWindowDragWithEvent:"),event);
    void *up=((void *(*)(void *,void *,unsigned long,BqPoint,unsigned long,double,long,void *,long,long,float))send)(
        type("NSEvent"),name("mouseEventWithType:location:modifierFlags:timestamp:windowNumber:context:eventNumber:clickCount:pressure:"),
        2,at,0,when,number,NULL,0,1,0.0f);
    if(up)((void (*)(void *,void *,void *,signed char))send)(app,name("postEvent:atStart:"),up,0);
    return 1;
}
// Fills the screen or goes back, as a double click on any Mac title bar does.
int32_t bq_zoom_window(void){
    void *(*type)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"objc_getClass");
    void *(*name)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"sel_registerName");
    void *send=dlsym(RTLD_DEFAULT,"objc_msgSend");
    void *app=type?type("NSApplication"):NULL;
    if(!app || !name || !send)return 0;
    void *(*get)(void *,void *)=(void *(*)(void *,void *))send;
    app=get(app,name("sharedApplication"));
    void *event=get(app,name("currentEvent"));
    void *window=event?get(event,name("window")):NULL;
    if(!window)window=get(app,name("mainWindow"));
    if(!window)return 0;
    ((void (*)(void *,void *,void *))send)(window,name("performZoom:"),NULL);
    return 1;
}
// The interface toolkit does not pass trackpad pinches on. The view is taught to add them up, and
// tells the interface with a pointer move that carries every modifier.
static double pinched=1;
static void pinch_event(void *view,void *command,void *event){
    (void)view;(void)command;
    void *(*type)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"objc_getClass");
    void *(*name)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"sel_registerName");
    void *send=dlsym(RTLD_DEFAULT,"objc_msgSend");
    double grown=1+((double (*)(void *,void *))send)(event,name("magnification"));
    if(!(grown>0.2 && grown<5))return;
    pinched*=grown;
    BqPoint at=((BqPoint (*)(void *,void *))send)(event,name("locationInWindow"));
    double when=((double (*)(void *,void *))send)(event,name("timestamp"));
    long number=((long (*)(void *,void *))send)(event,name("windowNumber"));
    void *move=((void *(*)(void *,void *,unsigned long,BqPoint,unsigned long,double,long,void *,long,long,float))send)(
        type("NSEvent"),name("mouseEventWithType:location:modifierFlags:timestamp:windowNumber:context:eventNumber:clickCount:pressure:"),
        5,at,0x1e0000,when,number,NULL,0,0,0);
    void *app=((void *(*)(void *,void *))send)(type("NSApplication"),name("sharedApplication"));
    if(move)((void (*)(void *,void *,void *,signed char))send)(app,name("postEvent:atStart:"),move,0);
}
int32_t bq_pinch(void){
    static int ready;
    if(!ready){
        void *(*type)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"objc_getClass");
        void *(*name)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"sel_registerName");
        signed char (*add)(void *,void *,void *,const char *)=(signed char (*)(void *,void *,void *,const char *))dlsym(RTLD_DEFAULT,"class_addMethod");
        void *view=type?type("UiMetalView"):NULL;
        if(view && name && add){ready=1;add(view,name("magnifyWithEvent:"),(void *)pinch_event,"v@:@");}
    }
    int32_t much=(int32_t)(pinched*1000+0.5);
    pinched=1;
    return much;
}
int32_t bq_full_screen(void){
    void *(*type)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"objc_getClass");
    void *(*name)(const char *)=(void *(*)(const char *))dlsym(RTLD_DEFAULT,"sel_registerName");
    void *send=dlsym(RTLD_DEFAULT,"objc_msgSend");
    void *app=type?type("NSApplication"):NULL;
    if(!app || !name || !send)return 0;
    app=((void *(*)(void *,void *))send)(app,name("sharedApplication"));
    return (((unsigned long(*)(void *,void *))send)(app,name("currentSystemPresentationOptions"))>>10)&1;
}
#else
int32_t bq_full_screen(void){return 0;}
int32_t bq_drag_window(void){return 0;}
int32_t bq_zoom_window(void){return 0;}
int32_t bq_pinch(void){return 1000;}
#endif
