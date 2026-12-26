/* SOS beacon: SOS and GPS position in audible Morse on the chosen channel, then listen.
   Transmits through the same entry as the PTT key: blocks, battery check and time limit still apply. */
#include "ui2.h"
extern void fw_ptt(void),fw_mic(u32 mute);
#define ALM B8(0x2000055c)      /* alarm state; 2 = hold the transmitter without the siren */
#define TXS B8(0x200005fd)
#define TOT (*(volatile u16*)0x200005fe)
#define U 10                     /* dot = 10 rounds of 10 ms: 12 words per minute */
enum{READY,KEYUP,SEND,TAIL,HEAR,TALK};
static u8 ph,on_,nb,iv,open_,heard,okp; static u16 tm,sent,sec; static u32 fq,cd,code; static u8 mp; static char ms[48]; static u8 lp[14];
static const u16 IV[3]={60,180,600};
SEC char*num_(char*d,const u8*p){
  u32 t=p[1]*36000+p[2]*600+fw_get32(p+3); fw_sprintf(d,"%d.%04d",t/36000,t%36000*5/18);
  while(*d) d++; *d++=p[0]; *d=0; return d;
}
SEC void make(void){
  char*d; if(POS[0]&&B8(0x20000778)){ memcpy(lp,POS+3,14); okp=1; }
  memcpy(ms,"SOS SOS SOS",12); if(okp){ d=ms+11; *d++=' '; d=num_(d,lp); *d++=' '; num_(d,lp+7); }
}
SEC void stat(const char*s,u32 c){ fl(136,8,304,s,1,c,0,0); }
SEC void info(void){
  char b[40]; u32 g=POS[0]&&B8(0x20000778); make(); fl(92,8,304,ms,0,WHT,0,0);
  fl(112,8,304,!B8(0x20000778)?"GPS is off: turn it on to send your position":g?"Position from GPS":okp?"No GPS now: sends the last known position":"No GPS fix yet: sends SOS only",0,g?GRN:YEL,0,0);
  fw_sprintf(b,"Sent %d times%s",sent,heard?". Heard a signal!":""); fl(168,8,304,b,0,heard?GRN:SIL,0,0);
  fw_sprintf(b,"1 2 3 = every 1, 3 or 10 minutes (%d)",IV[iv]/60); fl(200,8,304,b,0,GREY,0,0);
}
SEC void bopen(void){
  char b[16]; u32 s=ACT; title("SOS beacon"); ph=READY; sent=heard=0; fq=fw_get32(REC(s));
  if(S->vfo[s]) memcpy(b,"VFO",4); else clean(b,REC(s)+14,12); fl(56,8,170,b,1,WHT,0,0); fs(b,fq); fl(56,180,132,b,1,ACC,0,1);
  info(); stat("Hold OK to start",YEL); fl(220,8,304,"Uses this channel. Red = stop",0,GREY,0,0);
}
SEC void hear(u32 t){ ph=HEAR; cd=t; sec=~0; open_=0; pth=0; rxset(fq); aud(0); info(); fl(220,8,304,"OK = send now. PTT = talk. Red = stop",0,GREY,0,0); }
SEC void stop(void){ if(ph==SEND||ph==TAIL){ fw_tonoff(); fw_mic(0); } ALM=0; }
SEC void go_(void){
  aud(0); S->p1=1; make(); ALM=0; fw_ptt();
  if(!F0&&sent){ hear(3000); return; }      /* repeat refused, for example because the battery dipped: try again in 30 s */
  if(!F0){ S->p1=0; ph=READY; stat("Can't transmit on this channel",RED); return; }
  ALM=2; ph=KEYUP; tm=200; stat("Sending ...",RED); fw_light();
}
/* character to dots and dashes: leading 1, then dash = 1 */
SEC u32 pat(u32 c){
  u32 k,d=c-'0',v=1; if(d<10){ for(k=0;k<5;k++) v=v*2+(d<6?k>=d:k<d-5); return v; }
  return c=='S'?8:c=='O'?15:c=='N'?6:c=='E'?2:c=='W'?11:85;
}
SEC void morse_(void){
  u32 c; if(tm){ tm--; return; }
  if(on_){ on_=0; fw_tone(0); tm=nb?U-1:3*U-1; return; }
  if(!nb){
    c=ms[mp++]; if(!c){ ph=TAIL; tm=30; return; }
    fw_fill(108,8,304*mp/48,2,RED);
    if(c==' '){ tm=4*U-1; return; }
    code=pat(c); for(nb=0;code>>nb>1;nb++);
  }
  nb--; on_=1; fw_tone(80); tm=(code>>nb&1?3*U:U)-1;
}
SEC void btick(void){
  char b[32]; u32 q;
  if(ph==READY){ if(++tm>=100){ tm=0; info(); } return; }
  if(ph==HEAR){
    if(F0){ ph=TALK; aud(0); return; }
    if(!(++tm&3)){ q=sq(); if(q){ if(!open_){ open_=1; heard=1; aud(1); fw_light(); info(); } if(cd<1500) cd=1500; } else if(open_){ open_=0; aud(0); } }
    if(!cd--){ go_(); return; }
    if(cd/100!=sec){ sec=cd/100; if(open_) stat("Signal! Listening ...",GRN); else { fw_sprintf(b,"Listening, next in %d s",sec+1); stat(b,ACC); } if(!(sec&7)) info(); }
    return;
  }
  if(ph==TALK){ if(!F0) hear(IV[iv]*100); return; }
  if(!F0||ph>KEYUP&&TXS!=2){ stop(); ph=TALK; return; }      /* PTT or the time limit interrupted it */
  if(ph==KEYUP){
    if(TXS==2){ TOT=900; fw_mic(1); fw_tonon(1); fw_tone(0); ph=SEND; mp=nb=on_=0; tm=60; } else if(!--tm){ stop(); ph=TALK; }
  } else if(ph==SEND) morse_();
  else if(!--tm){ stop(); sent++; ph=TALK; }
}
SEC u32 bkey(u32*ev){
  u32 c=ev[1],d=ev[0]-'1';
  if(c==0x12) return 0;
  if(c==0x10&&d<3){ iv=d; if(ph==HEAR&&cd>IV[d]*100u) cd=IV[d]*100; if(ph==READY||ph==HEAR) info(); return 1; }
  if(ph==READY&&c==0x1f) go_(); else if(ph==HEAR&&(c==0x11||c==0x1f)) cd=0;
  return ph!=READY||c==0x11||c==0x1f||c==0x10;
}
SEC void bclose(void){ stop(); aud(0); S->p1=0; }
