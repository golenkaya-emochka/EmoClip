#!/usr/bin/env python3
"""Exercise production geometry helpers and dirty-cell state transitions on Linux."""
from pathlib import Path
import subprocess, tempfile, os
s=Path(__file__).with_name('EmoClip.c').read_text()
clamp=s[s.index('static int clamp('):s.index('static POINT cursor(')]
geom=s[s.index('static int valid_rect('):s.index('static int equal_w(')]
paint=s[s.index('static int pixel_state('):s.index('static void compose_cell(')]
prefix='''#include <assert.h>\n#include <stdio.h>\n#include <stdlib.h>\ntypedef struct {int x,y;} POINT;\ntypedef struct {int left,top,right,bottom;} RECT;\nstatic int vx=-64,vy=-32,vw=128,vh=96,windowCount;\nstatic RECT windowRects[512];\n'''
main=r'''
int main(void){
 RECT bounds={0,0,vw,vh};
 RECT r=local_rect((RECT){-80,-50,20,20});assert(same_rect(r,(RECT){0,0,84,52}));
 windowRects[0]=(RECT){10,10,40,40};windowRects[1]=(RECT){0,0,50,50};windowCount=2;
 assert(same_rect(pick_window((POINT){15,15}),windowRects[0]));
 assert(same_rect(pick_window((POINT){40,40}),windowRects[1]));
 assert(!valid_rect(pick_window((POINT){50,50})));
 POINT p={0,96};adjust_point(&p,-10,10);assert(p.x==0 && p.y==96);
 adjust_point(&p,10,-10);assert(p.x==10 && p.y==86);
 srand(12345);
 for(int i=0;i<5000;i++){
   int x=rand()%128,y=rand()%96,X=x+1+rand()%(128-x),Y=y+1+rand()%(96-y);
   RECT a={x,y,X,Y};
   x=rand()%128;y=rand()%96;X=x+1+rand()%(128-x);Y=y+1+rand()%(96-y);
   RECT b={x,y,X,Y};if(i%11==0)b=(RECT){0,0,0,0};
   RECT l=place_label(a,bounds);assert(valid_rect(l)&&l.left>=0&&l.top>=0&&l.right<=vw&&l.bottom<=vh);
   int xs[8],ys[8],nx=0,ny=0;edges(a,xs,&nx,ys,&ny);edges(b,xs,&nx,ys,&ny);assert(nx<=8&&ny<=8);
   for(int j=0;j+1<ny;j++)for(int k=0;k+1<nx;k++){
     int old=pixel_state(a,xs[k],ys[j]),new=pixel_state(b,xs[k],ys[j]);
     for(int yy=ys[j];yy<ys[j+1];yy++)for(int xx=xs[k];xx<xs[k+1];xx++){
       assert(pixel_state(a,xx,yy)==old);assert(pixel_state(b,xx,yy)==new);
     }
   }
 }
 puts("PASS: 5000 selection transitions, clipped screen coordinates, label bounds, window priority, precision clamps (host model)");
}
'''
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'test.c';p.write_text(prefix+clamp+geom+paint+main)
 exe=Path(td)/'test';subprocess.run([os.environ.get('CC','clang'),'-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
