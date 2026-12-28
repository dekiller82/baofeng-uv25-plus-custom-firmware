#define GEDAAN
#include "../apps/app.h"
#include "../apps/ui2.h"
/* second part of the app: loaded separately at 0x20004790 */
#undef SEC
#define SEC static __attribute__((noinline,section(".x2")))
#include "map.h"
#include "cab.h"
#include "rep.h"
#undef SEC
#define SEC static __attribute__((noinline))
/* what can be heard here: runs through a group of the frequency book or the repeaters nearby */
typedef struct{ u16 ng,ne; u32 eo,no; } Hd;
typedef struct{ char n[28]; u16 a,n_; } Gr;
typedef struct{ u32 f; char n[18]; u8 note,fl; } En;
typedef struct{ u16 i; u8 c,r; } Hit;
#define NH 24
static Hd h; static u32 bk,rp; static u8 st,all,nh,lk,mute,lt; static u16 sel,top_,n,g0,cur,ng,off,dur,rnd_; static char gn[28]; static u32 hf,lst; static u16 lr;
#define ht ((Hit*)0x200045e0)      /* 96 bytes */
#define skip ((u8*)0x20004580)
SEC void get(u32 i,En*e){
  if(st==2){ Re r; re(rp,ng?ix[i]:i,&r); e->f=r.f; memcpy(e->n,r.n,16); e->n[16]=0; } else fw_flash(bk+h.eo+24*(g0+i),e,24);
}
SEC void row(u32 i){
  u32 y; char b[20]; Gr q; En e;
  if(!st){ if(i-top_>5) return; y=52+31*(i-top_); cb=i==sel?SEL:CARD; round_(y,4,312,29,cb);
    if(!i) fw_sprintf(q.n,"Repeaters near you"); else if(i==1) fw_sprintf(q.n,"Everything in the book"); else fw_flash(bk+12+32*(i-2),&q,32);
    fw_sprintf(b,"%d",i<9?i+1:0); if(i<10) T(y+7,12,b,0,ACC,320); T(y+2,34,q.n,1,WHT,314); return; }
  if(i-top_>3) return; y=88+28*(i-top_); cb=i==sel?SEL:CARD; round_(y,4,312,26,cb); get(ht[i].i,&e); T(y+1,12,e.n,1,lk&&e.f==hf?GRN:WHT,186);
  fs(b,e.f); fld(y+5,188,78,b,0,YEL,1); fw_sprintf(b,"%dx",ht[i].c); fld(y+5,268,42,b,0,SIL,1);
}
SEC void rows(void){ u32 v=st?4:6,m=st?nh:n,i; if(sel<top_) top_=sel; if(sel-top_>=v&&sel>=top_) top_=sel-v+1; for(i=top_;i<m&&i<top_+v;i++) row(i); }
SEC void groups(void){ st=0; aud(0); n=h.ng+2; fw_fill(50,0,320,190,0); title("Active here"); top_=0; rows(); }
SEC void stat(void){ char b[40]; fw_sprintf(b,mute?"%d channels, round %d, sound off":"%d channels, round %d",n,rnd_+1); fl(54,8,304,b,0,SIL,0,0); }
SEC void begin(u32 s){
  Gr q; u32 i; int p[2]; for(i=0;i<56;i++) skip[i]=0; nh=lk=0; lst=0; cur=0; rnd_=0; off=0; g0=0; ng=0;
  if(!s){ rp=need(39); if(rp<2){ st=3; return; } st=2; n=rn(rp); if(!here(p)){ ng=1; n=nearest(rp,n,p); if(n>60) n=60; } fw_sprintf(gn,ng?"Repeaters near you":"All repeaters, no GPS"); }
  else { st=1; if(s==1){ n=h.ne; fw_sprintf(gn,"Everything"); } else { fw_flash(bk+12+32*(s-2),&q,32); g0=q.a; n=q.n_; memcpy(gn,q.n,28); } }
  sel=top_=0; fw_fill(50,0,320,190,0); title(gn); stat(); fl(110,8,304,"Listening ...",1,SIL,0,0);
  fl(207,8,304,"0 = skip this one    5 = sound on or off",0,SIL,0,0); fl(223,8,304,"OK = tune    * = save as channel",0,DGR,0,0);
}
SEC void leave(void){ u32 i; aud(0); lk=0; lst=hf; lr=300; rows(); fw_fill(76,0,320,8,0); cur++; }
SEC void hit(u32 r){
  u32 i,k,b=cur,x,m; En e,q; get(cur,&e);
  /* a strong transmitter also shows on the channel next to it: take the strongest neighbor */
  for(k=1;k<3;k++){ i=cur+k; if(i>=n) break; get(i,&q); if(q.f-e.f+2500<=5000){ rxset(q.f); fw_us(4000); x=fw_rssi(); if(x>r+4){ r=x; b=i; } } }
  if(skip[b>>3]>>(b&7)&1){ cur=b+1; return; }
  cur=b; get(b,&e); hf=e.f; rxset(e.f); fw_ms(12); if(!sq()){ cur++; return; }
  for(i=0;i<nh&&(get(ht[i].i,&q),q.f!=e.f);i++);      /* same frequency = same row */
  if(i<nh){ if(ht[i].c<99) ht[i].c++; ht[i].r=r/2; }
  else {
    if(!nh) fw_fill(84,0,320,120,0);
    if(nh<NH) nh++; for(m=nh-1;m;m--) ht[m]=ht[m-1]; ht[0].i=b; ht[0].c=1; ht[0].r=r/2; i=0; if(sel||top_) { if(sel+1<nh) sel++; }
  }
  lk=1; off=dur=lt=0; if(!mute) aud(1); rows(); fw_light();
}
SEC void tick(void){
  u32 k,r,j; En e;
  if(st-1>1u) return;
  if(lk){
    dur++; if(++lt>=20){ lt=0; r=fw_rssi(); r=r<40?0:(r-40)/2; if(r>152) r=152; fw_fill(76,8,2*r,4,GRN); fw_fill(76,8+2*r,304-2*r,4,0x2945); }
    if(sq()){ off=0; } else if(++off==3) aud(0);
    if(off>(mute?5:120)||dur>(mute?30:500)) leave();
    return; }
  if(lr) lr--;      /* for 3 seconds, don't return to what was just heard */
  for(k=0;k<3;k++){
    for(j=0;j<n&&(cur>=n||skip[cur>>3]>>(cur&7)&1);j++) if(++cur>=n){ cur=0; rnd_++; stat(); }
    if(cur>=n||j>=n) return;
    get(cur,&e); if(!(e.f==lst&&lr)&&e.f>=1800000&&e.f<100000000){ rxset(e.f); fw_us(2500); r=fw_rssi(); if(r>=thr()){ fw_ms(10); if(sq()){ hit(r); return; } } }
    cur++;
  }
  if(++off>=12){ off=0; fw_fill(76,8,cur*304/n,4,ACC); fw_fill(76,8+cur*304/n,304-cur*304/n,4,0x2945); }
}
SEC u32 key(u32 c,u32 d){
  u32 o=sel,m=st?nh:n; En e; Re r;
  if(c==0x12){ if(!st) return 0; o=all; groups(); sel=o; rows(); return 1; }
  if(st==3) return 1;
  if(c==0x10&&!st){ d=d?d-1:9; if(d>=n) return 1; sel=d; c=0x11; }
  if(c==0x11&&!st){ all=sel; begin(sel); return 1; }
  if(c==0x10&&(d==2||d==8)) c=d==2?0x13:0x15;
  if(c-0x13<4){ if(!m) return 1; sel=c<0x15?(o?o-1:m-1):(o+1<m?o+1:0); if(sel<top_||sel-top_>=(st?4:6)) rows(); else { row(o); row(sel); } return 1; }
  if(!st) return 1;
  if(c==0x10&&d==5){ mute^=1; stat(); if(lk) aud(!mute); return 1; }
  if(!nh){ if(c!=0x10) fw_beep(7); return 1; }
  if(c==0x10&&!d){ u32 f,i; get(lk?cur:ht[sel].i,&e); f=e.f; if(lk){ leave(); off=0; } for(i=0;i<n;i++){ get(i,&e); if(e.f==f) skip[i>>3]|=1<<(i&7); } fw_beep(4); return 1; }
  if(c!=0x11&&c!=0x17) return 1;
  o=ht[sel].i; get(o,&e);
  if(st==2){ re(rp,ng?ix[o]:o,&r); return c==0x11?tune(r.f,SH(r),r.t):savr(r.f,SH(r),r.t,r.n); }
  return c==0x11?go(e.f):savr(e.f,0,0,e.n);
}
ENTRY u32 entry(u32 e,u32 a){
  if(!e){ title("Active here"); bk=0; if(!image(0x18b400,0x20004790,1648)){ fl(110,8,304,"Load the apps again",1,YEL,0,0); return 1; }
    bk=need(37); if(bk>1){ fw_flash(bk,&h,12); sel=0; groups(); } return 1; }
  if(e==2) return bk<2?0:key(((u32*)a)[1],*(u32*)a-'0');
  if(bk<2) return 1;
  if(e==1) tick(); else if(e==4) aud(0);
  return 1;
}
