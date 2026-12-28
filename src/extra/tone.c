#include "../apps/app.h"
#include "../apps/ui2.h"
#include "cab.h"
/* which CTCSS or DCS is on a signal: same measurement as the search in the stock firmware */
extern u32 fw_tfind(void); extern void fw_tset(u32 f),fw_dcs(void);
static u32 f; static int sh; static u16 r51,r37,r52,got,cand; static u8 cnt,inp,sig,lt,off; static u16 tm; static char nm[13];
#define KIND B8(0x20000504)
SEC void say(const char*a,const char*b,u32 c){ round_(88,4,312,62,CARD); cb=CARD; T(94,14,a,0,SIL,310); T(114,14,b,1,c,310); }
SEC void foot(const char*a,const char*b){ fl(191,8,304,a,0,WHT,0,0); fl(207,8,304,b,0,SIL,0,0); }
SEC void start(void){
  char b[16]; aud(0); got=cand=cnt=tm=off=lt=0; sig=2; rxset(inp?f+sh:f); fw_tset(inp?f+sh:f);
  fs(b,inp?f+sh:f); fl(56,8,190,b,1,ACC,0,0); fl(62,200,112,inp?"repeater input":sh?"repeater output":"",0,SIL,0,1);
  foot(sh?"# = switch between output and input":"","5 = start again"); fl(223,8,304,"Uses the channel or VFO you were on",0,DGR,0,0);
}
/* measured value -> code as the radio stores it, 0 = nothing */
SEC u32 meas(void){
  u32 v=fw_tfind(),i,t,d; if(!v) return 0;
  if(KIND==1){ v=v*1000/2065; for(i=0;i<51;i++){ t=*(volatile u16*)(0x08016680+2*i); d=t>v?t-v:v-t; if(d<8&&t>=600) return t; } return 0; }
  if(((u32(*)(u32))fw_dcs)(v)) return *(u32*)0x2000108c;
  return ((u32(*)(u32))fw_dcs)(~v&0x7fffff)?*(u32*)0x2000108c+105:0;
}
SEC void tick(void){
  u32 v; char b[20],t[14];
  if(++lt>=5){ lt=0; bar(164,fw_rssi()); }
  if(!sq()){ if(sig&&++off>25){ aud(0); if(sig==1||!tm){ if(!got) say("Waiting","No signal yet",SIL); cand=cnt=0; } sig=0; tm=1; } return; }
  off=0; if(sig!=1){ sig=1; tm=0; aud(1); if(!got) say("Signal found","Measuring ...",WHT); }
  fw_light(); if(got||++tm%5) return;
  v=meas();
  if(v&&v==cand){ if(++cnt>=3){ got=v; tns(t,v); fw_sprintf(b,v>=600?"CTCSS %s":"%s",t); say(inp?"Tone people send to the repeater":"Tone on this signal",b,GRN); foot("OK = use it to transmit   * = save",sh?"5 = again   # = output or input":"5 = again"); fw_beep(4); } }
  else if(v){ cand=v; cnt=1; }
  if(tm==400&&!got&&!cand) say("There is a signal, but","No tone",YEL);
}
SEC u32 key(u32 c,u32 d){
  if(c==0x12) return 0;
  if(c==0x11||c==0x17){ if(!got){ fw_beep(7); return 1; } return c==0x11?tune(f,sh,got):savr(f,sh,got,nm); }
  if(c==0x18&&sh){ inp^=1; start(); return 1; }
  if(c==0x10&&d==5){ start(); return 1; }
  fw_beep(7); return 1;
}
ENTRY u32 entry(u32 e,u32 a){
  if(!e){ u8*r=REC(ACT); u32 t; title("Tone finder"); r51=fw_rd(0x51); r37=fw_rd(0x37); r52=fw_rd(0x52); f=fw_get32(r); t=fw_get32(r+5); sh=r[10]-1<2u&&t-f+1000000<2000000?t-f:0;
    if(S->vfo[ACT]) nm[0]=0; else clean(nm,r+14,12); start(); }
  else if(e==1) tick();
  else if(e==2) return key(((u32*)a)[1],*(u32*)a-'0');
  else if(e==4){ aud(0); fw_wr(0x37,r37); fw_wr(0x51,r51); fw_wr(0x52,r52); }
  return 1;
}
