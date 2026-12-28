/* EmoClip: standalone x64 Win32 region capture, no CRT. */
#define API __declspec(dllimport)
typedef void *HANDLE, *HWND, *HDC, *HBITMAP, *HGDIOBJ, *HINSTANCE, *HICON, *HCURSOR, *HBRUSH, *HMENU, *HGLOBAL;
typedef unsigned long DWORD, UINT, ULONG; typedef long LONG; typedef unsigned short WORD, WCHAR; typedef int BOOL; typedef unsigned long long UPTR, WPARAM, SIZE_T; typedef long long LPARAM, LRESULT; typedef unsigned char BYTE;
typedef struct { LONG x,y; } POINT;
typedef struct { LONG left,top,right,bottom; } RECT;
typedef struct { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; DWORD lPrivate; } MSG;
typedef struct { HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore,fIncUpdate; BYTE reserved[32]; } PAINTSTRUCT;
typedef LRESULT (*WNDPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct { UINT cbSize,style; WNDPROC lpfnWndProc; int cbClsExtra,cbWndExtra; HINSTANCE hInstance; HICON hIcon; HCURSOR hCursor; HBRUSH hbrBackground; const WCHAR *lpszMenuName,*lpszClassName; HICON hIconSm; } WNDCLASSEXW;
typedef struct { DWORD biSize; LONG biWidth,biHeight; WORD biPlanes,biBitCount; DWORD biCompression,biSizeImage; LONG biXPelsPerMeter,biYPelsPerMeter; DWORD biClrUsed,biClrImportant; } BITMAPINFOHEADER;
typedef struct { BITMAPINFOHEADER bmiHeader; DWORD bmiColors[1]; } BITMAPINFO;
typedef struct { DWORD cbSize; HWND hWnd; UINT uID,uFlags,uCallbackMessage; HICON hIcon; WCHAR szTip[128]; DWORD dwState,dwStateMask; WCHAR szInfo[256]; UINT uTimeout; WCHAR szInfoTitle[64]; DWORD dwInfoFlags; BYTE guidItem[16]; HICON hBalloonIcon; } NOTIFYICONDATAW;
_Static_assert(sizeof(WNDCLASSEXW)==80 && sizeof(PAINTSTRUCT)==72 && sizeof(MSG)==48 && sizeof(NOTIFYICONDATAW)==976 && sizeof(BITMAPINFOHEADER)==40, "Win64 ABI mismatch");
#define NULL ((void*)0)
#define RES(n) ((const WCHAR *)(UPTR)(n))
#define WM_DESTROY 2
#define WM_ACTIVATE 6
#define WM_CANCELMODE 0x1f
#define WM_PAINT 15
#define WM_CLOSE 16
#define WM_ERASEBKGND 20
#define WM_DISPLAYCHANGE 0x7e
#define WM_POWERBROADCAST 0x218
#define PBT_APMSUSPEND 4
#define PBT_APMRESUMEAUTOMATIC 18
#define WM_DPICHANGED 0x02e0
#define WM_KEYDOWN 0x100
#define WM_SYSKEYDOWN 0x104
#define WM_SYSKEYUP 0x105
#define WM_TIMER 0x113
#define WM_MOUSEMOVE 0x200
#define WM_LBUTTONDOWN 0x201
#define WM_LBUTTONUP 0x202
#define WM_RBUTTONUP 0x205
#define WM_CONTEXTMENU 0x7b
#define WM_CAPTURECHANGED 0x215
#define WM_HOTKEY 0x312
#define WM_TRAY 0x8001
#define MOD_CTRL_ALT_NOREPEAT 0x4003
#define SRCCOPY 0x00cc0020UL
#define CAPTUREBLT 0x40000000UL
#define WS_POPUP 0x80000000UL
#define WS_EX_TOPMOST 8
#define WS_EX_TOOLWINDOW 0x80
#define SWP_SHOWWINDOW 0x40
#define SW_HIDE 0
#define SW_SHOW 5
#define CF_DIB 8
#define CF_DIBV5 17
#define TIMER_CAPTURE 1
#define TIMER_COPY 2
#define TIMER_TOAST 3
#define TIMER_TRAY 4
#define TIMER_HOTKEY 5
#define MAX_HOTKEY_ATTEMPTS 10
#define MAX_TRAY_RETRIES 20
#define MAX_LOG_BYTES (1024LL*1024)
#define MAX_DESKTOP_BYTES (384ULL*1024*1024)
#define ID_RETRY 3
#define MAX_IMAGE_BYTES (256ULL*1024*1024)
#define GMEM_MOVEABLE 2
#define MB_ICONERROR 0x10
#define ID_CAPTURE 1
#define ID_EXIT 2
API HINSTANCE GetModuleHandleW(const WCHAR*);
API HINSTANCE LoadLibraryExW(const WCHAR*,HANDLE,DWORD);
API void (*GetProcAddress(HINSTANCE,const char*))(void);
API void ExitProcess(UINT);
API HANDLE CreateMutexW(void*,BOOL,const WCHAR*);
API DWORD GetLastError(void);
API BOOL CloseHandle(HANDLE);
API void Sleep(DWORD);
API DWORD GetTempPathW(DWORD,WCHAR*);
API HANDLE CreateFileW(const WCHAR*,DWORD,DWORD,void*,DWORD,DWORD,HANDLE);
API BOOL WriteFile(HANDLE,const void*,DWORD,DWORD*,void*);
API BOOL GetFileSizeEx(HANDLE,long long*);
API UPTR GetTickCount64(void);
API BOOL QueryPerformanceCounter(long long*);
API BOOL QueryPerformanceFrequency(long long*);
API HGLOBAL GlobalAlloc(UINT,SIZE_T);
API void *GlobalLock(HGLOBAL);
API BOOL GlobalUnlock(HGLOBAL);
API HGLOBAL GlobalFree(HGLOBAL);
API SIZE_T GlobalSize(HGLOBAL);
API WCHAR *GetCommandLineW(void);
API DWORD GetModuleFileNameW(HINSTANCE,WCHAR*,DWORD);
API UINT GetPrivateProfileIntW(const WCHAR*,const WCHAR*,int,const WCHAR*);
API BOOL WritePrivateProfileStringW(const WCHAR*,const WCHAR*,const WCHAR*,const WCHAR*);
API LONG RegOpenKeyExW(HANDLE,const WCHAR*,DWORD,DWORD,HANDLE*);
API LONG RegQueryValueExW(HANDLE,const WCHAR*,DWORD*,DWORD*,BYTE*,DWORD*);
API LONG RegSetValueExW(HANDLE,const WCHAR*,DWORD,DWORD,const BYTE*,DWORD);
API LONG RegDeleteValueW(HANDLE,const WCHAR*);
API LONG RegCloseKey(HANDLE);
API BOOL SetProcessDPIAware(void);
typedef BOOL (*SetDpiContextFn)(HANDLE);
static void init_dpi(void){
    HINSTANCE user32=GetModuleHandleW(L"user32.dll");
    SetDpiContextFn set_context=user32?(SetDpiContextFn)GetProcAddress(user32,"SetProcessDpiAwarenessContext"):NULL;
    if(set_context && (set_context((HANDLE)(LPARAM)-4) || set_context((HANDLE)(LPARAM)-3))) return;
    SetProcessDPIAware();
}
API WORD RegisterClassExW(const WNDCLASSEXW*);
API HWND CreateWindowExW(DWORD,const WCHAR*,const WCHAR*,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*);
API LRESULT DefWindowProcW(HWND,UINT,WPARAM,LPARAM);
API BOOL DestroyWindow(HWND);
API BOOL GetClientRect(HWND,RECT*);
API BOOL SetWindowTextW(HWND,const WCHAR*);
API BOOL EnableWindow(HWND,BOOL);
API HWND GetCapture(void);
API BOOL RegisterHotKey(HWND,int,UINT,UINT);
API BOOL UnregisterHotKey(HWND,int);
API UINT RegisterWindowMessageW(const WCHAR*);
API BOOL GetMessageW(MSG*,HWND,UINT,UINT);
API BOOL TranslateMessage(const MSG*);
API LRESULT DispatchMessageW(const MSG*);
API void PostQuitMessage(int);
API BOOL PostMessageW(HWND,UINT,WPARAM,LPARAM);
API LRESULT SendMessageW(HWND,UINT,WPARAM,LPARAM);
API BOOL EndMenu(void);
API BOOL IsWindow(HWND);
API int MessageBoxW(HWND,const WCHAR*,const WCHAR*,UINT);
API HICON LoadIconW(HINSTANCE,const WCHAR*);
API HANDLE LoadImageW(HINSTANCE,const WCHAR*,UINT,int,int,UINT);
API HCURSOR LoadCursorW(HINSTANCE,const WCHAR*);
API int GetSystemMetrics(int);
API HDC GetDC(HWND);
API int ReleaseDC(HWND,HDC);
API BOOL GetCursorPos(POINT*);
API short GetKeyState(int);
API BOOL EnumWindows(BOOL (*)(HWND,LPARAM),LPARAM);
API BOOL IsWindowVisible(HWND);
API BOOL IsIconic(HWND);
API HWND GetShellWindow(void);
API BOOL GetWindowRect(HWND,RECT*);
API UPTR GetWindowLongPtrW(HWND,int);
API int GetClassNameW(HWND,WCHAR*,int);
API HWND GetForegroundWindow(void);
API BOOL SetForegroundWindow(HWND);
API HWND SetFocus(HWND);
API BOOL SetWindowPos(HWND,HWND,int,int,int,int,UINT);
API BOOL ShowWindow(HWND,int);
API BOOL InvalidateRect(HWND,const RECT*,BOOL);
API BOOL UpdateWindow(HWND);
API HDC BeginPaint(HWND,PAINTSTRUCT*);
API BOOL EndPaint(HWND,const PAINTSTRUCT*);
API int FrameRect(HDC,const RECT*,HBRUSH);
API HWND SetCapture(HWND);
API BOOL ReleaseCapture(void);
API BOOL OpenClipboard(HWND);
API BOOL EmptyClipboard(void);
API HANDLE SetClipboardData(UINT,HANDLE);
API BOOL CloseClipboard(void);
API HANDLE GetClipboardData(UINT);
API DWORD GetClipboardSequenceNumber(void);
API HWND GetClipboardOwner(void);
API HANDLE MonitorFromPoint(POINT,DWORD);
typedef struct { DWORD cbSize; RECT rcMonitor,rcWork; DWORD dwFlags; } MONITORINFO;
API BOOL GetMonitorInfoW(HANDLE,MONITORINFO*);
API int FillRect(HDC,const RECT*,HBRUSH);
API int DrawTextW(HDC,const WCHAR*,int,RECT*,UINT);
API DWORD SetTextColor(HDC,DWORD);
API int SetBkMode(HDC,int);
API HBRUSH CreateSolidBrush(DWORD);
API DWORD SetDCBrushColor(HDC,DWORD);
API DWORD GetGuiResources(HANDLE,DWORD);
API HANDLE GetCurrentProcess(void);
typedef struct { DWORD cb,PageFaultCount; SIZE_T PeakWorkingSetSize,WorkingSetSize,QuotaPeakPagedPoolUsage,QuotaPagedPoolUsage,QuotaPeakNonPagedPoolUsage,QuotaNonPagedPoolUsage,PagefileUsage,PeakPagefileUsage,PrivateUsage; } PROCESS_MEMORY_COUNTERS_EX;
_Static_assert(sizeof(PROCESS_MEMORY_COUNTERS_EX)==80,"Win64 memory counters ABI");
API BOOL K32GetProcessMemoryInfo(HANDLE,PROCESS_MEMORY_COUNTERS_EX*,DWORD);
API HMENU CreatePopupMenu(void);
API BOOL AppendMenuW(HMENU,UINT,UPTR,const WCHAR*);
API BOOL DestroyMenu(HMENU);
API UINT TrackPopupMenu(HMENU,UINT,int,int,int,HWND,const RECT*);
API UPTR SetTimer(HWND,UPTR,UINT,void*);
API BOOL KillTimer(HWND,UPTR);
API HDC CreateCompatibleDC(HDC);
API HBITMAP CreateDIBSection(HDC,const BITMAPINFO*,UINT,void**,HANDLE,DWORD);
API HGDIOBJ SelectObject(HDC,HGDIOBJ);
API HGDIOBJ GetStockObject(int);
API BOOL DeleteObject(HGDIOBJ);
API BOOL DeleteDC(HDC);
API BOOL BitBlt(HDC,int,int,int,int,HDC,int,int,DWORD);
API BOOL StretchBlt(HDC,int,int,int,int,HDC,int,int,int,int,DWORD);
API int StretchDIBits(HDC,int,int,int,int,int,int,int,int,const void*,const BITMAPINFO*,UINT,DWORD);
API int SetStretchBltMode(HDC,int);
API BOOL GdiFlush(void);
API BOOL PatBlt(HDC,int,int,int,int,DWORD);
API BOOL Shell_NotifyIconW(DWORD,NOTIFYICONDATAW*);

static HWND host,overlay,previous,toast,pinWindow,settingsWindow;
static HWND settingsButtons[5];
static HGLOBAL pinImage;
static int pinW,pinH;
static int magnifier;
static RECT magRect,magSource;
static POINT magPoint;
static HGLOBAL cached;
static SIZE_T cachedBytes;
static int cachedW,cachedH,pending,attempts,toastKind,retryRegistered,selftest,copyInProgress;
static UPTR deadline,copyDue;
static DWORD initialSequence;
static HWND initialOwner;
static WCHAR toastLine[100];
static HDC origDC,dimDC,frameDC;
static HBITMAP origBmp,dimBmp,frameBmp;
static HGDIOBJ origOld,dimOld,frameOld;
static DWORD *origPixels,*dimPixels,*framePixels;
static int vx,vy,vw,vh,active,dragging;
static POINT a,b;
static RECT drawn,labelRect;
static int precision,windowMode,windowPressed;
#define MAX_WINDOWS 512
static RECT windowRects[MAX_WINDOWS];
static int windowCount;
typedef LONG (*DwmAttributeFn)(HWND,DWORD,void*,DWORD);
static DwmAttributeFn dwmAttribute;
static NOTIFYICONDATAW tray;
static UINT taskbarCreated;
static int trayRetries, captureQueued, placingOverlay, shuttingDown;
static int closeRequested, menuActive, starting, finishing;
static int captureRegistered,hotkeyAttempts,snapshotRetryable;
static UPTR hotkeyDue;
static UPTR captureDue, toastDue;
static long long qpcFrequency;
static DWORD gdiBaseline,userBaseline;
static const WCHAR title[]=L"EmoClip";
/* UI preferences are loaded once, written only on an explicit menu action. */
static WCHAR configPath[1024];
static unsigned theme=0,noticeMode=0,showSize=1;
static const DWORD themeColors[]={0xe65cf5,0xa84bff,0xff85b0,0xffe6a0}; /* COLORREF */
static const WCHAR *themeNames[]={L"Classic",L"Emo Pink",L"Violet",L"Ice"};
#define ID_STARTUP 10
#define ID_STARTUP_REMOVE 11
#define ID_THEME_FIRST 20
#define ID_NOTICE 30
#define ID_SIZE 31
#define ID_PIN 40
#define ID_SETTINGS 41
#define ID_UNPIN 42
#define MAX_PIN_BYTES (32ULL*1024*1024)

/* Local diagnostic events only, no screenshot pixels, input text or window titles. */
static WCHAR logpath[1024];
static void log_event(const char *event){
    if(!logpath[0])return;
    HANDLE f=CreateFileW(logpath,0x84,3,NULL,4,0x80,NULL); /* append + read attributes */
    if(f==(HANDLE)-1)return;
    long long size=0;
    if(!GetFileSizeEx(f,&size) || size<0){CloseHandle(f);return;}
    if(size>MAX_LOG_BYTES-160){
        CloseHandle(f);
        f=CreateFileW(logpath,0x40000000UL,3,NULL,2,0x80,NULL);
        if(f==(HANDLE)-1)return;
        static const char marker[]="0 LOG_RESET_SIZE_LIMIT\r\n";
        DWORD written;WriteFile(f,marker,sizeof(marker)-1,&written,NULL);
    }
    char line[160],rev[24]; unsigned n=0,k=0; UPTR t=GetTickCount64();
    do{rev[k++]=(char)('0'+t%10);t/=10;}while(t);
    while(k)line[n++]=rev[--k]; line[n++]=' ';
    while(*event && n<sizeof(line)-2)line[n++]=*event++;
    line[n++]='\r';line[n++]='\n';DWORD written;WriteFile(f,line,n,&written,NULL);CloseHandle(f);
}
static void init_log(void){
    DWORD n=GetTempPathW(1000,logpath);
    if(!n || n>=1000){logpath[0]=0;return;}
    const WCHAR *name=L"EmoClip.log";while(*name)logpath[n++]=*name++;logpath[n]=0;
    HANDLE f=CreateFileW(logpath,0x40000000UL,3,NULL,2,0x80,NULL);
    if(f!=(HANDLE)-1)CloseHandle(f);
    log_event("START v0.1.7.3");
}
static void log_error(const char*,DWORD);
static long long perf_now(void){long long t=0;return qpcFrequency>0 && QueryPerformanceCounter(&t)?t:0;}
static void perf_log(const char *event,long long start){
    long long end=perf_now();if(start>0 && end>=start){
        UPTR ticks=(UPTR)(end-start),freq=(UPTR)qpcFrequency;
        UPTR us=(ticks/freq)*1000000ULL+(ticks%freq)*1000000ULL/freq;
        log_error(event,(DWORD)(us>0xffffffffULL?0xffffffffULL:us));
    }
}
static void audit_resources(void){
    DWORD g=GetGuiResources(GetCurrentProcess(),0),u=GetGuiResources(GetCurrentProcess(),1);
    log_error("GDI_COUNT",g);log_error("USER_COUNT",u);
    log_error("CACHE_BYTES",(DWORD)cachedBytes);
    PROCESS_MEMORY_COUNTERS_EX memory;memory.cb=sizeof(memory);
    if(K32GetProcessMemoryInfo(GetCurrentProcess(),&memory,sizeof(memory))){
        log_error("PRIVATE_KIB",(DWORD)(memory.PrivateUsage/1024));
        log_error("WORKING_SET_KIB",(DWORD)(memory.WorkingSetSize/1024));
    }
    if(g>gdiBaseline)log_event("GDI_ABOVE_BASELINE");
    if(u>userBaseline)log_event("USER_ABOVE_BASELINE");
}
static int release_surface(HDC dc,HBITMAP bmp,HGDIOBJ old){
    int ok=1;
    /* Delete the memory DC first, so even a failed restore cannot leave the
       owned bitmap selected into this DC. Never delete the borrowed old object. */
    if(dc && old && old!=(HGDIOBJ)-1){HGDIOBJ result=SelectObject(dc,old);if(!result || result==(HGDIOBJ)-1)log_event("GDI_RESTORE_FAILED");}
    if(dc && !DeleteDC(dc)){ok=0;log_event("GDI_DELETE_DC_FAILED");}
    if(bmp && !DeleteObject(bmp)){ok=0;log_event("GDI_DELETE_BITMAP_FAILED");}
    return ok;
}
static int free_images(void){
    GdiFlush();
    int ok=release_surface(frameDC,frameBmp,frameOld);
    ok=release_surface(origDC,origBmp,origOld) && ok;
    ok=release_surface(dimDC,dimBmp,dimOld) && ok;
    frameDC=origDC=dimDC=NULL;frameBmp=origBmp=dimBmp=NULL;
    frameOld=origOld=dimOld=NULL;framePixels=origPixels=dimPixels=NULL;
    return ok;
}
static void finish(void){
    if(finishing)return;finishing=1;
    log_event("FINISH");
    dragging=0; windowPressed=0; precision=0; windowMode=0; active=0;
    magnifier=0;magRect=(RECT){0,0,0,0};
    if(GetCapture()==overlay && !ReleaseCapture())log_event("RELEASE_CAPTURE_FAILED");
    int ownedFocus=(GetForegroundWindow()==overlay);
    ShowWindow(overlay,SW_HIDE);
    free_images();
    if(previous && ownedFocus) SetForegroundWindow(previous);
    previous=NULL;
    audit_resources();finishing=0;
}
static int clamp(int x,int max){return x<0?0:x>max?max:x;}
static int cursor(POINT *p){
    if(!GetCursorPos(p))return 0;
    p->x=clamp(p->x-vx,vw);p->y=clamp(p->y-vy,vh);return 1;
}
static int acquire_mouse(HWND hwnd){
    SetCapture(hwnd);
    /* SetCapture returns the previous owner, not a success flag. */
    return GetCapture()==hwnd;
}
static RECT region(void){RECT r; r.left=a.x<b.x?a.x:b.x; r.right=a.x>b.x?a.x:b.x; r.top=a.y<b.y?a.y:b.y; r.bottom=a.y>b.y?a.y:b.y; return r;}
/* Geometry shared with the host-side regression test. Screen rectangles are
   translated to the frozen desktop, then clipped before they can be sampled. */
static int valid_rect(RECT r){return r.left<r.right && r.top<r.bottom;}
static int same_rect(RECT r,RECT t){return r.left==t.left && r.top==t.top && r.right==t.right && r.bottom==t.bottom;}
static RECT local_rect(RECT r){
    r.left=clamp(r.left-vx,vw);r.right=clamp(r.right-vx,vw);
    r.top=clamp(r.top-vy,vh);r.bottom=clamp(r.bottom-vy,vh);return r;
}
static RECT pick_window(POINT p){
    for(int i=0;i<windowCount;i++){RECT r=windowRects[i];if(p.x>=r.left && p.x<r.right && p.y>=r.top && p.y<r.bottom)return r;}
    return (RECT){0,0,0,0};
}
static void adjust_point(POINT *p,int dx,int dy){p->x=clamp(p->x+dx,vw);p->y=clamp(p->y+dy,vh);}
static RECT place_label(RECT r,RECT bounds){
    if(!valid_rect(r)||!valid_rect(bounds))return (RECT){0,0,0,0};
    int w=bounds.right-bounds.left,h=bounds.bottom-bounds.top;
    if(w>142)w=142;if(h>24)h=24;
    int x=r.left,y=r.top-h-4;
    if(y<bounds.top)y=r.top+4;
    if(x<bounds.left)x=bounds.left;if(x>bounds.right-w)x=bounds.right-w;
    if(y<bounds.top)y=bounds.top;if(y>bounds.bottom-h)y=bounds.bottom-h;
    return (RECT){x,y,x+w,y+h};
}
static int equal_w(const WCHAR *x,const WCHAR *y){while(*x && *x==*y){x++;y++;}return *x==*y;}
static BOOL collect_window(HWND hwnd,LPARAM unused){
    (void)unused;
    if(windowCount>=MAX_WINDOWS)return 0;
    if(hwnd==host||hwnd==overlay||hwnd==toast||hwnd==GetShellWindow()||!IsWindowVisible(hwnd)||IsIconic(hwnd))return 1;
    if(GetWindowLongPtrW(hwnd,-20)&0x20)return 1; /* WS_EX_TRANSPARENT */
    WCHAR name[64];if(GetClassNameW(hwnd,name,64)>0 && (equal_w(name,L"Progman")||equal_w(name,L"WorkerW")))return 1;
    DWORD cloaked=0;
    if(dwmAttribute && dwmAttribute(hwnd,14,&cloaked,sizeof(cloaked))==0 && cloaked)return 1;
    RECT r;
    if(!dwmAttribute || dwmAttribute(hwnd,9,&r,sizeof(r))!=0){if(!GetWindowRect(hwnd,&r))return 1;}
    r=local_rect(r);if(valid_rect(r))windowRects[windowCount++]=r;
    return 1;
}
/* The private cache never transfers ownership to Windows. Each attempt makes
   fresh movable blocks. Never free a handle accepted by SetClipboardData. */
static void free_cache(void){if(cached)GlobalFree(cached);cached=NULL;cachedBytes=0;cachedW=cachedH=0;}
static void log_error(const char *event,DWORD err){
    char buf[120],rev[12];unsigned n=0,k=0;
    while(*event && n<96)buf[n++]=*event++;
    buf[n++]=' ';do{rev[k++]=(char)('0'+err%10);err/=10;}while(err);
    while(k)buf[n++]=rev[--k];buf[n]=0;log_event(buf);
}
static int cache_region(RECT r){
    if(r.left<0 || r.top<0 || r.right<0 || r.bottom<0 || r.left>vw || r.top>vh || r.right>vw || r.bottom>vh || !origPixels){log_event("CROP_OUT_OF_BOUNDS");return -1;}
    int w=r.right-r.left,h=r.bottom-r.top;
    if(w<1 || h<1){log_event("EMPTY_REGION");return 0;}
    SIZE_T pixels=(SIZE_T)w*h,bytes=40+pixels*4;
    if(bytes>MAX_IMAGE_BYTES){log_event("REGION_TOO_LARGE");return -1;}
    HGLOBAL mem=GlobalAlloc(GMEM_MOVEABLE,bytes);
    if(!mem){log_error("CACHE_ALLOC_FAILED",GetLastError());return -1;}
    BITMAPINFOHEADER *hdr=(BITMAPINFOHEADER*)GlobalLock(mem);
    if(!hdr){log_error("CACHE_LOCK_FAILED",GetLastError());GlobalFree(mem);return -1;}
    *hdr=(BITMAPINFOHEADER){40,w,h,1,32,0,(DWORD)(pixels*4),0,0,0,0};
    DWORD *out=(DWORD*)(hdr+1);
    if(!GdiFlush()){log_event("CROP_GDI_FLUSH_FAILED");GlobalUnlock(mem);GlobalFree(mem);return -1;}
    for(int y=0;y<h;y++){
        const DWORD *src=origPixels+(SIZE_T)(r.bottom-1-y)*vw+r.left;
        for(int x=0;x<w;x++)out[(SIZE_T)y*w+x]=src[x]|0xff000000UL;
    }
    GlobalUnlock(mem);free_cache();cached=mem;cachedBytes=bytes;cachedW=w;cachedH=h;
    log_event("CACHE_READY");return 1;
}
static void bytes_copy(BYTE *dst,const BYTE *src,SIZE_T n){for(SIZE_T i=0;i<n;i++)dst[i]=src[i];}
static int bytes_equal(const BYTE *a1,const BYTE *a2,SIZE_T n){for(SIZE_T i=0;i<n;i++)if(a1[i]!=a2[i])return 0;return 1;}
static void v5_header(BYTE *dst,const BYTE *src){
    for(int i=0;i<124;i++)dst[i]=0;
    bytes_copy(dst,src,40);
    DWORD *d=(DWORD*)dst;d[0]=124;d[4]=3; /* BI_BITFIELDS */
    d[10]=0x00ff0000;d[11]=0x0000ff00;d[12]=0x000000ff;d[13]=0xff000000;
    d[14]=0x73524742; /* LCS_sRGB */
    d[27]=4; /* LCS_GM_IMAGES */
}
static HGLOBAL make_copy(const BYTE *src,int v5){
    SIZE_T size=cachedBytes+(v5?84:0);
    HGLOBAL mem=GlobalAlloc(GMEM_MOVEABLE,size);if(!mem)return NULL;
    BYTE *dst=(BYTE*)GlobalLock(mem);if(!dst){GlobalFree(mem);return NULL;}
    if(v5){v5_header(dst,src);bytes_copy(dst+124,src+40,cachedBytes-40);}
    else bytes_copy(dst,src,cachedBytes);
    GlobalUnlock(mem);return mem;
}
static int verify_format(UINT fmt,const BYTE *src){
    HGLOBAL h=(HGLOBAL)GetClipboardData(fmt);if(!h)return 0;
    int v5=fmt==CF_DIBV5; SIZE_T bytes=cachedBytes+(v5?84:0);
    if(GlobalSize(h)<bytes)return 0;
    const BYTE *data=(const BYTE*)GlobalLock(h);if(!data)return 0;
    int ok;
    if(v5){DWORD expected[31];v5_header((BYTE*)expected,src);ok=bytes_equal(data,(BYTE*)expected,124)&&bytes_equal(data+124,src+40,cachedBytes-40);}
    else ok=bytes_equal(data,src,cachedBytes);
    GlobalUnlock(h);return ok;
}
/* 1=both verified, 2=DIB verified, 0=retryable busy/empty failure,
   -1=write/verification failure, -2=allocation failure, -3=clipboard changed. */
static int write_clipboard(int guard){
    if(!cached)return -2;
    const BYTE *src=(const BYTE*)GlobalLock(cached);if(!src)return -2;
    HGLOBAL dib=NULL,v5=NULL;
    /* A busy clipboard must not cause repeated large allocations. */
    if(!OpenClipboard(host)){DWORD err=GetLastError();GlobalUnlock(cached);if(attempts==1)log_error("CLIPBOARD_BUSY",err);return 0;}
    int result=0;
    if(guard && (!initialSequence || GetClipboardSequenceNumber()!=initialSequence || GetClipboardOwner()!=initialOwner)){result=-3;goto done;}
    dib=make_copy(src,0);if(!dib){log_error("DIB_ALLOC_FAILED",GetLastError());result=-2;goto done;}
    v5=make_copy(src,1);if(!v5)log_event("V5_ALLOC_FAILED");
    if(!EmptyClipboard()){log_error("EMPTY_CLIPBOARD_FAILED",GetLastError());goto done;}
    if(!SetClipboardData(CF_DIB,dib)){
        log_error("SET_DIB_FAILED",GetLastError());
        /* The clipboard is still open; a failed SetClipboardData has not
           transferred ownership. One retry cannot overwrite a newer copy. */
        if(!SetClipboardData(CF_DIB,dib)){log_event("SET_DIB_RECOVERY_FAILED");result=-1;goto done;}
        log_event("SET_DIB_RECOVERED");
    }
    dib=NULL; /* ownership transferred */
    int v5set=0;
    if(v5){if(SetClipboardData(CF_DIBV5,v5)){v5=NULL;v5set=1;}else log_error("SET_V5_FAILED",GetLastError());}
    if(!verify_format(CF_DIB,src))log_event("VERIFY_DIB_FAILED");
    else if(!v5set){result=2;goto done;}
    else if(verify_format(CF_DIBV5,src)){result=1;goto done;}
    else log_event("VERIFY_V5_FAILED");
    /* A bad advertised format may be preferred by the paste target. Republish
       only a fresh DIB, once, in this same open clipboard transaction. */
    result=-1;dib=make_copy(src,0);
    if(!dib){log_event("DIB_FALLBACK_ALLOC_FAILED");goto done;}
    if(!EmptyClipboard()){log_error("DIB_FALLBACK_EMPTY_FAILED",GetLastError());goto done;}
    if(!SetClipboardData(CF_DIB,dib)){log_error("DIB_FALLBACK_SET_FAILED",GetLastError());goto done;}
    dib=NULL;
    if(verify_format(CF_DIB,src)){result=2;log_event("DIB_FALLBACK_VERIFIED");}
    else log_event("DIB_FALLBACK_VERIFY_FAILED");
 done:
    if(!CloseClipboard()){log_error("CLOSE_CLIPBOARD_FAILED",GetLastError());result=-1;}
    if(dib)GlobalFree(dib);if(v5)GlobalFree(v5);GlobalUnlock(cached);return result;
}
static void append_w(WCHAR *dst,int *n,const WCHAR *s){while(*s && *n<98)dst[(*n)++]=*s++;dst[*n]=0;}
static void append_num(WCHAR *dst,int *n,unsigned v){WCHAR rev[12];int k=0;do{rev[k++]=(WCHAR)(L'0'+v%10);v/=10;}while(v);while(k && *n<98)dst[(*n)++]=rev[--k];dst[*n]=0;}
static DWORD accent_color(void){return themeColors[theme];}
static void hide_toast(void){toastDue=0;if(toast){KillTimer(host,TIMER_TOAST);ShowWindow(toast,SW_HIDE);}}
static const WCHAR *toast_title(void){switch(toastKind){case 1:return L"EmoClip | Copied";case 2:return L"EmoClip | Retrying";case 3:return L"EmoClip | Copy failed";case 5:return L"EmoClip | Settings";case 6:return L"EmoClip | Settings failed";default:return L"EmoClip | No selection";}}
static void show_toast(int kind,const WCHAR *detail,UINT ms){
    if(selftest || !toast)return;
    if(kind==1){if(noticeMode==2){hide_toast();return;}if(noticeMode==1)ms=2200;}
    toastKind=kind;int n=0;toastLine[0]=0;
    if(kind==1){append_num(toastLine,&n,cachedW);append_w(toastLine,&n,L" x ");append_num(toastLine,&n,cachedH);append_w(toastLine,&n,L" px | ");}
    append_w(toastLine,&n,detail);
    POINT p={0,0};GetCursorPos(&p);MONITORINFO mi={sizeof(mi),{0,0,0,0},{0,0,0,0},0};
    if(!GetMonitorInfoW(MonitorFromPoint(p,2),&mi))mi.rcWork=(RECT){0,0,GetSystemMetrics(0),GetSystemMetrics(1)};
    int w=290,h=66;SetWindowPos(toast,(HWND)-1,mi.rcWork.right-w-16,mi.rcWork.bottom-h-16,w,h,0x10|SWP_SHOWWINDOW);
    InvalidateRect(toast,NULL,0);UpdateWindow(toast);KillTimer(host,TIMER_TOAST);
    toastDue=GetTickCount64()+ms;
    if(!SetTimer(host,TIMER_TOAST,ms,NULL))hide_toast();
}
static void stop_copy(void){pending=0;copyDue=0;KillTimer(host,TIMER_COPY);}
static void cancel_copy(void){if(pending){stop_copy();log_event("COPY_RETRY_CANCELLED");}}
static void copy_attempt(void){
    if(!pending || copyInProgress)return;
    UPTR now=GetTickCount64();
    if(copyDue && now<copyDue)return;
    if(attempts && now>=deadline){stop_copy();log_event("COPY_TIMEOUT_CACHE_RETAINED");show_toast(3,L"Saved in RAM | retry from tray",2200);return;}
    attempts++;
    copyInProgress=1;long long t=perf_now();int result=write_clipboard(attempts>1);copyInProgress=0;
    if(!pending)return; /* cancelled while a synchronous clipboard API ran */
    perf_log("CLIPBOARD_ATTEMPT_US",t);
    if(result>0){stop_copy();log_event(result==1?"COPY_VERIFIED_DIB_V5":"COPY_VERIFIED_DIB");show_toast(1,result==1?L"Verified":L"Verified (DIB)",1000);return;}
    if((result==0 || (result==-2 && attempts<3)) && GetTickCount64()<deadline){
        if(result==-2)log_event("COPY_ALLOC_RETRY");
        copyDue=GetTickCount64()+50;
        if(attempts==1){show_toast(2,result==-2?L"Allocation failed | trying again":L"Clipboard busy | trying again",2000);if(!SetTimer(host,TIMER_COPY,50,NULL)){stop_copy();log_event("COPY_TIMER_FAILED");show_toast(3,L"Saved in RAM | retry from tray",2200);}}
        return;
    }
    stop_copy();log_event(result==-3?"CLIPBOARD_CHANGED_CACHE_RETAINED":"COPY_FAILED_CACHE_RETAINED");
    show_toast(3,result==-3?L"Clipboard changed | retry from tray":L"Saved in RAM | retry from tray",2500);
}
static void begin_copy(void){
    if(copyInProgress)return;
    cancel_copy();if(!cached){show_toast(4,L"No screenshot in RAM",1200);return;}
    initialSequence=GetClipboardSequenceNumber();initialOwner=GetClipboardOwner();attempts=0;copyDue=0;deadline=GetTickCount64()+2000;pending=1;copy_attempt();
}
static LRESULT toast_proc(HWND hwnd,UINT m,WPARAM wp,LPARAM lp){
    if(m==0x84)return -1; /* HTTRANSPARENT */
    if(m==0x21)return 3; /* MA_NOACTIVATE */
    if(m==WM_ERASEBKGND)return 1;
    if(m==WM_PAINT){PAINTSTRUCT ps;HDC dc=BeginPaint(hwnd,&ps);
        if(dc){RECT r={0,0,290,66},stripe={0,0,4,66},top={15,7,280,30},bottom={15,31,280,60};
            HBRUSH bg=CreateSolidBrush(0x23151b),accent=CreateSolidBrush((toastKind==1||toastKind==5)?accent_color():toastKind==2?0x37b9f5:0x7777ff);
            if(bg){FillRect(dc,&r,bg);DeleteObject(bg);}if(accent){FillRect(dc,&stripe,accent);DeleteObject(accent);}
            SetBkMode(dc,1);HGDIOBJ old=SelectObject(dc,GetStockObject(17));SetTextColor(dc,0xffffff);
            DrawTextW(dc,toast_title(),-1,&top,0x20|0x800);SetTextColor(dc,0xd5c3d9);DrawTextW(dc,toastLine,-1,&bottom,0x20|0x800|0x8000);
            if(old && old!=(HGDIOBJ)-1)SelectObject(dc,old);
        }EndPaint(hwnd,&ps);return 0;
    }return DefWindowProcW(hwnd,m,wp,lp);
}
static int desktop_size_ok(int w,int h){return w>0 && h>0 && (SIZE_T)w*h<=MAX_DESKTOP_BYTES/12;}
static int desktop_unchanged(void){return vx==GetSystemMetrics(76) && vy==GetSystemMetrics(77) && vw==GetSystemMetrics(78) && vh==GetSystemMetrics(79);}
static int snapshot(void){
    snapshotRetryable=0;
    vx=GetSystemMetrics(76); vy=GetSystemMetrics(77); vw=GetSystemMetrics(78); vh=GetSystemMetrics(79);
    if(!desktop_size_ok(vw,vh)){log_event("DESKTOP_SIZE_LIMIT");return 0;}
    log_error("DESKTOP_BUFFER_BYTES",(DWORD)((SIZE_T)vw*vh*12));
    HDC screen=GetDC(NULL); if(!screen){snapshotRetryable=1;log_event("SNAPSHOT_DC_FAILED");return 0;}
    BITMAPINFO bi={{sizeof(BITMAPINFOHEADER),vw,-vh,1,32,0,0,0,0,0,0},{0}};
    origDC=CreateCompatibleDC(screen); dimDC=CreateCompatibleDC(screen); frameDC=CreateCompatibleDC(screen);
    origBmp=CreateDIBSection(screen,&bi,0,(void**)&origPixels,NULL,0);
    dimBmp=CreateDIBSection(screen,&bi,0,(void**)&dimPixels,NULL,0);
    frameBmp=CreateDIBSection(screen,&bi,0,(void**)&framePixels,NULL,0);
    int ok=0;
    if(origDC && dimDC && frameDC && origBmp && dimBmp && frameBmp && origPixels && dimPixels && framePixels){
        origOld=SelectObject(origDC,origBmp); dimOld=SelectObject(dimDC,dimBmp); frameOld=SelectObject(frameDC,frameBmp);
        if(origOld && dimOld && frameOld && origOld!=(HGDIOBJ)-1 && dimOld!=(HGDIOBJ)-1 && frameOld!=(HGDIOBJ)-1){
            ok=BitBlt(origDC,0,0,vw,vh,screen,vx,vy,SRCCOPY|CAPTUREBLT);
            if(!ok) ok=BitBlt(origDC,0,0,vw,vh,screen,vx,vy,SRCCOPY);
            if(!ok)log_event("SNAPSHOT_BITBLT_FAILED");
        }else log_event("SNAPSHOT_SELECT_FAILED");
    }else log_event("SNAPSHOT_SURFACE_FAILED");
    if(!GdiFlush()){ok=0;log_event("SNAPSHOT_GDI_FLUSH_FAILED");}
    if(!ReleaseDC(NULL,screen)){log_event("SCREEN_DC_RELEASE_FAILED");free_images();return 0;}
    if(!desktop_unchanged()){free_images();log_event("SNAPSHOT_TOPOLOGY_CHANGED");return 0;}
    if(!ok){snapshotRetryable=free_images();if(!snapshotRetryable)log_event("SNAPSHOT_RECOVERY_UNSAFE_CLEANUP");return 0;}
    SIZE_T n=(SIZE_T)vw*vh;
    for(SIZE_T i=0;i<n;i++) framePixels[i]=dimPixels[i]=(origPixels[i]&0x00fefefeUL)>>1;
    drawn=(RECT){0,0,0,0};labelRect=drawn;
    return 1;
}
/* Only repeat a fully cleaned transient failure, once, before showing UI.
   Never re-capture after a topology change, budget rejection, or cancellation. */
static int snapshot_recover(void){
    if(snapshot())return 1;
    if(!snapshotRetryable || closeRequested || shuttingDown || !desktop_unchanged())return 0;
    log_event("SNAPSHOT_RECOVERY_ATTEMPT");
    int ok=snapshot();log_event(ok?"SNAPSHOT_RECOVERED":"SNAPSHOT_RECOVERY_FAILED");return ok;
}
static void start_impl(void){
    if(copyInProgress || shuttingDown || closeRequested || finishing || menuActive)return;
    if(active){log_event("START_IGNORED_ACTIVE");return;}
    cancel_copy();hide_toast();
    log_event("CAPTURE_START");
    previous=GetForegroundWindow();
    long long t=perf_now();
    if(!snapshot_recover()){perf_log("SNAPSHOT_US",t);log_event("SNAPSHOT_FAILED");previous=NULL;audit_resources();show_toast(3,L"Desktop capture failed | see log",2500);return;}
    perf_log("SNAPSHOT_US",t);
    log_event("SNAPSHOT_OK");
    if(closeRequested || shuttingDown){free_images();previous=NULL;return;}
    windowCount=0;EnumWindows(collect_window,0);
    active=1; dragging=0; precision=0;windowMode=0;windowPressed=0;
    magnifier=0;magRect=(RECT){0,0,0,0};
    placingOverlay=1;BOOL shown=SetWindowPos(overlay,(HWND)-1,vx,vy,vw,vh,SWP_SHOWWINDOW);placingOverlay=0;
    if(!shown){log_event("SHOW_FAILED");if(active)finish();show_toast(3,L"Capture window failed | try again",1800);return;}
    if(!active)return;
    if(SetForegroundWindow(overlay) || GetForegroundWindow()==overlay)log_event("FOREGROUND_OK");
    else{log_event("FOREGROUND_DENIED");if(active)finish();show_toast(3,L"Capture focus denied | try again",1800);return;}
    if(!active)return;
    SetFocus(overlay);
    InvalidateRect(overlay,NULL,0); UpdateWindow(overlay);
    log_event("OVERLAY_SHOWN");perf_log("CAPTURE_READY_US",t);
}
static void start(void){
    if(starting)return;starting=1;start_impl();starting=0;
}
/* A pixel is either dimmed, original, or a white one-pixel border.
   Split the old/new rectangles at their inner and outer boundaries. Each
   cell has a constant state; only changed cells are composed and invalidated.
   Draw to the backing DIB first, then present once per paint. */
static int pixel_state(RECT r,int x,int y){
    if(x<r.left || x>=r.right || y<r.top || y>=r.bottom)return 0;
    if(x==r.left || x==r.right-1 || y==r.top || y==r.bottom-1)return 2;
    return 1;
}
static void boundary(int *v,int *n,int x){
    int i=0;while(i<*n && v[i]<x)i++;
    if(i<*n && v[i]==x)return;
    for(int j=*n;j>i;j--)v[j]=v[j-1];v[i]=x;(*n)++;
}
static void edges(RECT r,int *xs,int *nx,int *ys,int *ny){
    if(r.left>=r.right || r.top>=r.bottom)return;
    boundary(xs,nx,r.left);boundary(xs,nx,r.left+1);
    boundary(xs,nx,r.right-1);boundary(xs,nx,r.right);
    boundary(ys,ny,r.top);boundary(ys,ny,r.top+1);
    boundary(ys,ny,r.bottom-1);boundary(ys,ny,r.bottom);
}
static void compose_cell(HWND hwnd,RECT r,int state){
    if(state==2){
        /* Classic preserves the original one-operation white border. */
        int colored=0;
        if(theme){
            HGDIOBJ old=SelectObject(frameDC,GetStockObject(18)); /* DC_BRUSH */
            if(old && old!=(HGDIOBJ)-1){
                DWORD prior=SetDCBrushColor(frameDC,accent_color());
                if(prior!=0xffffffffUL){colored=PatBlt(frameDC,r.left,r.top,r.right-r.left,r.bottom-r.top,0x00f00021UL);SetDCBrushColor(frameDC,prior);}
                SelectObject(frameDC,old);
            }
        }
        if(!colored)PatBlt(frameDC,r.left,r.top,r.right-r.left,r.bottom-r.top,0x00ff0062UL);
    }else{
        BitBlt(frameDC,r.left,r.top,r.right-r.left,r.bottom-r.top,state?origDC:dimDC,r.left,r.top,SRCCOPY);
    }
    InvalidateRect(hwnd,&r,0);
}
/* Lens placement and sampling are pure integer geometry. The lens reads the
   frozen original, never the dimmed/composited frame or the captured output. */
static int lens_layout(POINT p,RECT bounds,RECT *dst,RECT *src){
    int w=bounds.right-bounds.left,h=bounds.bottom-bounds.top;
    if(w<160 || h<160 || p.x<bounds.left || p.x>bounds.right || p.y<bounds.top || p.y>bounds.bottom)return 0;
    int x=p.x+20,y=p.y+20;
    if(x+144>bounds.right)x=p.x-164;
    if(y+144>bounds.bottom)y=p.y-164;
    x=bounds.left+clamp(x-bounds.left,w-144);y=bounds.top+clamp(y-bounds.top,h-144);
    *dst=(RECT){x,y,x+144,y+144};
    x=bounds.left+clamp(p.x-8-bounds.left,w-17);y=bounds.top+clamp(p.y-8-bounds.top,h-17);
    *src=(RECT){x,y,x+17,y+17};return 1;
}
static void refresh_lens(HWND hwnd,POINT p){
    RECT old=magRect;magRect=(RECT){0,0,0,0};
    if(magnifier && precision){
        POINT pt={vx+clamp(p.x,vw-1),vy+clamp(p.y,vh-1)};
        MONITORINFO mi={sizeof(mi),{0,0,0,0},{0,0,0,0},0};RECT bounds={0,0,vw,vh};
        if(GetMonitorInfoW(MonitorFromPoint(pt,2),&mi))bounds=local_rect(mi.rcMonitor);
        if(lens_layout(p,bounds,&magRect,&magSource))magPoint=p;
    }
    if(valid_rect(old))InvalidateRect(hwnd,&old,0);
    if(valid_rect(magRect))InvalidateRect(hwnd,&magRect,0);
    UpdateWindow(hwnd);
}
static void paint_lens(HDC dc){
    if(!valid_rect(magRect) || !origDC)return;
    RECT r=magRect;FillRect(dc,&r,(HBRUSH)GetStockObject(4));
    int x=r.left+4,y=r.top+4;
    int old=SetStretchBltMode(dc,3); /* COLORONCOLOR */
    StretchBlt(dc,x,y,136,136,origDC,magSource.left,magSource.top,17,17,SRCCOPY);
    if(old)SetStretchBltMode(dc,old);
    int px=clamp(magPoint.x-magSource.left,16),py=clamp(magPoint.y-magSource.top,16);
    RECT cell={x+px*8,y+py*8,x+px*8+8,y+py*8+8};
    FrameRect(dc,&cell,(HBRUSH)GetStockObject(0));
    RECT inner={cell.left+1,cell.top+1,cell.right-1,cell.bottom-1};FrameRect(dc,&inner,(HBRUSH)GetStockObject(4));
}
static void update_selection(HWND hwnd,RECT next){
    if(same_rect(next,drawn))return;
    int xs[8],ys[8],nx=0,ny=0;
    edges(drawn,xs,&nx,ys,&ny);edges(next,xs,&nx,ys,&ny);
    for(int y=0;y+1<ny;y++){
        for(int x=0;x+1<nx;){
            int st=pixel_state(next,xs[x],ys[y]);
            if(st==pixel_state(drawn,xs[x],ys[y])){x++;continue;}
            int e=x+1;
            while(e+1<nx && st==pixel_state(next,xs[e],ys[y]) && st!=pixel_state(drawn,xs[e],ys[y]))e++;
            RECT r={xs[x],ys[y],xs[e],ys[y+1]};compose_cell(hwnd,r,st);x=e;
        }
    }
    RECT oldLabel=labelRect;
    drawn=next;
    RECT bounds={0,0,vw,vh};
    if(valid_rect(next)){
        POINT pt={vx+next.left,vy+next.top};MONITORINFO mi={sizeof(mi),{0,0,0,0},{0,0,0,0},0};
        if(GetMonitorInfoW(MonitorFromPoint(pt,2),&mi))bounds=local_rect(mi.rcMonitor);
    }
    labelRect=showSize?place_label(next,bounds):(RECT){0,0,0,0};
    if(valid_rect(oldLabel))InvalidateRect(hwnd,&oldLabel,0);
    if(valid_rect(labelRect))InvalidateRect(hwnd,&labelRect,0);
    UpdateWindow(hwnd);
}
static void paint(HWND hwnd){
    PAINTSTRUCT ps; HDC dc=BeginPaint(hwnd,&ps);
    if(active && dc && frameDC){
        RECT r=ps.rcPaint;
        if(r.right>r.left && r.bottom>r.top)
            BitBlt(dc,r.left,r.top,r.right-r.left,r.bottom-r.top,frameDC,r.left,r.top,SRCCOPY);
        if(valid_rect(labelRect) && r.left<labelRect.right && r.right>labelRect.left && r.top<labelRect.bottom && r.bottom>labelRect.top){
            WCHAR text[100];int n=0;text[0]=0;
            append_num(text,&n,drawn.right-drawn.left);append_w(text,&n,L" x ");append_num(text,&n,drawn.bottom-drawn.top);append_w(text,&n,L" px");
            FillRect(dc,&labelRect,(HBRUSH)GetStockObject(4));
            HGDIOBJ old=SelectObject(dc,GetStockObject(17));SetBkMode(dc,1);SetTextColor(dc,theme?accent_color():0xe8a0f4);
            RECT tr=labelRect;DrawTextW(dc,text,-1,&tr,0x1|0x4|0x20|0x800);
            if(old && old!=(HGDIOBJ)-1)SelectObject(dc,old);
        }
        if(valid_rect(magRect) && r.left<magRect.right && r.right>magRect.left && r.top<magRect.bottom && r.bottom>magRect.top)paint_lens(dc);
    }
    EndPaint(hwnd,&ps);
}
static void accept_region(RECT r){
    if(!desktop_unchanged()){log_event("DISPLAY_CHANGED_BEFORE_CROP");finish();return;}
    long long t=perf_now();int ok=cache_region(r);perf_log("CROP_US",t);finish();
    if(ok>0)begin_copy();else if(ok<0)show_toast(3,L"New capture not saved | see log",2500);else show_toast(4,L"Empty selection | not copied",1000);
}
static LRESULT overlay_proc(HWND hwnd,UINT m,WPARAM wp,LPARAM lp){
    switch(m){
    case WM_PAINT:paint(hwnd);return 0;
    case WM_ERASEBKGND:return 1;
    case WM_LBUTTONDOWN:
        if(active && !dragging && !windowPressed){
            POINT p;if(!cursor(&p)){log_event("CURSOR_UNAVAILABLE");finish();return 0;}
            RECT r=windowMode?pick_window(p):(RECT){p.x,p.y,p.x,p.y};
            if(windowMode && !valid_rect(r))return 0;
            if(!acquire_mouse(hwnd)){log_event("MOUSE_CAPTURE_FAILED");if(active)finish();show_toast(3,L"Mouse capture failed | try again",1800);return 0;}
            if(!active){if(GetCapture()==hwnd)ReleaseCapture();return 0;}
            if(windowMode){windowPressed=1;update_selection(hwnd,r);}
            else{precision=0;if(magnifier){magnifier=0;refresh_lens(hwnd,p);}log_event("DRAG_START");a=b=p;dragging=1;update_selection(hwnd,region());}
        }return 0;
    case WM_MOUSEMOVE:
        if(active && (dragging || (windowMode && !windowPressed))){
            POINT p;if(!cursor(&p))return 0; /* keep the last valid position */
            if(dragging){b=p;update_selection(hwnd,region());}
            else update_selection(hwnd,pick_window(p));
        }return 0;
    case WM_LBUTTONUP:
        if(active && windowPressed){log_event("WINDOW_CAPTURE");accept_region(drawn);}
        else if(active && dragging){
            if(!cursor(&b)){log_event("CURSOR_UNAVAILABLE");finish();show_toast(3,L"Mouse position unavailable | try again",1800);return 0;}
            RECT r=region();
            if((wp&4) && valid_rect(r)){dragging=0;precision=1;if(!ReleaseCapture()){log_event("RELEASE_CAPTURE_FAILED");finish();return 0;}log_event("PRECISION_MODE");update_selection(hwnd,r);}
            else accept_region(r);
        }return 0;
    case WM_SYSKEYDOWN:
        if(wp==27 && active){finish();return 0;}
        if(wp==18 && active){if(!dragging && !precision && !windowPressed && !(lp&(1LL<<30))){POINT p;if(cursor(&p)){windowMode=1;update_selection(hwnd,pick_window(p));}}return 0;}break;
    case WM_SYSKEYUP:
        if(wp==18 && active){if(windowMode && !windowPressed){windowMode=0;update_selection(hwnd,(RECT){0,0,0,0});}return 0;}break;
    case WM_KEYDOWN:
        if(!active)break;
        if(wp==27){finish();return 0;}
        if(precision){
            if(wp=='M'){if(!(lp&(1LL<<30))){magnifier=!magnifier;refresh_lens(hwnd,b);}return 0;}
            if(wp==13){RECT r=region();if(valid_rect(r))accept_region(r);return 0;}
            if(wp>=37 && wp<=40){
                int step=GetKeyState(17)<0?10:1;
                POINT *p=GetKeyState(16)<0?&a:&b;
                adjust_point(p,wp==37?-step:wp==39?step:0,wp==38?-step:wp==40?step:0);
                update_selection(hwnd,region());if(magnifier)refresh_lens(hwnd,*p);return 0;
            }
        }break;
    case WM_RBUTTONUP:case WM_CLOSE:if(active)finish();return 0;
    case WM_CAPTURECHANGED:if(active && (dragging||windowPressed)){log_event("MOUSE_CAPTURE_LOST");finish();}return 0;
    case WM_CANCELMODE:if(active){log_event("CANCEL_MODE");finish();}return 0;
    case WM_ACTIVATE:if(active && (wp&0xffff)==0){log_event("OVERLAY_DEACTIVATED");finish();}break;
    case WM_DISPLAYCHANGE:if(active){log_event("DISPLAY_CHANGE_CANCEL");finish();}return 0;
    case WM_DPICHANGED:if(active && !placingOverlay){log_event("DPI_CHANGE_CANCEL");finish();}return 0;
    }
    return DefWindowProcW(hwnd,m,wp,lp);
}
static void cancel_capture_timer(void){captureQueued=0;KillTimer(host,TIMER_CAPTURE);}
static void queue_capture(void){
    cancel_capture_timer();captureQueued=1;captureDue=GetTickCount64()+180;
    if(!SetTimer(host,TIMER_CAPTURE,180,NULL)){captureQueued=0;log_event("CAPTURE_TIMER_FAILED");start();}
}
/* Personalization: no startup write occurs except via the visible tray menu. */
static const WCHAR runKey[]=L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static const WCHAR runName[]=L"EmoClip";
#define HKCU ((HANDLE)(LPARAM)(LONG)0x80000001UL)
/* 0 absent, 1 current path, 2 stale/unrecognized value, -1 unavailable. */
static int startup_command(WCHAR cmd[260]){
    DWORD n=GetModuleFileNameW(NULL,cmd+1,257);
    if(!n || n>=257)return 0;
    cmd[0]=L'"';cmd[n+1]=L'"';cmd[n+2]=0;
    return (int)n+3;
}
static int startup_state(void){
    HANDLE key=NULL;WCHAR cmd[260],value[260];DWORD bytes=sizeof(value),type=0;
    LONG rc=RegOpenKeyExW(HKCU,runKey,0,1,&key);
    if(rc==2)return 0;if(rc)return -1;
    rc=RegQueryValueExW(key,runName,NULL,&type,(BYTE*)value,&bytes);RegCloseKey(key);
    if(rc==2)return 0;if(rc==234)return 2;if(rc)return -1;
    if(type!=1 || bytes<2 || bytes>sizeof(value) || bytes%2 || value[bytes/2-1])return 2;
    int n=startup_command(cmd);
    return n && bytes==(DWORD)n*2 && equal_w(cmd,value)?1:2;
}
static int startup_change(int enable){
    HANDLE key=NULL;WCHAR cmd[260];int n=enable?startup_command(cmd):0;
    if(enable && !n){log_event("STARTUP_PATH_TOO_LONG");return 0;}
    LONG rc=RegOpenKeyExW(HKCU,runKey,0,2,&key);
    if(!enable && rc==2)return 1;
    if(rc){log_error("STARTUP_OPEN_FAILED",(DWORD)rc);return 0;}
    rc=enable?RegSetValueExW(key,runName,0,1,(const BYTE*)cmd,(DWORD)n*2):RegDeleteValueW(key,runName);
    RegCloseKey(key);
    if(rc && (enable || rc!=2)){log_error("STARTUP_WRITE_FAILED",(DWORD)rc);return 0;}
    if(startup_state()!=(enable?1:0)){log_event("STARTUP_VERIFY_FAILED");return 0;}
    log_event(enable?"STARTUP_ENABLED":"STARTUP_DISABLED");return 1;
}
static unsigned bounded_setting(unsigned value,unsigned max,unsigned fallback){return value<=max?value:fallback;}
static void load_preferences(void){
    DWORD n=GetModuleFileNameW(NULL,configPath,1024);
    if(!n || n>=1024){configPath[0]=0;return;}
    while(n && configPath[n-1]!=L'\\')n--;
    const WCHAR file[]=L"EmoClip.ini";
    if(!n || n+sizeof(file)/sizeof(WCHAR)>1024){configPath[0]=0;return;}
    for(unsigned i=0;i<sizeof(file)/sizeof(WCHAR);i++)configPath[n+i]=file[i];
    theme=bounded_setting(GetPrivateProfileIntW(L"Appearance",L"Theme",0,configPath),3,0);
    noticeMode=bounded_setting(GetPrivateProfileIntW(L"Appearance",L"CopyNotification",0,configPath),2,0);
    showSize=bounded_setting(GetPrivateProfileIntW(L"Appearance",L"ShowSize",1,configPath),1,1);
}
static int save_preference(const WCHAR *name,unsigned value){
    WCHAR v[2]={(WCHAR)(L'0'+value),0};
    if(configPath[0] && WritePrivateProfileStringW(L"Appearance",name,v,configPath))return 1;
    log_event("PREFERENCE_SAVE_FAILED");return 0;
}
static void tray_try(void){
    if(shuttingDown)return;
    if(Shell_NotifyIconW(0,&tray) || Shell_NotifyIconW(1,&tray)){
        KillTimer(host,TIMER_TRAY);trayRetries=0;log_event("TRAY_READY");return;
    }
    if(++trayRetries>=MAX_TRAY_RETRIES || !SetTimer(host,TIMER_TRAY,500,NULL)){
        KillTimer(host,TIMER_TRAY);trayRetries=0;log_event("TRAY_RECOVERY_FAILED");
    }else if(trayRetries==1)log_event("TRAY_RETRY");
}
static void tray_restore(void){KillTimer(host,TIMER_TRAY);trayRetries=0;tray_try();}
/* Register only missing hotkeys. A conflict never disables tray capture.
   Retry for a bounded interval, then wait for a new explicit recovery trigger. */
static void hotkey_stop(void){hotkeyDue=0;KillTimer(host,TIMER_HOTKEY);}
static void hotkey_try(void){
    if(shuttingDown || closeRequested){hotkey_stop();return;}
    if(!captureRegistered){captureRegistered=RegisterHotKey(host,1,MOD_CTRL_ALT_NOREPEAT,'S');if(captureRegistered)log_event("HOTKEY_REGISTERED");}
    if(!retryRegistered){retryRegistered=RegisterHotKey(host,2,MOD_CTRL_ALT_NOREPEAT,'V');if(retryRegistered)log_event("RETRY_HOTKEY_REGISTERED");}
    if(captureRegistered && retryRegistered){hotkey_stop();return;}
    if(++hotkeyAttempts>=MAX_HOTKEY_ATTEMPTS){hotkey_stop();log_event("HOTKEY_RECOVERY_EXHAUSTED");return;}
    hotkeyDue=GetTickCount64()+1000;
    if(!SetTimer(host,TIMER_HOTKEY,1000,NULL)){hotkey_stop();log_event("HOTKEY_TIMER_FAILED");}
}
static void hotkey_refresh(void){hotkey_stop();hotkeyAttempts=0;hotkey_try();}
static void hotkey_tick(void){if(hotkeyDue && GetTickCount64()>=hotkeyDue)hotkey_try();}
/* UI-only helpers: no new timers or background surfaces. */
static void fit_image(int w,int h,int availW,int availH,int *outW,int *outH){
    *outW=*outH=0;if(w<1 || h<1 || availW<1 || availH<1)return;
    if((SIZE_T)w*availH>(SIZE_T)h*availW){*outW=availW;*outH=(int)((SIZE_T)h*availW/w);}
    else{*outH=availH;*outW=(int)((SIZE_T)w*availH/h);}
    if(!*outW)*outW=1;if(!*outH)*outH=1;
}
static void free_pin(void){if(pinImage)GlobalFree(pinImage);pinImage=NULL;pinW=pinH=0;}
static LRESULT pin_proc(HWND hwnd,UINT m,WPARAM wp,LPARAM lp){
    if(m==WM_CLOSE){DestroyWindow(hwnd);return 0;}
    if(m==WM_DESTROY){pinWindow=NULL;free_pin();return 0;}
    if(m==WM_ERASEBKGND)return 1;
    if(m==5){InvalidateRect(hwnd,NULL,0);return 0;} /* WM_SIZE */
    if(m==WM_KEYDOWN && wp==27){DestroyWindow(hwnd);return 0;}
    if(m==WM_DPICHANGED){RECT *r=(RECT*)lp;SetWindowPos(hwnd,NULL,r->left,r->top,r->right-r->left,r->bottom-r->top,0x14);return 0;}
    if(m==WM_PAINT){PAINTSTRUCT ps;HDC dc=BeginPaint(hwnd,&ps);RECT r;
        if(dc && GetClientRect(hwnd,&r)){FillRect(dc,&r,(HBRUSH)GetStockObject(4));
            if(pinImage){BYTE *data=(BYTE*)GlobalLock(pinImage);int w,h;fit_image(pinW,pinH,r.right,r.bottom,&w,&h);
                if(data){if(w&&h){int old=SetStretchBltMode(dc,3);StretchDIBits(dc,(r.right-w)/2,(r.bottom-h)/2,w,h,0,0,pinW,pinH,data+40,(const BITMAPINFO*)data,0,SRCCOPY);if(old)SetStretchBltMode(dc,old);}GlobalUnlock(pinImage);}
            }
        }EndPaint(hwnd,&ps);return 0;
    }return DefWindowProcW(hwnd,m,wp,lp);
}
static void pin_last(void){
    if(!cached || cachedBytes>MAX_PIN_BYTES){show_toast(6,L"Pin requires a snapshot up to 32 MiB",2500);return;}
    HGLOBAL next=GlobalAlloc(GMEM_MOVEABLE,cachedBytes);if(!next){show_toast(6,L"Pin allocation failed",2500);return;}
    BYTE *src=(BYTE*)GlobalLock(cached),*dst=(BYTE*)GlobalLock(next);
    if(!src || !dst){if(src)GlobalUnlock(cached);if(dst)GlobalUnlock(next);GlobalFree(next);show_toast(6,L"Pin unavailable",2500);return;}
    bytes_copy(dst,src,cachedBytes);GlobalUnlock(next);GlobalUnlock(cached);
    if(!pinWindow){
        POINT p={0,0};GetCursorPos(&p);MONITORINFO mi={sizeof(mi),{0,0,0,0},{0,0,0,0},0};
        if(!GetMonitorInfoW(MonitorFromPoint(p,2),&mi))mi.rcWork=(RECT){0,0,GetSystemMetrics(0),GetSystemMetrics(1)};
        int w,h;int aw=mi.rcWork.right-mi.rcWork.left-40,ah=mi.rcWork.bottom-mi.rcWork.top-64;
        fit_image(cachedW,cachedH,aw<640?aw:640,ah<480?ah:480,&w,&h);
        if(w<160)w=160;if(h<100)h=100;
        pinWindow=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW,L"EmoClip.Pin",L"EmoPin",0x00cc0000,mi.rcWork.left+16,mi.rcWork.top+16,w+16,h+40,NULL,NULL,GetModuleHandleW(NULL),NULL);
        if(!pinWindow){GlobalFree(next);show_toast(6,L"Pin window failed",2500);return;}
    }
    free_pin();pinImage=next;pinW=cachedW;pinH=cachedH;
    ShowWindow(pinWindow,4);InvalidateRect(pinWindow,NULL,0);UpdateWindow(pinWindow);log_event("PIN_READY");
}
static void settings_refresh(void){
    if(!settingsWindow)return;
    int startup=startup_state();
    const WCHAR *labels[]={startup<0?L"Unavailable":startup==1?L"On":startup==2?L"Update path":L"Off",themeNames[theme],showSize?L"On":L"Off",noticeMode==0?L"Normal":noticeMode==1?L"Long":L"Off",L"Close"};
    for(int i=0;i<5;i++)if(settingsButtons[i])SetWindowTextW(settingsButtons[i],labels[i]);
    if(settingsButtons[0])EnableWindow(settingsButtons[0],startup>=0);
    InvalidateRect(settingsWindow,NULL,0);
}
static void apply_setting(UINT cmd){
    if(cmd==ID_STARTUP || cmd==ID_STARTUP_REMOVE){int state=startup_state();int enable=cmd==ID_STARTUP && state!=1;
        if(state>=0 && startup_change(enable))show_toast(5,enable?L"Startup entry added":L"Startup entry removed",1800);
        else show_toast(6,L"Startup change failed | see log",2500);
    }else{
        if(active)finish();hide_toast();
        unsigned *setting=cmd==ID_NOTICE?&noticeMode:cmd==ID_SIZE?&showSize:&theme;
        unsigned value=cmd==ID_NOTICE?(noticeMode+1)%3:cmd==ID_SIZE?!showSize:cmd-ID_THEME_FIRST;
        const WCHAR *name=cmd==ID_NOTICE?L"CopyNotification":cmd==ID_SIZE?L"ShowSize":L"Theme";
        if(save_preference(name,value))*setting=value;
        else show_toast(6,L"Cannot save EmoClip.ini | unchanged",2500);
    }
    settings_refresh();
}
static void settings_layout(HWND hwnd){
    RECT r;if(!GetClientRect(hwnd,&r) || r.right<1 || r.bottom<1)return;
    for(int i=0;i<5;i++)if(settingsButtons[i])SetWindowPos(settingsButtons[i],NULL,r.right*55/100,r.bottom*(i<4?18+i*13:86)/100,r.right*40/100,r.bottom*10/100,0x14);
}
static LRESULT settings_proc(HWND hwnd,UINT m,WPARAM wp,LPARAM lp){
    if(m==WM_CLOSE){DestroyWindow(hwnd);return 0;}
    if(m==WM_DESTROY){settingsWindow=NULL;for(int i=0;i<5;i++)settingsButtons[i]=NULL;return 0;}
    if(m==WM_ERASEBKGND)return 1;
    if(m==5){settings_layout(hwnd);InvalidateRect(hwnd,NULL,0);return 0;}
    if(m==WM_DPICHANGED){RECT *r=(RECT*)lp;SetWindowPos(hwnd,NULL,r->left,r->top,r->right-r->left,r->bottom-r->top,0x14);return 0;}
    if(m==0x111 && (wp>>16)==0 && !closeRequested && !shuttingDown && !copyInProgress && !starting && !finishing && !menuActive){
        UINT id=(UINT)(wp&0xffff);if(id<100 || id>104 || (HWND)lp!=settingsButtons[id-100])return 0;if(id==104){DestroyWindow(hwnd);return 0;}
        if(id>=100 && id<=103)apply_setting(id==100?ID_STARTUP:id==101?ID_THEME_FIRST+(theme+1)%4:id==102?ID_SIZE:ID_NOTICE);return 0;
    }
    if(m==WM_PAINT){PAINTSTRUCT ps;HDC dc=BeginPaint(hwnd,&ps);RECT r;
        if(dc&&GetClientRect(hwnd,&r)){HBRUSH bg=CreateSolidBrush(0x23151b),accent=CreateSolidBrush(accent_color());
            FillRect(dc,&r,bg?bg:(HBRUSH)GetStockObject(4));if(bg)DeleteObject(bg);
            RECT stripe={0,0,4,r.bottom};if(accent){FillRect(dc,&stripe,accent);DeleteObject(accent);}
            SetBkMode(dc,1);HGDIOBJ old=SelectObject(dc,GetStockObject(17));SetTextColor(dc,accent_color());
            RECT titleRect={18,r.bottom*4/100,r.right-12,r.bottom*15/100};DrawTextW(dc,L"EmoClip | Appearance & startup",-1,&titleRect,0x20|0x800);
            const WCHAR *labels[]={L"Start with Windows",L"Color theme",L"Selection size",L"Copy notification"};SetTextColor(dc,0xffffff);
            for(int i=0;i<4;i++){RECT row={18,r.bottom*(18+i*13)/100,r.right*54/100,r.bottom*(28+i*13)/100};DrawTextW(dc,labels[i],-1,&row,0x20|0x4|0x800);}
            RECT help={18,r.bottom*75/100,r.right-12,r.bottom*85/100};SetTextColor(dc,0xd5c3d9);DrawTextW(dc,L"Precision: Shift + release, M = lens",-1,&help,0x20|0x800);
            if(old && old!=(HGDIOBJ)-1)SelectObject(dc,old);
        }EndPaint(hwnd,&ps);return 0;
    }return DefWindowProcW(hwnd,m,wp,lp);
}
static void open_settings(void){
    if(settingsWindow){ShowWindow(settingsWindow,SW_SHOW);SetForegroundWindow(settingsWindow);settings_refresh();return;}
    POINT p={0,0};GetCursorPos(&p);MONITORINFO mi={sizeof(mi),{0,0,0,0},{0,0,0,0},0};
    if(!GetMonitorInfoW(MonitorFromPoint(p,2),&mi))mi.rcWork=(RECT){0,0,GetSystemMetrics(0),GetSystemMetrics(1)};
    HINSTANCE inst=GetModuleHandleW(NULL);
    settingsWindow=CreateWindowExW(WS_EX_TOOLWINDOW,L"EmoClip.Settings",L"EmoClip Settings",0x02c80000,mi.rcWork.left+16,mi.rcWork.top+16,340,315,NULL,NULL,inst,NULL);
    if(!settingsWindow){show_toast(6,L"Settings window failed",2500);return;}
    for(int i=0;i<5;i++){settingsButtons[i]=CreateWindowExW(0,L"BUTTON",L"",0x50010000,180,i<4?48+i*36:235,128,28,settingsWindow,(HMENU)(UPTR)(100+i),inst,NULL);
        if(!settingsButtons[i]){DestroyWindow(settingsWindow);show_toast(6,L"Settings control failed",2500);return;}
        SendMessageW(settingsButtons[i],0x30,(WPARAM)GetStockObject(17),1);
    }
    settings_layout(settingsWindow);settings_refresh();ShowWindow(settingsWindow,SW_SHOW);SetForegroundWindow(settingsWindow);
}
/* Destroy the host only from the outer message loop, never from a sent
   message received during clipboard ownership transfer or a modal menu. */
