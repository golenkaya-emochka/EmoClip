#!/usr/bin/env python3
"""Exercise production close/input guards and bounded logger with mocked Win32."""
from pathlib import Path
import subprocess, tempfile, os
s=Path(__file__).with_name('EmoClip.c').read_text()
logger=s[s.index('static void log_event('):s.index('static void init_log(')]
close=s[s.index('static void request_close('):s.index('static void menu(')]
prefix=r'''
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
typedef void *HANDLE,*HWND;typedef uint32_t DWORD;typedef uint64_t UPTR;
#define MAX_LOG_BYTES (1024LL*1024)
static wchar_t logpath[1024]=L"mock";
static long long size;static int resets,opens,closes,fail_open,fail_size,marker;
static HANDLE CreateFileW(const wchar_t *path,DWORD access,DWORD share,void *sa,DWORD disposition,DWORD flags,HANDLE template){
 (void)path;(void)share;(void)sa;(void)flags;(void)template;
 if(fail_open)return (HANDLE)-1;
 opens++;if(disposition==2){assert(access==0x40000000UL);size=0;resets++;}else assert(access==0x84&&disposition==4);return (HANDLE)1;
}
static int GetFileSizeEx(HANDLE h,long long *n){assert(h==(HANDLE)1);if(fail_size)return 0;*n=size;return 1;}
static int CloseHandle(HANDLE h){assert(h==(HANDLE)1);closes++;return 1;}
static int WriteFile(HANDLE h,const void *p,DWORD n,DWORD *written,void *o){(void)o;assert(h==(HANDLE)1);if(n==24&&memcmp(p,"0 LOG_RESET_SIZE_LIMIT",22)==0)marker++;size+=n;*written=n;assert(size<=MAX_LOG_BYTES);return 1;}
static UPTR GetTickCount64(void){return 123;}
static int closeRequested,shuttingDown,menuActive,copyInProgress,starting,finishing,posted,ended;
static HWND host=(HWND)1;
static int EndMenu(void){ended++;return 1;}
static int PostMessageW(HWND h,unsigned m,UPTR w,UPTR l){assert(h==host&&!m&&!w&&!l);posted++;return 1;}
'''
main=r'''
int main(void){
 assert(!input_blocked());
 int *flags[]={&shuttingDown,&menuActive,&copyInProgress,&starting,&finishing};
 for(int i=0;i<5;i++){*flags[i]=1;assert(input_blocked());*flags[i]=0;assert(!input_blocked());}
 copyInProgress=1;request_close();assert(closeRequested&&posted==1&&!ended&&input_blocked());
 closeRequested=0;copyInProgress=0;menuActive=1;request_close();assert(closeRequested&&posted==2&&ended==1);
 char msg[512];memset(msg,'X',sizeof(msg)-1);msg[sizeof(msg)-1]=0;
 for(int i=0;i<20000;i++)log_event(msg);
 assert(resets>=2&&opens==closes&&size<=MAX_LOG_BYTES&&marker==resets);
 int old=opens;fail_open=1;log_event("ignored");assert(opens==old);fail_open=0;
 long long prev=size;fail_size=1;log_event("ignored");assert(size==prev&&opens==closes);
 puts("PASS: deferred close, input reentry guards, 20000 bounded log writes, file open/size failures (mock)");
}
'''
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'test.c';p.write_text(prefix+logger+close+main)
 exe=Path(td)/'test';subprocess.run([os.environ.get('CC','clang'),'-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
