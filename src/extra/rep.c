#include "map.h"
#include "cab.h"
#include "rep.h"
/* repeaters: nearest first (GPS or a chosen place), or A to Z */
static u32 at; static u16 nr,n,sel,top_; static u8 md; static int me[2];      /* md 0 = A-Z, 1 = from GPS, 2 = from a place */
SEC u32 id(u32 i){ return md?ix[i]:i; }
SEC void row(u32 i){
  u32 y,g; char b[24],d[12]; Re e; int p[2]; if(i-top_>4) return;
  y=52+28*(i-top_); cb=i==sel?SEL:CARD; round_(y,4,312,26,cb); re(at,id(i),&e); T(y+1,12,e.n,1,WHT,196);
  if(md){ rxy(&e,p); dst(d,vec(p[0]-me[0],p[1]-me[1],me[1],&g)); fw_sprintf(b,"%s %s",d,NW+(g+22)/45*3); } else fs(b,e.f);
  fld(y+5,200,108,b,0,YEL,1);
}
SEC void note(void){
  Re e; char b[48],s[12],t[14],f[12]; re(at,id(sel),&e); shs(s,SH(e)); tns(t,e.t); fs(f,e.f); f[7]=0;
  fw_sprintf(b,"%s  %s  %s  %s",e.c,f,s,e.t?t:"tone not listed"); fl(191,8,304,b,0,e.t?WHT:YEL,0,0);
}
SEC void list(void){
  u32 i; fw_fill(50,0,320,190,0); title(!md?"Repeaters A to Z":md==1?"Repeaters near you":"Near this town"); if(sel>=n) sel=0;
  top_=sel>4?sel-4:0; for(i=top_;i<n&&i<top_+5u;i++) row(i); note();
  fl(207,8,304,md?"# = near this    5 = A to Z":B8(0x20000778)?"# = near this    5 = near you":"# = near this    GPS is off",0,SIL,0,0); fl(223,8,304,"OK = tune    * = save as channel",0,DGR,0,0);
}
SEC void near(u32 m){ md=m; n=nearest(at,nr,me); sel=0; list(); }
SEC void move(u32 o,u32 s){ sel=s; if(s<top_||s-top_>4){ list(); return; } row(o); row(s); note(); }
SEC u32 key(u32 c,u32 d){
  u32 o=sel,k; Re e,q;
  if(c==0x12) return 0;
  re(at,id(sel),&e);
  if(c==0x11) return tune(e.f,SH(e),e.t);
  if(c==0x17){ for(k=0;k<8&&e.c[k];k++) e.n[k]=e.c[k]; e.n[k]=0; return savr(e.f,SH(e),e.t,e.n); }
  if(c==0x18){ rxy(&e,me); near(2); return 1; }
  if(c==0x10){
    if(d==5){ if(!md){ k=here(me); if(k){ fl(207,8,304,k==1?"GPS is off, see Settings":"No GPS position yet",0,RED,0,0); fw_beep(7); } else near(1); } else { sel=id(sel); md=0; n=nr; list(); } return 1; }
    if(d==2) c=0x13; else if(d==8) c=0x15;
    else if(d==4||d==6){
      if(md) o=d==4?(o<5?0:o-5):(o+5<n?o+5:n-1);
      else if(d==6){ for(;o+1<n;){ re(at,++o,&q); if(q.n[0]!=e.n[0]) break; } }
      else { for(k=e.n[0];o&&(re(at,o-1,&q),q.n[0]==k);) o--; if(o==sel&&o){ re(at,--o,&q); k=q.n[0]; for(;o&&(re(at,o-1,&q),q.n[0]==k);) o--; } }
      move(sel,o); return 1; }
    else return 1;
  }
  if(c-0x13<4){ move(o,c<0x15?(o?o-1:n-1):(o+1<n?o+1:0)); return 1; }
  return 0;
}
ENTRY u32 entry(u32 e,u32 a){
  if(!e){ title("Repeater book"); at=need(39); if(at>1){ nr=rn(at); n=nr; if(!here(me)) near(1); else list(); } return 1; }
  if(e==2) return at<2?0:key(((u32*)a)[1],*(u32*)a-'0');
  return 1;
}
