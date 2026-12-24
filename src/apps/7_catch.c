#include "app.h"
static u32 fo; static u8 p,n,bad;
SEC void cnton(void){ n=0; fw_wr(0x32,0x0244); fw_wr(0x32,0x0245); }
SEC void path(void){ fw_path(0,0); fw_path(p,1); t16(120,140,p?"UHF":"VHF",0,ACC); fo=0; bad=0; cnton(); }
SEC void tick(void){
  u32 r,f,d;
  if(++n<20) return;
  r=fw_rd(0x0d);
  if(!(r&0x8000)){
    f=(r&0x7ff)<<16|fw_rd(0x0e); d=f-fo+50; fo=f; cnton();
    if(d<100&&(p?f-30000000<36000000:f-5000000<25000000)){
      f=(f+312)/625*625; fw_rxon(0); fw_tune(f); fw_rxon(1); fw_us(6000);
      if(fw_rssi()>=110&&fw_band(f)){ go(f); return; }
    }
    if(++bad<4) return;
  } else if(n<60) return;
  p^=1; path();
}
ENTRY u32 entry(u32 e,u32 a){
  if(!e){ t24(180,60,"HOLD IT CLOSE",GREY); path(); } else if(e==1) tick(); else if(e==2) return 0; else fw_wr(0x32,0x0244);
  return 1;
}
