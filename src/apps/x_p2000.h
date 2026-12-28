/* P2000: FLEX 1600 baud on 169.650 MHz, received with the data modem of the radio chip.
   The modem starts on the short sync word 5555 (present in every idle part) and then gives raw bits, lowest byte first (seen on the radio, 2026-12-26).
   We look for the marker 870CA6C6 at every bit position, both polarities.
   Then 32 bits of frame info, 40 idle bits, 11 blocks of 8 words (bits interleaved) */
typedef struct{u32 cap; u8 cy,fr,ng,ln; char t[248];} Pm;
#define PM ((Pm*)0x20004400)      /* 8 messages, free memory below the stack */
#define W ((u32*)0x20004c00)      /* 88 words */
#define grp ((u8*)0x20004d80)     /* units per group */
#define gc ((u32*)0x20004da0)      /* number of one unit per group: gives the service and area */
#define FCFG 0x189800      /* filters and beep: each choice adds 1 byte, the last one below 0x80 counts */
#define BADW 0x80000000
#include "ui2.h"
/* second piece of code: stored in block 5 at 176a00, copied to free memory below the stack when opened */
#define X2 static __attribute__((noinline,section(".x2")))
#define X2A 0x20004e20
typedef struct{u32 fiw,wt,no,ex; u16 s43,s3f,s2b,la,s73;} Vs;      /* outside the module, which is full */
#define Z ((Vs*)0x20004d60)
#define fiw Z->fiw
#define wt Z->wt
#define no Z->no
#define ex Z->ex
#define s43 Z->s43
#define s3f Z->s3f
#define s2b Z->s2b
#define la Z->la
#define s73 Z->s73
typedef struct{u16 tx,sy,cl,bad;} Sc;      /* reception page: transmissions, chip locks, frames with a clean first block, messages with a gap */
#define sc ((Sc*)0x20005400)
#define sr (*(u32*)0x20004d90)
static u16 np,rc,st_,fc,at,lr; static u8 pd; static u8 nf,fl0,ao,fn,bud,ra,vt,inv,bf,bz,ds,fs_,ar,hd2,nm,vw,dl,dm,dp,bp,cy,fr,on_;
/* 3F: only bit 12. With bit 13 the stock GPS receiver (0800970c, GPS on) empties the same FIFO.
   preamble (59 bits 7:4) 0 = 1 byte: a frame starts with only 4 bytes of 0101, and 2 of those are the sync word.
   The network only transmits when there is something to send, without a fixed rhythm (heard 2026-12-26): so misses are counted from the signal strength, not from the frame numbers */
