#!/usr/bin/env python3
"""Production startup command, opt-in registry mutation and portable settings, mocked."""
from pathlib import Path
import subprocess, tempfile, os
s=Path(__file__).with_name('EmoClip.c').read_text()
core=s[s.index('static const WCHAR runKey[]'):s.index('static void tray_try(')]
prefix=r'''
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
typedef uint16_t WCHAR;typedef uint32_t DWORD,UINT;typedef int32_t LONG;typedef int64_t LPARAM;typedef unsigned char BYTE;typedef void *HANDLE;
static const WCHAR *module=L"C:\\My Programs\\EmoClip.exe";
static WCHAR configPath[1024],stored[260];static unsigned theme,noticeMode,showSize;
static DWORD stored_bytes,stored_type=1;static int exists,deny,missing_key,writes,reads,open_handles,profile_fail;
static int equal_w(const WCHAR *x,const WCHAR *y){while(*x && *x==*y){x++;y++;}return *x==*y;}
static DWORD GetModuleFileNameW(HANDLE h,WCHAR *out,DWORD cap){assert(!h);DWORD n=0;while(module[n])n++;if(n>=cap){memcpy(out,module,cap*2);return cap;}memcpy(out,module,(n+1)*2);return n;}
static LONG RegOpenKeyExW(HANDLE root,const WCHAR *key,DWORD options,DWORD access,HANDLE *out){assert(root==(HANDLE)(intptr_t)(int32_t)0x80000001u && equal_w(key,L"Software\\Microsoft\\Windows\\CurrentVersion\\Run") && !options && (access==1||access==2));if(deny)return 5;if(missing_key)return 2;*out=(HANDLE)1;open_handles++;return 0;}
static LONG RegQueryValueExW(HANDLE h,const WCHAR *name,DWORD *reserved,DWORD *type,BYTE *out,DWORD *bytes){assert(h==(HANDLE)1&&equal_w(name,L"EmoClip")&&!reserved);reads++;if(!exists)return 2;if(stored_bytes>*bytes){*bytes=stored_bytes;return 234;}*type=stored_type;*bytes=stored_bytes;memcpy(out,stored,stored_bytes);return 0;}
static LONG RegSetValueExW(HANDLE h,const WCHAR *name,DWORD r,DWORD type,const BYTE *data,DWORD bytes){assert(h==(HANDLE)1&&equal_w(name,L"EmoClip")&&!r&&type==1&&bytes<=sizeof(stored));memcpy(stored,data,bytes);stored_bytes=bytes;stored_type=type;exists=1;writes++;return 0;}
static LONG RegDeleteValueW(HANDLE h,const WCHAR *name){assert(h==(HANDLE)1&&equal_w(name,L"EmoClip"));if(!exists)return 2;exists=0;writes++;return 0;}
static LONG RegCloseKey(HANDLE h){assert(h==(HANDLE)1&&open_handles>0);open_handles--;return 0;}
static void log_event(const char *s){(void)s;}static void log_error(const char *s,DWORD e){(void)s;(void)e;}
static unsigned GetPrivateProfileIntW(const WCHAR *section,const WCHAR *key,int fallback,const WCHAR *file){assert(equal_w(section,L"Appearance")&&equal_w(file,L"C:\\My Programs\\EmoClip.ini"));if(equal_w(key,L"Theme"))return 99;if(equal_w(key,L"CopyNotification"))return 2;return fallback;}
static int WritePrivateProfileStringW(const WCHAR *section,const WCHAR *key,const WCHAR *value,const WCHAR *file){assert(equal_w(section,L"Appearance")&&equal_w(key,L"Theme")&&equal_w(value,L"3")&&equal_w(file,L"C:\\My Programs\\EmoClip.ini"));return !profile_fail;}
'''
main=r'''
int main(void){
 WCHAR cmd[260],longpath[300];assert(startup_command(cmd)>0&&equal_w(cmd,L"\"C:\\My Programs\\EmoClip.exe\""));
 assert(startup_state()==0&&writes==0);load_preferences();assert(theme==0&&noticeMode==2&&showSize==1&&writes==0);
 assert(save_preference(L"Theme",3));profile_fail=1;assert(!save_preference(L"Theme",3));
 assert(startup_change(1)&&startup_state()==1&&writes==1&&open_handles==0);
 module=L"D:\\EmoClip.exe";assert(startup_state()==2);assert(startup_change(1)&&startup_state()==1);
 stored_type=2;assert(startup_state()==2);stored_type=1;stored_bytes=1;assert(startup_state()==2);stored_bytes=600;assert(startup_state()==2);
 assert(startup_change(0)&&startup_state()==0);assert(startup_change(0));int n=writes;
 deny=1;assert(startup_state()==-1&&!startup_change(1)&&writes==n);deny=0;
 missing_key=1;assert(startup_state()==0&&startup_change(0)&&!startup_change(1));missing_key=0;
 for(int i=0;i<299;i++)longpath[i]='a';longpath[299]=0;module=longpath;
 assert(!startup_command(cmd)&&!startup_change(1)&&writes==n&&open_handles==0);
 puts("PASS: opt-in startup, quoted paths, stale/malformed entries, permission failures, bounded portable preferences (mock)");
}
'''
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'test.c';p.write_text(prefix+core+main)
 exe=Path(td)/'test';subprocess.run([os.environ.get('CC','clang'),'-fshort-wchar','-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