static void request_close(void){
    closeRequested=1;
    if(menuActive)EndMenu();
    PostMessageW(host,0,0,0); /* wake GetMessage after a nonqueued WM_CLOSE */
}
static int input_blocked(void){return closeRequested || shuttingDown || menuActive || copyInProgress || starting || finishing;}
static void menu(void){
    if(input_blocked())return;
    if(!captureRegistered || !retryRegistered)hotkey_refresh();
    POINT p;if(!GetCursorPos(&p)){log_event("TRAY_CURSOR_UNAVAILABLE");return;} HMENU h=CreatePopupMenu();if(!h)return;
    AppendMenuW(h,0,ID_CAPTURE,captureRegistered?L"Capture region (Ctrl+Alt+S)":L"Capture region (hotkey unavailable)");
    AppendMenuW(h,cached?0:3,ID_RETRY,retryRegistered?L"Copy last screenshot (Ctrl+Alt+V)":L"Copy last screenshot");
    AppendMenuW(h,cached?0:3,ID_PIN,L"Pin last screenshot (EmoPin)");
    if(pinWindow)AppendMenuW(h,0,ID_UNPIN,L"Close EmoPin");
    AppendMenuW(h,0,ID_SETTINGS,L"Settings...");
    AppendMenuW(h,0x800,0,NULL);
    int startup=startup_state();
    AppendMenuW(h,startup<0?3:startup==1?8:0,ID_STARTUP,startup==2?L"Update startup path":L"Start with Windows");
    if(startup==2)AppendMenuW(h,0,ID_STARTUP_REMOVE,L"Remove old startup entry");
    AppendMenuW(h,0x800,0,NULL);
    HMENU appearance=CreatePopupMenu();
    if(appearance){
        for(unsigned i=0;i<4;i++)AppendMenuW(appearance,i==theme?8:0,ID_THEME_FIRST+i,themeNames[i]);
        AppendMenuW(appearance,0x800,0,NULL);
        AppendMenuW(appearance,showSize?8:0,ID_SIZE,L"Show selection size");
        AppendMenuW(appearance,0,ID_NOTICE,noticeMode==0?L"Copy notification: normal":noticeMode==1?L"Copy notification: long":L"Copy notification: off");
        if(!AppendMenuW(h,0x10,(UPTR)appearance,L"Appearance"))DestroyMenu(appearance);
    }
    AppendMenuW(h,0x800,0,NULL); AppendMenuW(h,0,ID_EXIT,L"Exit");
    menuActive=1;SetForegroundWindow(host);
    UINT cmd=closeRequested?0:TrackPopupMenu(h,0x100|2|0x80,p.x,p.y,0,host,NULL);
    DestroyMenu(h);menuActive=0;PostMessageW(host,0,0,0);
    if(closeRequested)return;
    if(cmd==ID_CAPTURE)queue_capture(); else if(cmd==ID_RETRY){cancel_capture_timer();if(active)finish();begin_copy();}else if(cmd==ID_EXIT)request_close();
    else if(cmd==ID_PIN){if(active)finish();pin_last();}
    else if(cmd==ID_UNPIN){if(pinWindow)DestroyWindow(pinWindow);}
    else if(cmd==ID_SETTINGS){if(active)finish();open_settings();}
    else if(cmd==ID_STARTUP || cmd==ID_STARTUP_REMOVE || (cmd>=ID_THEME_FIRST && cmd<ID_THEME_FIRST+4) || cmd==ID_NOTICE || cmd==ID_SIZE)apply_setting(cmd);
}
static LRESULT host_proc(HWND hwnd,UINT m,WPARAM wp,LPARAM lp){
    if(m==WM_CLOSE){request_close();return 0;}
    if(closeRequested && m!=WM_DESTROY)return DefWindowProcW(hwnd,m,wp,lp);
    if(taskbarCreated && m==taskbarCreated){log_event("TASKBAR_CREATED");tray_restore();if(!captureRegistered || !retryRegistered)hotkey_refresh();return 0;}
    switch(m){
    case WM_HOTKEY:if(input_blocked())return 0;if(wp==1){
        log_event("HOTKEY");cancel_capture_timer();
        if(active){log_event("HOTKEY_RECOVER_ACTIVE");finish();queue_capture();}
        else start();
    }else if(wp==2){log_event("HOTKEY_RETRY");cancel_capture_timer();if(active)finish();begin_copy();}return 0;
    case WM_TRAY:if(input_blocked())return 0;if(lp==WM_RBUTTONUP || lp==WM_CONTEXTMENU)menu();else if(lp==WM_LBUTTONUP)queue_capture();return 0;
    case WM_POWERBROADCAST:
        if(wp==PBT_APMSUSPEND || wp==PBT_APMRESUMEAUTOMATIC){log_event(wp==PBT_APMSUSPEND?"POWER_SUSPEND":"POWER_RESUME");cancel_capture_timer();cancel_copy();if(active)finish();hide_toast();hotkey_stop();if(wp==PBT_APMRESUMEAUTOMATIC && (!captureRegistered || !retryRegistered))hotkey_refresh();}
        return 1;
    case WM_DISPLAYCHANGE:log_event("DISPLAY_CHANGE");cancel_capture_timer();if(active)finish();hide_toast();return 0;
    case WM_DPICHANGED:log_event("HOST_DPI_CHANGE");cancel_capture_timer();if(active && !placingOverlay)finish();hide_toast();return 0;
    case WM_TIMER:
        if(input_blocked())return 0;
        if(wp==TIMER_CAPTURE && captureQueued && GetTickCount64()>=captureDue){log_event("DELAYED_CAPTURE");cancel_capture_timer();start();}
        else if(wp==TIMER_COPY)copy_attempt();
        else if(wp==TIMER_TOAST && toastDue && GetTickCount64()>=toastDue)hide_toast();
        else if(wp==TIMER_TRAY && trayRetries)tray_try();
        else if(wp==TIMER_HOTKEY)hotkey_tick();
        return 0;
    case WM_DESTROY:shuttingDown=1;log_event("EXIT");cancel_capture_timer();KillTimer(hwnd,TIMER_TRAY);hotkey_stop();if(active)finish();else free_images();cancel_copy();hide_toast();if(pinWindow)DestroyWindow(pinWindow);if(settingsWindow)DestroyWindow(settingsWindow);free_cache();audit_resources(); if(captureRegistered)UnregisterHotKey(hwnd,1);if(retryRegistered)UnregisterHotKey(hwnd,2);if(toast)DestroyWindow(toast); Shell_NotifyIconW(2,&tray); if(overlay)DestroyWindow(overlay);PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(hwnd,m,wp,lp);
}
/* Explicit test mode overwrites the clipboard with synthetic pixels. */
static int arg_test_mode(void){
    const WCHAR *p=GetCommandLineW();int quoted=0;
    while(*p){if(*p==L'"')quoted=!quoted;else if(!quoted && (*p==L' '||*p==L'\t'))break;p++;}
    while(*p==L' '||*p==L'\t')p++;
    const WCHAR *args[]={L"--self-test",L"--startup-test",L"--soak-test"};
    for(int i=0;i<3;i++){
        const WCHAR *q=p,*arg=args[i];while(*arg && *q==*arg){q++;arg++;}
        if(!*arg && (!*q || *q==L' ' || *q==L'\t'))return i+1;
    }
    return 0;
}
static int synthetic_surface(void){
    BITMAPINFO bi={{40,4,-4,1,32,0,0,0,0,0,0},{0}};
    DWORD *pixels=NULL;HDC dc=CreateCompatibleDC(NULL);
    HBITMAP bmp=dc?CreateDIBSection(dc,&bi,0,(void**)&pixels,NULL,0):NULL;
    HGDIOBJ old=bmp?SelectObject(dc,bmp):NULL;
    int ok=dc && bmp && pixels && old && old!=(HGDIOBJ)-1;
    if(ok){ok=PatBlt(dc,0,0,4,4,0x00ff0062UL) && GdiFlush();
        if(ok)for(int i=0;i<16;i++)if((pixels[i]&0xffffffUL)!=0xffffffUL)ok=0;
    }
    release_surface(dc,bmp,old);return ok;
}
static int run_startup_test(void){
    log_event("STARTUP_TEST_BEGIN");
    DWORD before=GetGuiResources(GetCurrentProcess(),0);
    int ok=synthetic_surface();
    DWORD after=GetGuiResources(GetCurrentProcess(),0);
    log_error("STARTUP_GDI_BEFORE",before);log_error("STARTUP_GDI_AFTER",after);
    ok=ok && before==after;
    log_event(ok?"STARTUP_TEST_PASS":"STARTUP_TEST_FAIL");return ok?0:3;
}
static int soak_cycle(void){
    if(!synthetic_surface())return 0;
    HGLOBAL h=GlobalAlloc(GMEM_MOVEABLE,1024*1024);if(!h)return 0;
    volatile BYTE *p=(volatile BYTE*)GlobalLock(h);
    if(!p){GlobalFree(h);return 0;}
    for(SIZE_T i=0;i<1024*1024;i+=4096)p[i]=(BYTE)(i>>12);
    GlobalUnlock(h);return GlobalFree(h)==NULL;
}
static int memory_sample(PROCESS_MEMORY_COUNTERS_EX *p){
    p->cb=sizeof(*p);return K32GetProcessMemoryInfo(GetCurrentProcess(),p,sizeof(*p));
}
static int run_soak_test(void){
    log_event("SOAK_TEST_BEGIN");
    int ok=1,cycles=0;
    for(int i=0;i<64;i++)if(!soak_cycle()){ok=0;break;}
    DWORD g0=GetGuiResources(GetCurrentProcess(),0),u0=GetGuiResources(GetCurrentProcess(),1);
    PROCESS_MEMORY_COUNTERS_EX before,after;
    if(!memory_sample(&before))ok=0;
    UPTR deadline=GetTickCount64()+60000;
    for(;ok && cycles<2000 && GetTickCount64()<deadline;cycles++)if(!soak_cycle()){ok=0;break;}
    DWORD g1=GetGuiResources(GetCurrentProcess(),0),u1=GetGuiResources(GetCurrentProcess(),1);
    log_error("SOAK_CYCLES",cycles);log_error("SOAK_GDI_BEFORE",g0);log_error("SOAK_GDI_AFTER",g1);
    log_error("SOAK_USER_BEFORE",u0);log_error("SOAK_USER_AFTER",u1);
    if(ok && memory_sample(&after)){
        log_error("SOAK_PRIVATE_BEFORE_KIB",(DWORD)(before.PrivateUsage/1024));log_error("SOAK_PRIVATE_AFTER_KIB",(DWORD)(after.PrivateUsage/1024));
        log_error("SOAK_WORKING_SET_BEFORE_KIB",(DWORD)(before.WorkingSetSize/1024));log_error("SOAK_WORKING_SET_AFTER_KIB",(DWORD)(after.WorkingSetSize/1024));
        if(after.PrivateUsage>before.PrivateUsage && after.PrivateUsage-before.PrivateUsage>8ULL*1024*1024)ok=0;
    }else ok=0;
    /* A synchronous close while work is marked in flight must not destroy
       the host. This exercises the real Win32 window procedure. */
    copyInProgress=1;SendMessageW(host,WM_CLOSE,0,0);
    int deferred=closeRequested && IsWindow(host);copyInProgress=0;
    log_event(deferred?"SOAK_CLOSE_DEFERRED":"SOAK_CLOSE_FAILED");
    ok=ok && cycles==2000 && g0==g1 && u0==u1 && deferred;
    log_event(ok?"SOAK_TEST_PASS":"SOAK_TEST_FAIL");return ok?0:3;
}
static int run_selftest(void){
    selftest=1;log_event("SELFTEST_START");
    DWORD gdi0=GetGuiResources(GetCurrentProcess(),0),user0=GetGuiResources(GetCurrentProcess(),1);
    int passed=0,both=0;UPTR testDeadline=GetTickCount64()+120000;
    for(int i=0;i<1000 && GetTickCount64()<testDeadline;i++){
        int w=1+i%64,h=1+(i/64)%64;SIZE_T bytes=40+(SIZE_T)w*h*4;
        HGLOBAL mem=GlobalAlloc(GMEM_MOVEABLE,bytes);if(!mem)break;
        BITMAPINFOHEADER *hdr=(BITMAPINFOHEADER*)GlobalLock(mem);if(!hdr){GlobalFree(mem);break;}
        *hdr=(BITMAPINFOHEADER){40,w,h,1,32,0,(DWORD)(bytes-40),0,0,0,0};
        DWORD *data=(DWORD*)(hdr+1);for(int j=0;j<w*h;j++)data[j]=0xff000000|((i*7919+j*257)&0xffffff);
        GlobalUnlock(mem);free_cache();cached=mem;cachedBytes=bytes;cachedW=w;cachedH=h;
        int result=0;for(int tries=0;tries<40;tries++){attempts=tries+1;result=write_clipboard(0);if(result!=0)break;Sleep(50);}
        if(result<1){log_event("SELFTEST_COPY_FAILED");break;}passed++;if(result==1)both++;
    }
    free_cache();log_error("SELFTEST_VERIFIED_DIB",passed);log_error("SELFTEST_VERIFIED_BOTH",both);
    DWORD gdi1=GetGuiResources(GetCurrentProcess(),0),user1=GetGuiResources(GetCurrentProcess(),1);
    log_error("SELFTEST_GDI_BEFORE",gdi0);log_error("SELFTEST_GDI_AFTER",gdi1);
    log_error("SELFTEST_USER_BEFORE",user0);log_error("SELFTEST_USER_AFTER",user1);
    int captures=0;DWORD before=GetGuiResources(GetCurrentProcess(),0);
    for(int i=0;i<32;i++){if(!snapshot())break;free_images();captures++;}
    DWORD after=GetGuiResources(GetCurrentProcess(),0);
    log_error("SELFTEST_SNAPSHOTS",captures);log_error("SELFTEST_CAPTURE_GDI_BEFORE",before);log_error("SELFTEST_CAPTURE_GDI_AFTER",after);
    int ok=passed==1000 && both==1000 && captures==32 && before==after && gdi0==gdi1 && user0==user1;
    log_event(ok?"SELFTEST_PASS":"SELFTEST_FAIL");return ok?0:3;
}
void entry(void){
    init_dpi();
    HINSTANCE dwm=LoadLibraryExW(L"dwmapi.dll",NULL,0x800); /* system32 only */
    if(dwm)dwmAttribute=(DwmAttributeFn)GetProcAddress(dwm,"DwmGetWindowAttribute");
    int wantTest=arg_test_mode();
    HANDLE mutex=CreateMutexW(NULL,0,L"Local\\EmoClip.Singleton.1");
    if(!mutex || GetLastError()==183){if(mutex)CloseHandle(mutex);ExitProcess(wantTest?4:0);}
    init_log();
    if(!QueryPerformanceFrequency(&qpcFrequency))qpcFrequency=0;
    HINSTANCE inst=GetModuleHandleW(NULL);
    HICON icon=LoadIconW(inst,RES(101));
    if(!icon)icon=LoadIconW(NULL,RES(32512));
    HICON small=(HICON)LoadImageW(inst,RES(101),1,GetSystemMetrics(49),GetSystemMetrics(50),0x8000);
    if(!small)small=icon;
    WNDCLASSEXW wc={sizeof(WNDCLASSEXW),0,host_proc,0,0,inst,icon,LoadCursorW(NULL,RES(32512)),NULL,NULL,L"EmoClip.Host",small};
    if(!RegisterClassExW(&wc))ExitProcess(1);
    wc.lpfnWndProc=overlay_proc;wc.lpszClassName=L"EmoClip.Overlay";wc.hCursor=LoadCursorW(NULL,RES(32515));
    if(!RegisterClassExW(&wc))ExitProcess(1);
    wc.lpfnWndProc=toast_proc;wc.lpszClassName=L"EmoClip.Toast";wc.hCursor=LoadCursorW(NULL,RES(32512));
    if(!RegisterClassExW(&wc))ExitProcess(1);
    wc.lpfnWndProc=pin_proc;wc.lpszClassName=L"EmoClip.Pin";
    if(!RegisterClassExW(&wc))ExitProcess(1);
    wc.lpfnWndProc=settings_proc;wc.lpszClassName=L"EmoClip.Settings";
    if(!RegisterClassExW(&wc))ExitProcess(1);
    host=CreateWindowExW(WS_EX_TOOLWINDOW,L"EmoClip.Host",title,WS_POPUP,0,0,0,0,NULL,NULL,inst,NULL);
    overlay=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW,L"EmoClip.Overlay",title,WS_POPUP,0,0,0,0,NULL,NULL,inst,NULL);
    toast=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW|0x08000000|0x20,L"EmoClip.Toast",title,WS_POPUP,0,0,0,0,NULL,NULL,inst,NULL);
    if(!host || !overlay || !toast){MessageBoxW(NULL,L"Unable to initialize the capture windows.",title,MB_ICONERROR);ExitProcess(1);}
    gdiBaseline=GetGuiResources(GetCurrentProcess(),0);userBaseline=GetGuiResources(GetCurrentProcess(),1);
    if(wantTest){int code=wantTest==3?run_soak_test():wantTest==2?run_startup_test():run_selftest();CloseHandle(mutex);ExitProcess(code);}
    load_preferences();
    tray.cbSize=sizeof(tray);tray.hWnd=host;tray.uID=1;tray.uFlags=1|2|4;tray.uCallbackMessage=WM_TRAY;tray.hIcon=small;
    const WCHAR *tip=L"EmoClip | Ctrl+Alt+S / retry from tray";for(int i=0;tip[i];i++)tray.szTip[i]=tip[i];
    taskbarCreated=RegisterWindowMessageW(L"TaskbarCreated");
    tray_restore();hotkey_refresh();
    if(!captureRegistered){log_event("HOTKEY_UNAVAILABLE_TRAY_MODE");show_toast(3,L"Capture hotkey unavailable | use tray",3000);}
    MSG msg;BOOL status=0;
    while(!closeRequested && (status=GetMessageW(&msg,NULL,0,0))>0){
        if(closeRequested)break;
        TranslateMessage(&msg);DispatchMessageW(&msg);
    }
    if(status<0)log_error("MESSAGE_LOOP_FAILED",GetLastError());
    if(IsWindow(host))DestroyWindow(host); /* outermost dispatch has returned */
    CloseHandle(mutex);ExitProcess(status<0?5:0);
}
