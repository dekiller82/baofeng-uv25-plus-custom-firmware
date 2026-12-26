#include "app.h"
/* sideband: baseband output of the chip instead of FM */
static u32 f; static u16 s3d,s73; static u8 st,nar; static const u16 ST[5]={1,5,10,100,500};
SEC void set(void){
  char b[24]; rxset(f); if(nar) fw_wr(0x43,0x3658); fw_wr(0x3d,0); fw_wr(0x73,s73|0x10); fw_wr(0x48,0xb3aa); fw_wr(0x47,0x6540);
  fs(b,f); t24(64,8,b,WHT);
  fw_sprintf(b,"Step %d Hz   ",ST[st]*10); t24(120,8,b,YEL); t24(120,200,nar?"Narrow":"Wide  ",ACC);
}
SEC void open(void){ title("Sideband (USB)");
  f=fw_get32(REC(ACT)); st=2; nar=1; s3d=fw_rd(0x3d); s73=fw_rd(0x73); set(); fw_amp(5);
  hint(160,8,"up/dn","tune"); hint(178,8,"1-5","step 10, 50, 100, 1000, 5000 Hz"); hint(196,8,"7","narrow / wide"); hint(214,8,"0","keep in VFO");
}
SEC u32 key(u32*ev){
  u32 c=ev[1],d=ev[0]-'0';
  if(c-0x13<4){ f+=c<0x15?ST[st]:-ST[st]; if(f<1800000)f=1800000; if(f>99900000)f=99900000; }
  else if(c==0x10&&d-1<5) st=d-1;
  else if(c==0x10&&d==7) nar^=1;
  else if(c==0x10&&!d) return go(f);
  else return 0;
  set(); return 1;
}
static u8 v_;      /* 1 = spectrum */
#include "x_scope.h"
ENTRY u32 entry(u32 e,u32 a){
  if(!e) v_=a==19;
  if(v_){ if(!e){ S->mid=fw_get32(REC(ACT)); if(!S->step) S->step=2; sopen(); } else if(e==1) stick(); else if(e==2) return skey((u32*)a); return 1; }
  if(!e) open(); else if(e==1){ if(++S->cnt>=25){ S->cnt=0; bar(94,fw_rssi()); fw_light(); } }
  else if(e==2) return key((u32*)a);
  else { fw_wr(0x3d,s3d); fw_wr(0x73,s73); aud(0); }
  return 1;
}
