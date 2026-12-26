#!/usr/bin/env python3
"""Exercise production resource release, bounded tray recovery and desktop guard."""
from pathlib import Path
import subprocess, tempfile, os
s=Path(__file__).with_name('EmoClip.c').read_text()
cleanup=s[s.index('static int release_surface('):s.index('static int free_images(')]
geometry=s[s.index('static int desktop_size_ok('):s.index('static int snapshot(')]
tray_code=s[s.index('static void tray_try('):s.index('/* Register only missing hotkeys')]
prefix=r'''
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
typedef void *HDC,*HBITMAP,*HGDIOBJ,*HWND;
typedef unsigned long long SIZE_T;
#define MAX_DESKTOP_BYTES (384ULL*1024*1024)
#define MAX_TRAY_RETRIES 20
#define TIMER_TRAY 4
static int vx=-1920,vy=0,vw=3840,vh=1080;
static int metrics[]={-1920,0,3840,1080};
static int GetSystemMetrics(int n){return metrics[n-76];}
static int stage,restore_fail,dc_fail,bmp_fail,errors;
static void log_event(const char *event){if(event[0]=='G')errors++;}
static void *SelectObject(HDC dc,HGDIOBJ old){assert(dc && old && stage==0);stage=1;return restore_fail?NULL:old;}
static int DeleteDC(HDC dc){assert(dc && stage<=1);stage=2;return !dc_fail;}
static int DeleteObject(HGDIOBJ bmp){assert(bmp && stage==2);stage=3;return !bmp_fail;}
static HWND host;static int tray,trayRetries,shuttingDown;
static int calls,add_ok,modify_ok,timer_live,timer_fail;
static int Shell_NotifyIconW(int mode,int *data){assert(data==&tray);calls++;return mode?modify_ok:add_ok;}
static int KillTimer(HWND h,int id){(void)h;assert(id==TIMER_TRAY);timer_live=0;return 1;}
static int SetTimer(HWND h,int id,int ms,void *cb){(void)h;assert(id==TIMER_TRAY && ms==500 && !cb);return timer_live=!timer_fail;}
'''
main=r'''
int main(void){
 assert(desktop_size_ok(1920,1080));assert(desktop_size_ok(7680,4320));
 assert(desktop_size_ok(33554432,1));assert(!desktop_size_ok(33554433,1));
 assert(!desktop_size_ok(100000,100000));assert(!desktop_size_ok(0,10));assert(!desktop_size_ok(-1,1));
 assert(desktop_unchanged());metrics[0]=0;assert(!desktop_unchanged());
 for(int i=0;i<1000;i++){stage=0;release_surface((void*)1,(void*)2,(void*)3);assert(stage==3);}
 assert(!errors);stage=0;restore_fail=1;release_surface((void*)1,(void*)2,(void*)3);assert(stage==3 && errors==1);
 stage=0;restore_fail=0;dc_fail=bmp_fail=1;release_surface((void*)1,(void*)2,(void*)3);assert(errors==3);
 stage=0;dc_fail=bmp_fail=0;release_surface((void*)1,(void*)2,(void*)-1);assert(stage==3);
 tray_restore();assert(trayRetries==1 && timer_live);
 for(int i=1;i<20;i++)tray_try();assert(!timer_live && !trayRetries && calls==40);
 tray_restore();assert(timer_live);add_ok=1;tray_try();assert(!timer_live && !trayRetries);
 add_ok=0;modify_ok=1;tray_restore();assert(!timer_live && !trayRetries);
 modify_ok=0;timer_fail=1;tray_restore();assert(!timer_live && !trayRetries);
 shuttingDown=1;int old=calls;tray_try();assert(calls==old);
 puts("PASS: desktop budget/topology, 1000 GDI cleanup cycles and failure paths, bounded tray recovery and shutdown (mock)");
}
'''
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'test.c';p.write_text(prefix+cleanup+geometry+tray_code+main)
 exe=Path(td)/'test';subprocess.run([os.environ.get('CC','clang'),'-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
