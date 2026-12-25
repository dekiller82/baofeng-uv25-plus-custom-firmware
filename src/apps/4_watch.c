#include "app.h"
/* A, B and two fixed channels in turn; P1/P2 have priority */
typedef struct{u8 m,k; char n[10]; u32 f;} Cf;
static u32 f[4]; static char nm[4][13]; static u8 at,live,on,lt; static u16 off,pr;
static const char T[4][3]={"A","B","P1","P2"};
SEC void row(u32 i){
  char b[16]; u32 y=60+38*i,c=live&&on==i?GRN:GREY;
  t24(y,8,T[i],c); fw_fill(y,40,280,25,0);
  if(f[i]){ t24(y,44,nm[i],live&&on==i?GRN:WHT); fs(b,f[i]); t16(y+5,220,b,0,c); } else t24(y,44,"Not set",GREY);
}
SEC void open(void){ title("Full watch");
  u32 i,s; Cf c;
  for(s=0;s<2;s++){ f[s]=fw_get32(REC(s)); if(S->vfo[s]) memcpy(nm[s],"VFO",4); else clean(nm[s],REC(s)+14,12); }
  for(i=0;i<256;i++){ fw_flash(CFGF+16*i,&c,16); if(c.m!=0xa5) break; s=2+(c.k&1); f[s]=c.f; clean(nm[s],(u8*)c.n,10); }
  live=at=0; for(i=0;i<4;i++) row(i);
  t16(216,4,"1/2 = save A as P1/P2     0 = keep in VFO",0,GREY);
}
SEC void put(u32 k){
  Cf c[2]; u32 i,j,n=0;
  f[2+k]=f[0]; memcpy(nm[2+k],nm[0],13); nm[2+k][10]=0;
  for(i=0;i<256;i++){ fw_flash(CFGF+16*i,c,1); if(c[0].m==255) break; }
  for(j=0;j<2;j++) if(j==k||(i==256&&f[2+j])){ c[n].m=0xa5; c[n].k=j; memcpy(c[n].n,nm[2+j],10); c[n].f=f[2+j]; n++; }
  if(i==256){ fw_erase(CFGF); i=0; }
  fw_prog(CFGF+16*i,c,16*n); row(2+k); fw_beep(4);
}
SEC u32 test(u32 i){
  if(!f[i]) return 0;
  rxset(f[i]); fw_us(2500); if(fw_rssi()<thr()) return 0;
  fw_ms(10); return sq();
}
SEC void hit(u32 i){ u32 o=on; aud(0); on=i; if(live) row(o); live=1; off=0; pr=0; lt=0; aud(1); row(i); fw_light(); }
SEC void tick(void){
  u32 i;
  if(live){
    if(++lt>=20){ lt=0; bar(200,fw_rssi()); if(!off) aud(1); }
    if(sq()) off=0; else if(++off==3) aud(0); else if(off>100){ live=0; row(on); return; }
    if(on<2&&++pr>=200){ pr=0; for(i=2;i<4;i++) if(test(i)){ hit(i); return; } rxset(f[on]); fw_ms(5); }
    return;
  }
  i=at++&3; if(test(i)) hit(i);
}
SEC u32 key(u32*ev){
  u32 d=ev[0]-'0';
  if(ev[1]!=0x10) return 0;
  if(d-1<2){ put(d-1); return 1; }
  if(!d&&live) return go(f[on]);
  return 0;
}
ENTRY u32 entry(u32 e,u32 a){
  if(!e) open(); else if(e==1) tick(); else if(e==2) return key((u32*)a); else aud(0);
  return 1;
}
