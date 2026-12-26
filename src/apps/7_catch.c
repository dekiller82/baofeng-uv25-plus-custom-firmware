#include "app.h"
static u32 fo,got; static u8 p,n,bad;
SEC void cnton(void){ n=0; fw_wr(0x32,0x0244); fw_wr(0x32,0x0245); }
SEC void path(void){ fw_path(0,0); fw_path(p,1); t16(120,140,p?"UHF":"VHF",0,ACC); fo=0; bad=0; cnton(); }
SEC void tick(void){
  u32 r,f,d;
  if(got||++n<20) return;
  r=fw_rd(0x0d);
  if(!(r&0x8000)){
    f=(r&0x7ff)<<16|fw_rd(0x0e); d=f-fo+50; fo=f; cnton();
    if(d<100&&(p?f-30000000<36000000:f-5000000<25000000)){
      f=(f+312)/625*625; fw_rxon(0); fw_tune(f); fw_rxon(1); fw_us(6000);
      if(fw_rssi()>=110&&fw_band(f)){ char b[16]; got=f; fw_beep(4); fw_light(); fw_fill(60,0,320,180,0); fs(b,f); t24(80,90,b,GRN); hint(130,90,"0","to VFO"); hint(150,90,"*","save channel"); hint(170,90,"5","search again"); return; }
    }
    if(++bad<4) return;
  } else if(n<60) return;
  p^=1; path();
}
SEC void start(void){ title("Nearby catcher"); got=0; t24(180,80,"Hold it close",GREY); path(); }
SEC u32 key(u32*ev){
  u32 c=ev[1],d=ev[0]-'0'; if(!got) return 0;
  if(c==0x17) return save(got);
  if(c!=0x10) return 0;
  if(d==5) start(); else if(!d) return go(got);
  return 1;
}
static u8 v_;      /* 1 = noodbaken */
#include "x_beacon.h"
ENTRY u32 entry(u32 e,u32 a){
  if(!e) v_=a==24;
  if(v_){ if(!e) bopen(); else if(e==1) btick(); else if(e==2) return bkey((u32*)a); else bclose(); return 1; }
  if(!e) start(); else if(e==1) tick(); else if(e==2) return key((u32*)a); else fw_wr(0x32,0x0244);
  return 1;
}
