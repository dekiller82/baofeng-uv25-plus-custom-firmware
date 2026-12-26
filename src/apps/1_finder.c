#include "app.h"
/* signal finder: level against the peak, beeps get faster and higher near the peak */
static u32 f; static u16 L,pk,s7e; static u8 gi,wait,snd,cnt,x; static u16 due;
SEC void start(u32 nf){
  char b[16]; f=nf; rxset(f); fw_wr(0x7e,(s7e&0xfff)|0xb000); fw_wr(0x13,GT[gi=0]);
  fs(b,f); t24(58,8,b,WHT); L=pk=0; x=0; wait=3; due=0; fw_fill(150,0,320,66,0);
}
SEC void open(void){ title("Signal finder");
  snd=1; s7e=fw_rd(0x7e); start(fw_get32(REC(ACT)));
  t16(222,4,"0 reset  1 121.5  2 406.03  3 own  5 sound",0,GREY);
}
SEC void beep(u32 n){ fw_tone(n); fw_tonon(0); fw_amp(1); fw_ms(35); fw_tonoff(); fw_amp(2); wait=2; }
SEC void tick(void){
  char b[16]; u32 r,d,h;
  if(due) due--;
  if(wait){ wait--; return; }
  r=fw_rssi();
  if(r>170&&gi<9){ fw_wr(0x13,GT[++gi]); wait=2; return; }
  if(r<110&&gi){ fw_wr(0x13,GT[--gi]); wait=2; return; }
  r+=10*gi; L=L?(3*L+r+2)/4:r;
  if(L>pk) pk=L;
  d=pk-L;
  if(++cnt>=12){
    cnt=0; bar(92,L); db(b,L); t24(118,8,b,d<6?GRN:WHT); t24(118,80,"Peak",GREY); db(b,pk); t24(118,140,b,YEL);
    fw_sprintf(b,"ATT %d ",gi); t16(122,220,b,0,GREY);
    h=L<40?1:(L-40)/4+1; if(h>66)h=66;
    fw_fill(150,2*x,2,66-h,0); fw_fill(216-h,2*x,2,h,d<6?GRN:d<30?YEL:RED); x=x>=159?0:x+1; fw_fill(150,2*x,2,66,0x2945);
    if(!x) fw_light();
  }
  if(snd&&!due&&L>62){ if(d>90)d=90; due=8+d; beep(180-d); }
}
SEC u32 key(u32*ev){
  if(ev[1]!=0x10) return 0;
  switch(ev[0]-'0'){
    case 0: pk=L; return 1;
    case 1: start(12150000); return 1;
    case 2: start(40603000); return 1;
    case 3: start(fw_get32(REC(ACT))); return 1;
    case 5: snd^=1; return 1;
  }
  return 0;
}
#include "x_log.h"
static u8 v_;      /* 1 = signaallog */
ENTRY u32 entry(u32 e,u32 a){
  if(!e) v_=a==7;
  if(v_){ if(!e) lopen(); else if(e==2) return lkey((u32*)a); return 1; }
  if(!e) open(); else if(e==1) tick(); else if(e==2) return key((u32*)a);
  else { fw_wr(0x7e,s7e); fw_wr(0x13,GT[0]); fw_amp(2); }
  return 1;
}
