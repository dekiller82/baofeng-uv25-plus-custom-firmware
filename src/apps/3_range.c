#include "app.h"
/* everything between two frequencies; step in 10/3 Hz so 8.33 kHz is exact */
typedef struct{u32 lo,hi; u16 st; char n[14];} Pr;
static const Pr P[7]={{11800000,13700000,2500,"Airband"},{14400000,14600000,3750,"2 m ham"},{15600000,16202500,7500,"Marine"},
 {43000000,44000000,3750,"70 cm ham"},{44600625,44619375,3750,"PMR446"},{2696500,2740500,3000,"CB 27 MHz"},{13600000,17400000,3750,"VHF all"}};
static const u16 ST[6]={1500,1875,2500,3000,3750,7500}; static const char SN[6][6]={"5","6.25","8.33","10","12.5","25"};
static u32 lo,hi,n,top,hf[5],ign[16]; static u16 st,off,upd; static u32 swp,flr,lim; static u8 rnd; static u8 mode,nd,dg[6],hs[5],ni,lt;
SEC u32 fr(u32 i){ return lo+i*st/3; }
SEC void menu(void){
  u32 i; char b[4]; mode=0; title("Range scan"); b[1]=0;
  for(i=0;i<7;i++){ b[0]='1'+i; t16(56+20*i,12,b,0,ACC); t16(56+20*i,36,P[i].n,0,WHT); }
  t16(56+140,12,"0",0,ACC); t16(56+140,36,"type my own range",0,WHT);
}
SEC void hits(void){ u32 i; char b[16]; for(i=0;i<5;i++) if(hf[i]){ fs(b,hf[i]); t16(140+16*i,8,b,0,i?GREY:WHT); db(b,2*hs[i]); t16(140+16*i,104,b,0,YEL); } }
SEC void run(void){
  char b[40]; u32 a,i; mode=2; n=0; upd=0; swp=0; flr=~0u; lim=thr(); top=(hi-lo)*3/st; title("Range scan");
  fw_sprintf(b,"%d.%03d - %d.%03d MHz",lo/100000,lo%100000/100,hi/100000,hi%100000/100); t16(56,8,b,0,GREY);
  for(i=0;i<5&&ST[i]!=st;i++); fw_sprintf(b,"Step %s kHz",SN[i]); t16(56,200,b,0,YEL);
  hint(138,176,"up","next"); hint(154,176,"0","to VFO"); hint(170,176,"*","save channel"); hint(186,176,"9","ignore"); hint(202,176,"5","step"); hint(218,176,"#","new range");
  hits();
}
SEC void own(void){
  char b[24]; u32 i; if(mode!=1){ mode=1; nd=0; title("Range scan"); t16(130,8,"3 digits from, 3 to (MHz)   * = undo",0,GREY); }
  for(i=0;i<6;i++) b[i+(i>2)]=i<nd?'0'+dg[i]:'_'; b[3]='-'; b[7]=0; t24(90,110,b,ACC);
}
SEC void leave(void){ aud(0); fw_fill(112,0,320,24,0); mode=2; upd=0; n++; }
SEC void show(u32 f,u32 hit){
  char b[16]; fs(b,f); t24(80,8,b,hit?GRN:WHT);
  if(!hit){ char c[40]; u32 w=top?n*320/top:0; if(w>320)w=320; fw_fill(112,0,w,4,ACC); fw_fill(112,w,320-w,4,0x2945); fw_sprintf(c,"%d channels   sweep %d ",top+1,swp+1); t16(119,8,c,0,GREY); }
}
SEC void found(u32 r){
  u32 i,f=fr(n),k,b=n;
  for(k=1;k<=b-n+2&&k<16&&n+k<=top;k++){ rxset(fr(n+k)); fw_us(4000); i=fw_rssi(); if(i>r){ r=i; b=n+k; } }   /* strongest neighbor */
  n=b; f=fr(n);
  for(i=0;i<16;i++) if(ign[i]==f) return;
  rxset(f); fw_ms(12); if(!sq()) return;
  mode=3; off=0; lt=0; fw_fill(112,0,320,24,0); aud(1); show(f,1);
  for(i=0;i<4&&hf[i]!=f;i++);
  for(;i;i--){ hf[i]=hf[i-1]; hs[i]=hs[i-1]; }
  hf[0]=f; hs[0]=r/2; hits(); fw_light();
}
SEC void tick(void){
  u32 k,r;
  if(mode==3){
    if(++lt>=20){ lt=0; bar(116,fw_rssi()); }
    if(sq()) off=0; else if(++off==3) aud(0); else if(off>120) leave();
    if(!off&&!(lt&15)) aud(1);
    return;
  }
  if(mode!=2) return;
  for(k=0;k<4;k++){
    if(n>top){ n=0; swp++; lim=thr(); }
    rxset(fr(n)); fw_us(2000); r=fw_rssi();
    /* follow the noise floor (1/16 step, 0.5 dB): fast down, slow up; only check what is 5 dB above it */
    if(flr==~0u||r*16<flr) flr=flr==~0u?r*16:flr-(flr-r*16+3)/4; else flr+=r*16-flr>4?4:r*16-flr;
    if(r>=lim&&r*16>=flr+160){ found(r); if(mode==3) return; }
    n++;
  }
  if(++upd>=12u+rnd){ upd=0; rnd=(rnd*5+3)&7; show(fr(n),0); if(!(n&63)) fw_light(); }
}
SEC u32 key(u32*ev){
  u32 c=ev[1],d=ev[0]-'0',i,f;
  if(c!=0x10){
    if(mode==1&&c==0x17){ if(nd) nd--; own(); return 1; }
    if(mode<2) return 0;
    if(c-0x13<4){ if(mode==3) leave(); return 1; }
    if(c==0x17){ f=mode==3?fr(n):hf[0]; return f?save(f):(fw_beep(7),1); }
    if(c==0x18){ aud(0); menu(); return 1; }
    return 0;
  }
  if(!mode){
    if(!d){ own(); return 1; }
    if(d>7) return 1;
    lo=P[d-1].lo; hi=P[d-1].hi; st=P[d-1].st; run(); return 1;
  }
  if(mode==1){
    dg[nd++]=d; own(); if(nd<6) return 1;
    lo=(dg[0]*100+dg[1]*10+dg[2])*100000; hi=(dg[3]*100+dg[4]*10+dg[5])*100000; st=lo-10800000<2800000?2500:3750;
    if(lo<1800000||hi<=lo||hi>99900000){ fw_beep(7); mode=0; own(); t16(150,8,"Use 018-999, low end first",0,YEL); return 1; }
    run(); return 1;
  }
  if(!d) return go(mode==3?fr(n):hf[0]?hf[0]:fr(n));
  if(d==9&&mode==3){ ign[ni++&15]=fr(n); leave(); return 1; }
  if(d==5){ aud(0); for(i=0;i<5&&ST[i]!=st;i++); st=ST[i>=5?0:i+1]; run(); return 1; }
  return 1;
}
ENTRY u32 entry(u32 e,u32 a){
  if(!e) menu(); else if(e==1) tick(); else if(e==2) return key((u32*)a); else aud(0);
  return 1;
}
