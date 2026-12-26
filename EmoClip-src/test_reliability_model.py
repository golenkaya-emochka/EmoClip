#!/usr/bin/env python3
"""Production cursor/mouse helpers and retry scheduling, with Win32 mocks."""
from pathlib import Path
import subprocess, tempfile, os
s=Path(__file__).with_name('EmoClip.c').read_text()
input_code=s[s.index('static int clamp('):s.index('static RECT region(')]
retry_code=s[s.index('static void stop_copy('):s.index('static LRESULT toast_proc(')]
prefix=r"""
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <wchar.h>
#include <stddef.h>
typedef struct {int x,y;} POINT;
typedef void *HWND;typedef uint32_t DWORD,UINT;typedef uint64_t UPTR;
#define TIMER_COPY 2
static int vx=-1920,vy=-100,vw=3840,vh=1080;
static int pos_ok,capture_ok;static POINT pos;static HWND mouse;
static int GetCursorPos(POINT *p){if(!pos_ok)return 0;*p=pos;return 1;}
static HWND SetCapture(HWND h){HWND old=mouse;if(capture_ok)mouse=h;return old;}
static HWND GetCapture(void){return mouse;}
static HWND host,initialOwner,owner;
static void *cached=(void*)1;
static int pending,attempts,copyInProgress,timer_live,timer_fail,toast,write_result,write_calls,guard_used,cancel_inside;
static DWORD initialSequence,seq=5;
static UPTR now,copyDue,deadline;
static UPTR GetTickCount64(void){return now;}
static DWORD GetClipboardSequenceNumber(void){return seq;}
static HWND GetClipboardOwner(void){return owner;}
static int KillTimer(HWND h,int id){(void)h;assert(id==TIMER_COPY);timer_live=0;return 1;}
static int SetTimer(HWND h,int id,int ms,void *cb){(void)h;assert(id==TIMER_COPY && ms==50 && !cb);return timer_live=!timer_fail;}
static void log_event(const char *s){(void)s;}
static long long perf_now(void){return 1;}
static void perf_log(const char *s,long long t){(void)s;(void)t;}
static void show_toast(int kind,const wchar_t *s,UINT ms){(void)s;(void)ms;toast=kind;}
static int write_clipboard(int guard){assert(copyInProgress);write_calls++;guard_used=guard;if(cancel_inside)pending=0;return write_result;}
"""
main=r"""
int main(void){
 POINT p={42,42};assert(!cursor(&p)&&p.x==42&&p.y==42);
 pos_ok=1;pos=(POINT){-1000,0};assert(cursor(&p)&&p.x==920&&p.y==100);
 pos=(POINT){9999,-9999};assert(cursor(&p)&&p.x==3840&&p.y==0);
 assert(!acquire_mouse((void*)1));capture_ok=1;assert(acquire_mouse((void*)1));
 now=100;write_result=0;begin_copy();assert(pending&&timer_live&&attempts==1&&copyDue==150&&toast==2&&!guard_used);
 for(int i=0;i<1000;i++)copy_attempt();assert(write_calls==1); /* stale timer messages */
 now=149;copy_attempt();assert(write_calls==1);
 now=150;copy_attempt();assert(write_calls==2&&guard_used&&copyDue==200);
 now=200;write_result=1;copy_attempt();assert(!pending&&!timer_live&&toast==1&&write_calls==3);
 copy_attempt();assert(write_calls==3);
 now=300;write_result=0;begin_copy();assert(pending&&timer_live);
 now=2300;copy_attempt();assert(!pending&&!timer_live&&toast==3);
 now=2400;timer_fail=1;begin_copy();assert(!pending&&!timer_live&&toast==3);timer_fail=0;
 now=2500;begin_copy();assert(pending);cancel_copy();assert(!pending&&!timer_live);copy_attempt();
 now=2600;cancel_inside=1;write_result=1;toast=0;begin_copy();assert(!pending&&!copyInProgress&&toast==0);cancel_inside=0;
 copyInProgress=1;int old=write_calls;begin_copy();copy_attempt();assert(old==write_calls);copyInProgress=0;
 now=2700;write_result=-2;begin_copy();assert(pending&&timer_live&&attempts==1&&toast==2);
 now=2750;copy_attempt();assert(pending&&attempts==2);
 now=2800;copy_attempt();assert(!pending&&!timer_live&&attempts==3&&toast==3);
 now=2900;begin_copy();assert(pending);now=2950;write_result=1;copy_attempt();assert(!pending&&toast==1);
 now=3000;write_result=-1;begin_copy();assert(!pending&&!timer_live&&toast==3);
 cached=NULL;begin_copy();assert(toast==4&&!pending);
 puts("PASS: cursor failure/clamp, mouse ownership, 1000 stale timer events, retry success/timeout/cancel/timer failure/reentry (mock)");
}
"""
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'test.c';p.write_text(prefix+input_code+retry_code+main)
 exe=Path(td)/'test';subprocess.run([os.environ.get('CC','clang'),'-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
