#include "../apps/app.h"
#include "../apps/ui2.h"
#include "cab.h"
/* frequency book. data: u16 groups, u16 rows, u32 start of rows, u32 start of notes; group 32 bytes, row 24 bytes, note 44 bytes */
typedef struct{ u16 ng,ne; u32 eo,no; } Hd;
typedef struct{ char n[28]; u16 a,n_; } Gr;
typedef struct{ u32 f; char n[18]; u8 note,fl; } En;
static Hd h; static u32 at; static u8 st; static u8 grp; static u16 sel,top_,n; static Gr g;
static const char FL[4][40]={"Listen only","Licence needed to transmit","No licence, but approved radio only","For emergencies only"};
static const u16 FC[4]={SIL,YEL,GRN,RED};
#define VIS 6
SEC void en(u32 i,En*e){ fw_flash(at+h.eo+24*(g.a+i),e,24); }
SEC void row(u32 i){
  u32 y; char b[16]; Gr q; En e; if(i-top_>=(st?5:VIS)) return;
  if(!st){ y=52+31*(i-top_); cb=i==sel?SEL:CARD; round_(y,4,312,29,cb); fw_flash(at+12+32*i,&q,32); fw_sprintf(b,"%d",i<9?i+1:0); if(i<10) T(y+7,12,b,0,ACC,320); T(y+2,34,q.n,1,WHT,314); return; }
  y=52+28*(i-top_); cb=i==sel?SEL:CARD; round_(y,4,312,26,cb); en(i,&e); T(y+1,12,e.n,1,WHT,206); fs(b,e.f); fld(y+5,210,98,b,0,YEL,1);
}
SEC void note(void){ En e; char b[44]; en(sel,&e); fw_flash(at+h.no+44*e.note,b,44); fl(191,8,304,b,0,WHT,0,0); fl(207,8,304,FL[e.fl&3],0,FC[e.fl&3],0,0); }
SEC void show(void){ u32 i,v=st?5:VIS; if(sel<top_) top_=sel; if(sel-top_>=v&&sel>=top_) top_=sel-v+1; for(i=top_;i<n&&i<top_+v;i++) row(i); if(st) note(); }
SEC void list(u32 s,u32 k){
  st=s; sel=k; top_=0; fw_fill(50,0,320,190,0);
  if(!s){ title("Frequency book"); n=h.ng; } else { fw_flash(at+12+32*grp,&g,32); title(g.n); n=g.n_; fl(223,8,304,"OK = tune    * = save as channel",0,DGR,0,0); }
  show();
}
ENTRY u32 entry(u32 e,u32 a){
  u32*ev=(u32*)a,c,d,o,v; En q;
  if(!e){ title("Frequency book"); at=need(37); if(at>1){ fw_flash(at,&h,12); list(0,0); } return 1; }
  if(at<2) return e!=2;
  if(e!=2) return 1;
  c=ev[1]; d=ev[0]-'0'; o=sel; v=st?5:VIS;
  if(c==0x12){ if(!st) return 0; list(0,grp); return 1; }
  if(c==0x10&&!st){ d=d?d-1:9; if(d>=n) return 1; sel=d; c=0x11; }
  if(c==0x10){ c=d==2?0x13:d==8?0x15:0; if(d==4||d==6){ sel=d==4?(o<5?0:o-5):(o+5<n?o+5:n-1); show(); return 1; } if(!c) return 1; }
  if(c==0x11&&!st){ grp=sel; list(1,0); return 1; }
  if(c==0x11){ en(sel,&q); return go(q.f); }
  if(c==0x17&&st){ en(sel,&q); return save(q.f); }
  if(c-0x13<4){ sel=c<0x15?(o?o-1:n-1):(o+1<n?o+1:0); if(sel<top_||sel-top_>=v) show(); else { row(o); row(sel); if(st) note(); } return 1; }
  return 0;
}