SEC void arm(void){
  static const u8 R[]={0x59,0x58,0x70,0x72,0x5a,0x5b,0x5c,0x5d,0x5e,0x3f,0x59,0x59,0x43,0x73};
  static const u16 V[]={0,0,0xe0,0x4087,0x5555,0x5555,0x5625,0xffe0,0x204,0x1000,0x4000,0x1000}; u32 i;
  for(i=0;i<14;i++) fw_wr(R[i],i==1?0x3c1:i==12?0x3628:i==13?s73|16:V[i]);
  np=~0; rc=st_=ra=fc=lr=0;
}
SEC u32 bits(u32 x){ u32 n=0; for(;x;x&=x-1) n++; return n; }
/* BCH(31,21): repair 1 or (two) 2 wrong bits; with 2, or in a bad block, the parity must match too; returns the 21 data bits or BADW */
SEC u32 fix(u32 w,u32 two){
  u16 t[31]; u32 s=0,i,j,r=1;
  for(i=0;i<31;i++){ s=s<<1|(w>>i&1); if(s&0x400) s^=0x769; }
  if(s){
    for(i=31;i--;){ t[i]=r; r<<=1; if(r&0x400) r^=0x769; }
    for(i=0;i<31;i++){ if(t[i]==s){ w^=1<<i; goto ok; } if(two) for(j=0;j<i;j++) if((t[i]^t[j])==s){ w^=1<<i|1<<j; two=0; goto ok; } }
    return BADW;
  }
ok: return !two&&bits(w)&1?BADW:w&0x1fffff;
}
/* cycle and frame give the time within the hour */
SEC void clk(char*b,const char*f,u32 c,u32 r,u32 x){ c=c*240+r*15/8; fw_sprintf(b,f,c/60,c%60,x); }
/* names are at the end of block 5 (stage4_apps.py): 0-4 service, 5-20 area */
SEC char*nm_(u32 i){ char*b=(char*)0x20004de0+16*(i>4); fw_flash(0x176800+16*i,b,16); return b; }
#define AN(i) nm_(5+(i))
/* pager number AABCCCC: AA area (01-15), B 2 = ambulance, 3 = police, otherwise fire; 17 = rescue. Correct for 99% of 83000 known numbers */
SEC u32 area(u32 c){ c/=100000; return c<16?c:0; }
SEC u32 svc(Pm*m){
  u32 c=m->cap/1000,k=c%100; const char*t=m->t;
  if(c<1700) return k-20<7?2:k-30<10?3:1;
  if(c<1800) return 4;
  return (t[0]=='A'||t[0]=='B')&&t[1]-'0'<4u&&t[2]==' '?2:t[0]=='P'&&t[1]==' '&&t[2]-'0'<6u?1:0;
}
/* unknown always passes: rather one message too many than one missed */
SEC u32 okf(u32 v,u32 a){ return (!fs_||!v||v==fs_)&&(!ar||!a||a==ar); }
SEC u32 want(Pm*m){ return okf(svc(m),area(m->cap)); }
X2 void stat(void){
  char b[48]; clk(b,"last %02d:%02d",cy,fr,0);
  fl(32,200,112,on_?b:"listening",0,on_?GRN:YEL,0x0a2c,1);
  fw_sprintf(b,"received %d of %d   signal -%03d",no,ex+nf,160-la/2); fl(50,4,312,b,0,GREY,0,0);
}
SEC void redraw(void){ dl=0; if(np==0xffff) bud=12; dm=vw; dp=255; }
X2 void diag(u32 y,u32 i){
  static const char*const F[]={"Transmissions heard  %d","Frames on air  %d","Frames received  %d","First block clean  %d","Messages with a gap  %d","Chip locks  %d","Noise floor  -%03d"};
  char b[64]; u32 v[7]={sc->tx,ex+nf,no,sc->cl,sc->bad,sc->sy,160-fl0/2}; if(i<7){ fw_sprintf(b,F[i],v[i]); T(y,4,b,0,WHT,320); } }
