#!/usr/bin/env python3
"""Exercise production lens placement and pinned-image aspect fit."""
from pathlib import Path
import subprocess, tempfile, os
s=Path(__file__).with_name('EmoClip.c').read_text()
clamp=s[s.index('static int clamp('):s.index('static int cursor(')]
lens=s[s.index('static int lens_layout('):s.index('static void refresh_lens(')]
fit=s[s.index('static void fit_image('):s.index('static void free_pin(')]
prefix='''#include <assert.h>\n#include <stdio.h>\n#include <stdlib.h>\ntypedef struct {int x,y;} POINT; typedef struct {int left,top,right,bottom;} RECT; typedef unsigned long long SIZE_T;\n'''
main=r'''
int main(void){
 RECT d,s;int w,h;assert(!lens_layout((POINT){0,0},(RECT){0,0,100,100},&d,&s));
 assert(!lens_layout((POINT){-1,0},(RECT){0,0,1920,1080},&d,&s));
 srand(19);
 for(int i=0;i<20000;i++){
  int x=rand()%2000,y=rand()%1200,W=160+rand()%2400,H=160+rand()%1600;
  RECT b={x,y,x+W,y+H};POINT p={x+rand()%(W+1),y+rand()%(H+1)};
  assert(lens_layout(p,b,&d,&s));
  assert(d.left>=b.left&&d.top>=b.top&&d.right<=b.right&&d.bottom<=b.bottom&&d.right-d.left==144&&d.bottom-d.top==144);
  assert(s.left>=b.left&&s.top>=b.top&&s.right<=b.right&&s.bottom<=b.bottom&&s.right-s.left==17&&s.bottom-s.top==17);
  assert(p.x>=s.left&&p.x<=s.right&&p.y>=s.top&&p.y<=s.bottom);
  int a=1+rand()%10000,c=1+rand()%10000,aw=1+rand()%10000,ah=1+rand()%10000;
  fit_image(a,c,aw,ah,&w,&h);assert(w>0&&h>0&&w<=aw&&h<=ah&&(w==aw||h==ah));
 }
 fit_image(1920,1080,640,480,&w,&h);assert(w==640&&h==360);
 fit_image(1080,1920,640,480,&w,&h);assert(w==270&&h==480);
 fit_image(0,10,640,480,&w,&h);assert(!w&&!h);
 puts("PASS: 20000 lens bounds and aspect-fit cases, edge and invalid geometry (host model)");
}
'''
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'test.c';p.write_text(prefix+clamp+lens+fit+main)
 exe=Path(td)/'test';subprocess.run([os.environ.get('CC','clang'),'-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
