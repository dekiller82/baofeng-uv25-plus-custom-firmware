#include "app.h"
extern u32 fw_text(u32 y,u32 x,const char*s,u32 h,u32 bg,u32 fg,u32 sp);
/* Morse from the signal strength (carrier on/off), adapts to the speed; 1 sample = 5 ms */
static const char M[65]="  ETIANMSURWDKGOHVF?L?PJBXCYZQ\?\?54?3\?\?\?2\?\?+\?\?\?\?16=/\?\?\?\?\?7\?\?\?8?90";
static u16 lo4,hi4,run,gap; static u8 dot4,code,down,cand,x,y,snd,sp; static u16 s3d,s73; static u32 f;
SEC void put(u32 c){
  char b[2]; b[0]=c; b[1]=0; fw_text(80+18*y,8*x,b,16,0,GRN,0);
  if(++x>=40){ x=0; if(++y>=7) y=0; fw_fill(80+18*y,0,320,18,0); }
}
SEC void end(void){ if(code>1){ put(code<64?M[code]:'?'); code=1; } }
SEC void sample(u32 r){
  u32 v,t; r*=4;
  if(r>hi4) hi4=r; else if(hi4>lo4&&!(run&15)) hi4--;
  if(r<lo4) lo4=r; else if(!(run&7)) lo4++;
  t=down?lo4+(hi4-lo4)/3:lo4+(hi4-lo4)/2; v=hi4-lo4>64&&r>t;
  if(run<60000) run++;
  if(v==down){ cand=0; if(!down){ if(run*4>dot4*2+dot4/4&&code>1){ end(); sp=1; } if(sp&&run*4>dot4*5){ put(' '); sp=0; } } return; }
  if(++cand<2) return;
  cand=0; t=run; run=0; down=v;
  if(v) return;                      /* the end of a gap is handled above */
  if(t<4||t>400) return;
  if(!code) code=1;
  if(t*4<dot4*2u){ code=code<64?code*2:255; v=t*4; } else { code=code<64?code*2+1:255; v=t*4/3; }
  if(v<24)v=24; if(v>240)v=240; dot4=(dot4*3+v+2)/4;
}
SEC void usb(u32 on){ if(on){ fw_wr(0x3d,0); fw_wr(0x73,s73|0x10); fw_wr(0x48,0xb3aa); fw_wr(0x47,0x6540); fw_amp(5); } else { fw_wr(0x3d,s3d); fw_wr(0x73,s73); aud(0); } }
SEC void open(void){ title("Morse decoder");
  char b[16]; f=fw_get32(REC(ACT)); s3d=fw_rd(0x3d); s73=fw_rd(0x73); rxset(f); fs(b,f); t16(56,8,b,0,WHT);
  fw_ms(20); lo4=hi4=fw_rssi()*4; dot4=64; code=1; t16(222,4,"0 = clear     5 = sound",0,GREY);
}
SEC void tick(void){
  char b[16]; u32 i;
  for(i=0;i<8;i++){ sample(fw_rssi()); fw_us(4850); }
  if(++S->cnt>=12){ S->cnt=0; db(b,hi4/4); t16(56,120,b,0,YEL); fw_sprintf(b,"%d WPM ",960/dot4); t16(56,180,b,0,ACC); }
}
SEC u32 key(u32*ev){
  if(ev[1]!=0x10) return 0;
  if(ev[0]=='0'){ x=y=0; code=1; fw_fill(80,0,320,126,0); return 1; }
  if(ev[0]=='5'){ usb(snd^=1); return 1; }
  return 0;
}
ENTRY u32 entry(u32 e,u32 a){
  if(!e) open(); else if(e==1) tick(); else if(e==2) return key((u32*)a); else usb(0);
  return 1;
}
