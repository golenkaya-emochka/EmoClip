#!/usr/bin/env python3
"""Exercise the real snapshot and hotkey recovery code against injected Win32 faults."""
from pathlib import Path
import subprocess, tempfile, os
s=Path(__file__).with_name('EmoClip.c').read_text()
cleanup=s[s.index('static int release_surface('):s.index('static void finish(')]
snapshot=s[s.index('static int desktop_size_ok('):s.index('static void start_impl(')]
hotkeys=s[s.index('static void hotkey_stop('):s.index('/* Destroy the host only')]
prefix=r'''
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint32_t DWORD,UINT;typedef int BOOL;typedef uint64_t UPTR,SIZE_T;
typedef void *HWND;typedef struct {int left,top,right,bottom;} RECT;
typedef struct {DWORD size;int w,h;unsigned short planes,bpp;DWORD compression,image,x,y,used,important;} BITMAPINFOHEADER;
typedef struct {BITMAPINFOHEADER bmiHeader;DWORD colors[1];} BITMAPINFO;
typedef struct object{int kind;struct object *selected;DWORD pixels[16];} *HDC,*HBITMAP,*HGDIOBJ;
#define MAX_DESKTOP_BYTES (384ULL*1024*1024)
#define SRCCOPY 0x00cc0020UL
#define CAPTUREBLT 0x40000000UL
#define TIMER_HOTKEY 5
#define MOD_CTRL_ALT_NOREPEAT 0x4003
#define MAX_HOTKEY_ATTEMPTS 10
static HDC origDC,dimDC,frameDC;
static HBITMAP origBmp,dimBmp,frameBmp;
static HGDIOBJ origOld,dimOld,frameOld;
static DWORD *origPixels,*dimPixels,*framePixels;
static RECT drawn,labelRect;
static int vx,vy,vw,vh,snapshotRetryable,closeRequested,shuttingDown;
static int width=4,height=4,mode,fail_stage,fail_count,persistent,screen_calls,live,screen_live,topology,close_during,release_fail,cleanup_fail;
static struct object screen_obj,stock;
static void log_event(const char *s){(void)s;}static void log_error(const char *s,DWORD e){(void)s;(void)e;}
static int GetSystemMetrics(int n){return n==78?width:n==79?height:0;}
static int fails(int stage){if(fail_stage!=stage)return 0;if(persistent)return 1;if(fail_count>0){fail_count--;return 1;}return 0;}
static HDC GetDC(HWND h){(void)h;screen_calls++;if(fails(1))return NULL;assert(!screen_live);screen_live=1;return &screen_obj;}
static HDC CreateCompatibleDC(HDC h){assert(h==&screen_obj);if(fails(2))return NULL;HDC o=calloc(1,sizeof(*o));assert(o);o->kind=1;o->selected=&stock;live++;return o;}
static HBITMAP CreateDIBSection(HDC h,const BITMAPINFO *bi,UINT u,void **p,void *section,DWORD off){(void)u;(void)section;(void)off;assert(h==&screen_obj&&bi->bmiHeader.w==4&&bi->bmiHeader.h==-4);if(fails(3))return NULL;HBITMAP o=calloc(1,sizeof(*o));assert(o);o->kind=2;*p=o->pixels;live++;return o;}
static HGDIOBJ SelectObject(HDC h,HGDIOBJ o){assert(h&&h->kind==1&&o);if(o!=&stock&&fails(4))return NULL;HGDIOBJ old=h->selected;h->selected=o;return old;}
static BOOL DeleteDC(HDC h){assert(h&&h->kind==1);free(h);live--;return !cleanup_fail;}
static BOOL DeleteObject(HGDIOBJ h){assert(h&&h->kind==2);free(h);live--;return 1;}
static BOOL BitBlt(HDC h,int x,int y,int w,int he,HDC screen,int sx,int sy,DWORD op){(void)x;(void)y;(void)sx;(void)sy;(void)op;assert(h&&h->selected!=&stock&&screen==&screen_obj&&w==4&&he==4);if(topology)width=5;if(close_during)closeRequested=1;if(fails(5))return 0;for(int i=0;i<16;i++)h->selected->pixels[i]=0x123456;return 1;}
static BOOL GdiFlush(void){return !fails(6);}
static int ReleaseDC(HWND h,HDC dc){(void)h;assert(dc==&screen_obj&&screen_live);screen_live=0;return !release_fail;}
static HWND host;static int captureRegistered,retryRegistered,hotkeyAttempts,hotkeyS,hotkeyV,timer_live,timer_fail,callsS,callsV;static UPTR hotkeyDue,now;
static UPTR GetTickCount64(void){return now;}
static BOOL RegisterHotKey(HWND h,int id,UINT mod,UINT key){(void)h;assert(mod==MOD_CTRL_ALT_NOREPEAT);if(id==1){assert(key=='S'&&!captureRegistered);callsS++;return hotkeyS;}assert(id==2&&key=='V'&&!retryRegistered);callsV++;return hotkeyV;}
static BOOL KillTimer(HWND h,int id){(void)h;assert(id==TIMER_HOTKEY);timer_live=0;return 1;}
static UPTR SetTimer(HWND h,int id,UINT ms,void *cb){(void)h;assert(id==TIMER_HOTKEY&&ms==1000&&!cb);return timer_live=!timer_fail;}
'''
main=r'''
static void reset(void){assert(!live&&!screen_live);width=height=4;mode=fail_stage=fail_count=persistent=screen_calls=topology=close_during=release_fail=cleanup_fail=closeRequested=shuttingDown=0;}
int main(void){
 for(int cycle=0;cycle<100;cycle++)for(int stage=1;stage<=6;stage++){
   reset();fail_stage=stage;fail_count=stage==5?2:1;
   assert(snapshot_recover()&&screen_calls==2&&live==6&&!screen_live);
   assert(origPixels[0]==0x123456&&framePixels[0]==((0x123456&0xfefefe)>>1));free_images();assert(!live);
   reset();fail_stage=stage;persistent=1;assert(!snapshot_recover()&&screen_calls==2&&!live&&!screen_live);
 }
 reset();width=0;assert(!snapshot_recover()&&screen_calls==0);
 reset();topology=1;assert(!snapshot_recover()&&screen_calls==1&&!live);
 reset();fail_stage=5;fail_count=2;close_during=1;assert(!snapshot_recover()&&screen_calls==1&&!live);
 reset();release_fail=1;assert(!snapshot_recover()&&screen_calls==1&&!live);
 reset();fail_stage=3;fail_count=1;cleanup_fail=1;assert(!snapshot_recover()&&screen_calls==1&&!live);
 reset();assert(snapshot_recover()&&screen_calls==1);free_images();
 hotkey_refresh();assert(hotkeyAttempts==1&&timer_live&&callsS==1&&callsV==1);
 for(int i=0;i<1000;i++)hotkey_tick();assert(callsS==1&&callsV==1);
 now=1000;hotkeyS=1;hotkey_tick();assert(captureRegistered&&!retryRegistered&&timer_live&&callsS==2&&callsV==2);
 now=2000;hotkeyV=1;hotkey_tick();assert(captureRegistered&&retryRegistered&&!timer_live&&!hotkeyDue&&callsS==2&&callsV==3);
 captureRegistered=retryRegistered=hotkeyS=hotkeyV=callsS=callsV=0;hotkey_refresh();
 for(int i=1;i<10;i++){now+=1000;hotkey_tick();}
 assert(!timer_live&&!hotkeyDue&&callsS==10&&callsV==10);
 for(int i=0;i<1000;i++){now+=1000;hotkey_tick();}assert(callsS==10&&callsV==10);
 hotkeyS=1;hotkey_refresh();assert(captureRegistered&&timer_live);hotkey_stop();assert(!timer_live&&!hotkeyDue);
 timer_fail=1;hotkey_refresh();assert(!hotkeyDue&&!timer_live);timer_fail=0;
 closeRequested=1;int old=callsV;hotkey_refresh();assert(callsV==old&&!timer_live);
 puts("PASS: 600 transient + 600 persistent snapshot faults across six API stages; topology/budget/close/release failure; hotkey conflicts/recovery/bounds/stale events (mock)");
}
'''
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'test.c';p.write_text(prefix+cleanup+snapshot+hotkeys+main)
 exe=Path(td)/'test';subprocess.run([os.environ.get('CC','clang'),'-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
