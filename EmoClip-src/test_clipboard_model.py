#!/usr/bin/env python3
"""Compile the actual clipboard/cache functions against a strict mock Win32 ABI.
Tests ownership, data, failure and retry paths, not Windows integration."""
from pathlib import Path
import subprocess, tempfile, os
source=Path(__file__).with_name('EmoClip.c').read_text()
core=source[source.index('static void free_cache('):source.index('static void append_w(')]
prefix=r'''
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
typedef uint32_t DWORD,UINT; typedef int32_t LONG; typedef uint16_t WORD; typedef uint8_t BYTE; typedef size_t SIZE_T;
typedef struct {LONG left,top,right,bottom;} RECT;
typedef struct {DWORD biSize;LONG biWidth,biHeight;WORD biPlanes,biBitCount;DWORD biCompression,biSizeImage;LONG biXPelsPerMeter,biYPelsPerMeter;DWORD biClrUsed,biClrImportant;} BITMAPINFOHEADER;
_Static_assert(sizeof(BITMAPINFOHEADER)==40,"header");
typedef struct mem {size_t size; int owned,locked; unsigned char data[];} *HGLOBAL;
#define CF_DIB 8
#define CF_DIBV5 17
#define GMEM_MOVEABLE 2
#define MAX_IMAGE_BYTES (256ULL*1024*1024)
static HGLOBAL cached,clip[18];static SIZE_T cachedBytes;static int cachedW,cachedH,attempts,vw=4,vh=3;static DWORD *origPixels;static void *host;
static DWORD initialSequence,seq;static void *initialOwner,*owner;static int opened,busy,fail_empty,fail_set,corrupt,fail_alloc,fail_close,live,fail_flush,fail_set_once,corrupt_once;
static void log_event(const char *s){(void)s;}static DWORD GetLastError(void){return 5;}static int GdiFlush(void){return !fail_flush;}
static HGLOBAL GlobalAlloc(UINT f,SIZE_T n){assert(f==2);if(fail_alloc && --fail_alloc==0)return NULL;HGLOBAL h=calloc(1,sizeof(*h)+n);assert(h);h->size=n;live++;return h;}
static void *GlobalLock(HGLOBAL h){assert(h);h->locked++;return h->data;}
static void GlobalUnlock(HGLOBAL h){assert(h->locked>0);h->locked--;}
static SIZE_T GlobalSize(HGLOBAL h){return h->size;}
static void GlobalFree(HGLOBAL h){assert(h && !h->owned && !h->locked);live--;free(h);}
static int OpenClipboard(void *h){(void)h;assert(!opened);if(busy)return 0;opened=1;return 1;}
static DWORD GetClipboardSequenceNumber(void){return seq;}
static void *GetClipboardOwner(void){return owner;}
static int EmptyClipboard(void){assert(opened);if(fail_empty)return 0;for(int i=0;i<18;i++)if(clip[i]){clip[i]->owned=0;GlobalFree(clip[i]);clip[i]=NULL;}seq++;return 1;}
static HGLOBAL SetClipboardData(UINT fmt,HGLOBAL h){assert(opened && h && !h->owned && !h->locked && !clip[fmt]);if(fail_set==(int)fmt)return NULL;if(fail_set_once==(int)fmt){fail_set_once=0;return NULL;}clip[fmt]=h;h->owned=1;seq++;if(corrupt==(int)fmt || corrupt_once==(int)fmt){h->data[h->size-1]^=1;corrupt_once=0;}return h;}
static HGLOBAL GetClipboardData(UINT fmt){assert(opened);return clip[fmt];}
static int CloseClipboard(void){assert(opened);opened=0;return !fail_close;}
'''
suffix=r'''
int main(void){
 DWORD pix[12];origPixels=pix;for(int i=0;i<12;i++)pix[i]=i+1;
 assert(cache_region((RECT){1,0,4,3})==1);assert(cachedW==3 && cachedH==3);
 DWORD *d=(DWORD*)(cached->data+40);assert(d[0]==0xff00000a && d[8]==0xff000004);
 HGLOBAL saved=cached;assert(cache_region((RECT){0,0,0,0})==0 && cached==saved);
 assert(cache_region((RECT){-1,0,4,3})==-1 && cached==saved);
 assert(cache_region((RECT){0,0,5,3})==-1 && cached==saved);
 assert(cache_region((RECT){0,0,4,4})==-1 && cached==saved);
 fail_flush=1;assert(cache_region((RECT){1,0,4,3})==-1 && cached==saved && live==1);fail_flush=0;
 for(int i=0;i<1000;i++){pix[1]=i;assert(cache_region((RECT){1,0,4,3})==1);assert(write_clipboard(0)==1);assert(live==3);}
 saved=cached;busy=1;initialSequence=seq;assert(write_clipboard(0)==0 && live==3 && cached==saved);busy=0;
 assert(write_clipboard(1)==1);initialSequence=seq;seq++;assert(write_clipboard(1)==-3 && cached==saved && live==3);
 initialSequence=seq;owner=(void*)2;assert(write_clipboard(1)==-3 && live==3);initialOwner=owner;
 initialSequence=0;assert(write_clipboard(1)==-3 && live==3);initialSequence=seq;
 fail_empty=1;assert(write_clipboard(0)==0 && live==3);fail_empty=0;
 fail_alloc=1;assert(write_clipboard(0)==-2 && live==3);fail_alloc=2;assert(write_clipboard(0)==2 && live==2);
 fail_set=CF_DIBV5;assert(write_clipboard(0)==2 && live==2);fail_set=CF_DIB;assert(write_clipboard(0)==-1 && live==1);fail_set=0;
 fail_set_once=CF_DIB;assert(write_clipboard(0)==1 && live==3);
 corrupt_once=CF_DIB;assert(write_clipboard(0)==2 && live==2 && !clip[CF_DIBV5]);
 corrupt=CF_DIB;assert(write_clipboard(0)==-1 && live==2);corrupt=CF_DIBV5;assert(write_clipboard(0)==2 && live==2 && !clip[CF_DIBV5]);
 fail_alloc=3;assert(write_clipboard(0)==-1 && live==3);corrupt=0;
 fail_close=1;assert(write_clipboard(0)==-1 && live==3);fail_alloc=1;assert(write_clipboard(0)==-1 && live==3);fail_close=0;
 assert(write_clipboard(0)==1 && cached==saved && live==3);assert(OpenClipboard(host));assert(EmptyClipboard());assert(CloseClipboard());free_cache();assert(live==0);
 puts("PASS: 1000 verified writes, busy/retry/changed, allocation/set/verify/close failure, empty/out-of-bounds crop, failed GDI flush, corrupt V5 fallback, owner/sequence guard, ownership/leaks (mock)");
}
'''
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'test.c';p.write_text(prefix+core+suffix)
 exe=Path(td)/'test';subprocess.run([os.environ.get('CC','clang'),'-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