SEC void line(void){
  char b[64]; u32 y=68+17*dl++,n,c=WHT; Pm*m=PM+(hd2-dm&7); fw_fill(y,0,320,17,0); cb=0;
  if(vt){ diag(y,dl-1); return; }
  if(dm>=nm){ if(!nm&&dl==4) t16(y,60,"Waiting for messages",0,GREY); return; }
  if(dp==255){ n=area(m->cap); clk(b,"xx:%02d:%02d  ",m->cy,m->fr,0); fw_sprintf(b+10,m->ng?"%s   %s   +%d":"%s   %s",svc(m)?nm_(svc(m)):"P2000",n?AN(n):"",m->ng); dp=0; c="\2\0\1\3\4"[svc(m)]; c=c==0?RED:c==1?YEL:c==3?ACC:GRN; }
  else {
    u32 w=0,k=0,z=m->ln-dp;      /* wrap on width, preferably at a space */
    for(n=0;n<z;n++){ b[0]=m->t[dp+n]; b[1]=0; if(b[0]==' ') k=n; w+=T(999,0,b,0,0,999); if(w>312||n>60){ if(k) n=k; break; } }
    memcpy(b,m->t+dp,n); b[n]=0; dp+=n; if(m->t[dp]==' ') dp++;
    if(dp>=m->ln){ dm++; dp=255; }
  }
  T(y,4,b,0,c,320);
}
X2 void text(u32 a,u32 m,u32 e){
  Pm*q=PM+(hd2+1&7),*o=PM+hd2; u32 f=W[m]>>11&3,i,k,c,n=0,q0=a,z=0;
  for(i=m+1;i<e;i++) if(W[i]==BADW){ if((!z++||W[i-1]!=BADW)&&n<240){ memcpy(q->t+n,"[...]",5); n+=5; } } else for(k=i==m+1&&f==3;k<3;k++){
    c=W[i]>>7*k&127; if(c==3||!c||n>246) continue;
    q->t[n++]=c<32||c>126?' ':c;
  }
  while(n&&q->t[n-1]==' ') n--;
  if(!n||2*z>=e-m) return;
  if(z) sc->bad++;
  q->t[n]=0; k=a-2029568<16?grp[a-2029568]:0; if(k){ grp[a-2029568]=0; k--; if(gc[a-2029568]) a=gc[a-2029568]; gc[(u32)(q0-2029568)]=0; }
  q->cap=a; if(!want(q)) return;
  if(nm){ for(i=0;i<=n&&o->t[i]==q->t[i];i++); if(i>n){ if(o->ng<200) o->ng+=k+1; if(!vw) redraw(); return; } }      /* same message for another unit */
  q->cy=cy; q->fr=fr; q->ng=k; q->ln=n; hd2=hd2+1&7; if(nm<8) nm++;
  if(vw){ if(vw<nm-1) vw++; } else redraw();
  fw_light(); bf=bp;
}
/* n = number of words received; 0 = not enough yet */
SEC u32 pages(u32 n){
  u32 b=*W,v,a,i,p,x,m,e;
  if(!b||b>=0x1fffff) return 1;
  v=b>>10&63; a=(b>>8&3)+1; if(v<a||2*v-a>88) return 1;
  if(2*v-a>n) return 0;
  for(p=0;p<2;p++) for(i=a;i<v;i++){
    b=W[i]; x=W[v+i-a]; if(!b||b>=0x1fffff||x==BADW) continue;
    m=x>>7&127; e=m+(x>>14&127); a=(*W>>8&3)+1;
    if((x>>4&7)==1){ if(p&&(x>>17)<16){ Pm*g=(Pm*)(gc+(x>>17)); grp[x>>17]++; if(!g->cap||!want(g)) g->cap=b-0x8000; } continue; }
    if((x>>4&7)!=5&&(x>>4&7)||!m||e==m||e>88) continue;
    if(!p){ if(e>n) return 0; } else text(b-0x8000,m,e);
  }
  return 1;
}
/* 1 bit after the marker; 1 = done with this frame */
SEC u32 rbit(u32 c){
  u32 k,n=np++,*q;
  if(n<32){ fiw=fiw>>1|c<<31; if(n<31) return 0;
    k=fix(fiw,1); if(k==BADW||((k+(k>>4)+(k>>8)+(k>>12)+(k>>16)+(k>>20))&15)!=15) return 1;
    cy=k>>4&15; fr=k>>8&127; no++; nf++; on_=1; wt=0; return 0; }
  if(n<72) return 0;
  n-=72; if(n>=2816) return 1;
  q=W+(n>>8)*8+(n&7); *q=*q>>1|c<<31;
  if((n&255)<255) return 0;
  n=n>>8; q=W+n*8; for(c=k=0;k<8;k++) c+=fix(q[k],0)==BADW;
  for(k=0;k<8;k++) q[k]=fix(q[k],c<3);      /* block with many errors: don't guess double errors */
  if(!n&&!c) sc->cl++;
  k=pages(n*8+8); if(k) ra=1+(10-n)*3; return k;      /* the rest of the frame is idle: time to draw */
}
SEC void word(u32 x){
  u32 b,k; x=x>>8&255|(x&255)<<8; rc++;
  for(b=16;b--;){
    k=x>>b&1; sr=sr<<1|k;      /* also during the frame: the marker comes twice, inverted first */
    if(np!=0xffff){ if(rbit(k^inv)) np=~0; continue; }
    k=bits(sr^0x870ca6c6); if(k<3||k>29){ inv=k>29; np=0; }
  }
}
/* empty the FIFO first, then calculate; never draw between two reads (the FIFO flag would get out of step) */
/* clear the flag only after reading: if a word arrives while reading, an empty slot would be read too and everything shifts by 16 bits */
SEC void grab(void){ u32 w[4],j; for(j=0;j<4;j++) w[j]=fw_rd(0x5f); fw_wr(2,0); for(j=0;j<4;j++) word(w[j]); }
SEC void clr(void*p,u32 n){ u8*q=p; while(n--) *q++=0; }
/* is a transmitter on? 12 dB above the lowest value; a frame takes 187 ticks */
SEC void air(void){
  u32 v=fw_rssi(),e; if(v<20) return;
  if(v<fl0) fl0=v; else if(++fn>=(ao?125:25)){ fn=0; if(fl0<240) fl0++; }
  if(v>=fl0+(ao?16:24u)){ if(!ao) at=0; ao=3; la=v; return; }
  if(ao&&!--ao){ if(at>50){ sc->tx++; e=(at+90)/187; if(!e) e=1; if(nf<e) nf=e; } ds=1; }
  if(!ao){ ex+=nf; nf=0; }
}
SEC void ptick(void){
  u32 k;
  /* after each beep the stock code sets 70=0 and restarts the receiver: beep while it draws anyway, then start again */
  if(bf&&bud){ bf=0; fw_beep(4); }
  if(B8(0x200001a8)) bz=1; else if(bz){ bz=0; arm(); }
  wt++;
  at++; if(!bud&&!bz&&!(wt&3)) air();
  if((ds||pd)&&!ao&&!bud&&!rc&&wt>300) bud=pd?12:1,pd=0;      /* nothing on air: the counter may be updated */
  /* drawing takes 25 to 40 ms, which overflows the FIFO: only when idle after a frame, then start again */
  if(bud){ if(ds){ ds=0; stat(); } else if(dl<9) line(); else bud=1; if(!--bud) arm(); return; }
  for(k=0;k<4&&fw_rd(0x0c)&1;k++){ if(!rc) sc->sy++; st_=0; grab(); }
  /* keep listening while the transmitter is on: the next frame follows at once and a restart costs one. Draw when the air is free,
     or when the packet of the chip (1024 words, a frame is 188) can't hold another whole frame and this frame leaves room */
  if(ra&&np==0xffff){
    lr=rc; pd=ds=1; if(vt) dl=0;
    if(rc+ra*5>820){      /* count the rest of this frame: 16 words per block */ if(ra>3){ bud=ra; pd=0; } else arm(); }
    ra=0; return;
  }
  if(rc){
    /* no flag any more: read once anyway; after that the chip's packet is used up and it starts again */
    if(++st_==6) grab();
    if(st_>12||rc-lr>(ao?200:40)&&np==0xffff){ if(pd){ pd=0; bud=12; } else arm(); }      /* without a transmitter it was noise: be ready again at once, with the right bit phase */
  }
  else if(++fc>=1500) arm();
}
SEC void foot(void){ char b[64]; fw_sprintf(b,"1 %s   2 %s   5 %s   0 clear",fs_?nm_(fs_):"All",AN(ar),bp?"beep":"mute"); fl(222,4,312,b,0,GREY,0,0); }
/* filters and beep: 0 = read, 1 = save if something changed */
SEC void set(u32 w){
  u32 i,l=0; u8 c,d=fs_|ar<<2|bp<<6;
  for(i=0;i<1024;i++,l=c){
    fw_flash(FCFG+i,&c,1);
    if(c==255){ if(w&&l!=d) fw_prog(FCFG+i,&d,1); return; }
    if(!w&&c<128){ fs_=c&3; ar=c>>2&15; bp=c>>6; }
  }
}
SEC void popen(void){
  fw_flash(0x176a00,(void*)X2A,1400);
  fs_=ar=bp=0; set(0);
  title("P2000"); nm=vw=on_=pd=0; no=wt=ex=ds=bf=bz=0; vt=ra=ao=nf=fn=0; fl0=255; la=0; bud=12; hd2=7; clr(sc,sizeof(Sc)); s73=fw_rd(0x73);  for(s3f=0;s3f<128;) grp[s3f++]=0; s3f=fw_rd(0x3f); s2b=fw_rd(0x2b);
  rxset(16965000); s43=fw_rd(0x43); fw_wr(0x2b,s2b|0x700); arm(); redraw(); stat(); foot();
}
X2 void pclose(void){
  set(1);
  fw_wr(0x59,0x28); fw_wr(0x58,0); fw_wr(0x70,0); fw_wr(0x3f,s3f); fw_wr(0x2b,s2b); fw_wr(0x43,s43); fw_wr(0x73,s73); fw_wr(2,0); }
X2 u32 pkey(u32*ev){
  u32 c=ev[1],d=ev[0]-'0';
  if(c-0x13<4){ if(c<0x15){ if(vw) vw--; } else if(vw+1<nm) vw++; redraw(); return 1; }
  if(c!=0x10) return 0;
  if(!d){ nm=vw=0; redraw(); return 1; }
  if(d==5){ bp^=1; if(bp) fw_beep(4); foot(); return 1; }
  if(d==9){ vt^=1; redraw(); return 1; }
  if(d>2) return 0;
  if(d==1) fs_=fs_+1&3; else ar=ar+1&15;
  { u32 j=nm,b=hd2-nm+1,n=0; for(;j--;){ Pm*m=PM+(hd2-j&7); if(want(m)){ Pm*o=PM+(b+n++&7); if(o!=m) memcpy(o,m,256); } } hd2=b+n-1&7; nm=n; }      /* what doesn't match is dropped */
  vw=0; foot(); redraw(); return 1;
}
