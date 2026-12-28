typedef unsigned char u8; typedef unsigned short u16; typedef unsigned u32; typedef signed char s8;
#define B8(a) (*(volatile u8*)(a))
#define H16(a) (*(volatile u16*)(a))
#define ACT B8(0x20000676)
#define F0 B8(0x200005f0)
#define F1 B8(0x200005f1)
#define RXS B8(0x20000616)
#define POS ((u8*)0x200027d0)
#define GR ((u8*)0x200027e9)
#define REC(s) ((u8*)0x20000788+30*(s))
#define BAR 0
#define DIM 0x2945
#define ACC 0x07ff
#define GREY 0xad75
/* stock firmware functions, addresses are in compiler.py */
extern void fw_fill(u32 y,u32 x,u32 w,u32 h,u32 c);
extern u32 fw_text(u32 y,u32 x,const char*s,u32 h,u32 bg,u32 fg,u32 sp);
extern void fw_mono(u32 y,u32 x,u32 w,u32 h,const void*p,u32 bg,u32 fg);
extern int fw_sprintf(char*d,const char*f,...);
extern u32 fw_get32(const void*p); extern void fw_put32(u32 v,void*p);
extern void fw_flash(u32 a,void*d,u32 n);
extern void fw_bigfreq(u32 x,u32 y,u32 f,u32 c);
extern void fw_area(u32 m); extern void fw_lock(void),fw_gps(void),fw_batt(void);
extern void fw_radio(void),fw_wake(void),fw_light(void),fw_entry0(void),fw_vfo1(void),fw_vfo2(void);
extern u32 fw_rssi(void); extern u32 fw_band(u32 f); extern void fw_tune(u32 f); extern void fw_rxon(u32 v);
extern void fw_us(u32 n); extern void fw_amp(u32 v),fw_grn(u32 v),fw_red(u32 v); extern void fw_beep(u32 v); extern void fw_bl(u32 v);
extern void fw_gset(u32 p,u32 b),fw_gclr(u32 p,u32 b);
extern void fw_pic(u32 y,u32 x,u32 w,u32 h,void*p); extern void fw_ms(u32 n);
extern u32 as_bank(u32 z,u32 slot); extern void as_RD(void),as_CL(void);
extern u32 fw_rd(u32 r); extern void fw_wr(u32 r,u32 v); extern void fw_path(u32 b,u32 on),fw_mode(void),fw_gpage(u32 i),fw_prog(u32 a,const void*d,u32 n);
extern void *memcpy(void*,const void*,u32);
typedef struct{u32 f,t; char n[12];} Log;
typedef struct{u8 app,was,cnt,last,vfo[2],step,row,x,pk,pkx,bit,live,p1,p2,p3;u32 mid,t;Log g[7]; u8 gi,gh,gon,path,n,bok,z1,z2; u16 gsave,brg; u32 f; u8 b[16]; const char*msg; u32 mt;} St;
#define S ((St*)0x20002b00)
#define SEC __attribute__((noinline))
const char T_mode[]="H\0L\0M\0W\0N\0+\0-\0R\0AM\0CT\0DC\0T";

const char K1[]="A VFO",K2[]="A %03d",K3[]="ZONE %d",K6[]="CH-%03d",KF[]="%d.%05d",KV[]="VFO";
SEC u32 t16(u32 y,u32 x,const char*s,u32 bg,u32 fg){return x+fw_text(y,x,s,16,bg,fg,0);}
SEC u32 t24(u32 y,u32 x,const char*s,u32 fg){return x+fw_text(y,x,s,25,0,fg,0);}
SEC u32 pill(u32 y,u32 x,const char*s,u32 bg){
  fw_fill(y,x,2,16,bg); x=t16(y,x+2,s,bg,0); fw_fill(y,x,2,16,bg); return x+5;}
SEC void clean(char*d,const u8*p,u32 n){ u32 i; for(i=0;i<n&&p[i]>=32&&p[i]<127;i++)d[i]=p[i]; d[i]=0;}
SEC u32 top(u32 a,u32 slot){ if(!a&&slot==ACT) return slot?111:31; return (slot&&!a)?160:31;}

SEC u32 ov(u32 e,u32 a);
/* header line: slot + channel, properties, zone */
SEC void head(u32 a,u32 slot){
  char b[24]; u8*r=REC(slot); u32 big=!a&&slot==ACT,y=top(a,slot),x,c,v=S->vfo[slot]; const char*m=T_mode; u32 bg=big?0x0a2c:DIM;
  if(ov(6,a|slot<<1)) return;
  fw_fill(y,0,320,20,bg); y+=2;
  c=(F1==3&&slot==ACT)?H16(0x20000694):B8(slot?0x2000067c:0x2000067a);
  fw_sprintf(b,v?K1:K2,c+1); b[0]+=slot; x=pill(y,6,b,big?ACC:GREY)+2;
  c=B8(0x20000687+slot); x=pill(y,x,m+c*2,c==1?0x07e0:c?0xfd20:0xfaaa);
  x=pill(y,x,m+(r[11]?6:8),GREY);
  c=fw_get32(r); if(c-10800000<2800000) x=pill(y,x,m+16,0xffe0);
  c=r[10]; if(c==1||c==2) x=pill(y,x,m+8+c*2,GREY);
  c=F0?B8(0x200005f8):r[4]; if(c) x=pill(y,x,c==1?m+19:m+22,0xc61f);
  c=B8(0x20000680+slot); if(c==1||c==2) x=pill(y,x,c==1?m+14:m+25,0xffe0);
  if(!v){ u32 k=as_bank(0,slot); fw_flash(0xa200+16*k,b,16); b[16]=0; clean(b,(u8*)b,16); if((u8)b[0]<=32) fw_sprintf(b,K3,k+1);
    for(c=0;b[c];c++); if(312-8*c>=x) x=312-8*c; else {b[(312-x)>>3]=0;} t16(y,x,b,bg,big?0xffff:GREY);}
}
/* meter: n=0..26 blocks */
SEC void meter(u32 y,u32 n,const char*s,u32 tx){
  u32 i; for(i=0;i<26;i++) fw_fill(y+3,8+10*i,8,10,i>=n?DIM:tx?0xfb20:i<13?0x07e0:i<19?0xffe0:0xf986);
  t16(y,276,s,0,0xffff);}
SEC u32 my(u32 a,u32 slot){return top(a,slot)+((!a&&slot==ACT)?(slot?106:105):55);}
#define IDLE "     "
extern void fw_menu(u32 t),fw_foot(void),fw_eb(void),fw_ef(void);
/* 5..12: new screens from the module; without the module the older screen is used */
SEC void mm(u32 a,u32 slot,u32 n,const char*s,u32 tx){ u32 v[5]; v[0]=a;v[1]=slot;v[2]=n;v[3]=(u32)s;v[4]=tx; if(!ov(7,(u32)v)) meter(my(a,slot),n,s,tx); }
void menu(u32 t){ if(S->app||!ov(10,t)) fw_menu(t); }
/* clearing part of the screen means the cards must be redrawn */
void ar(u32 m){ S->z2=3; fw_area(m); }
void eb(void){ if(!ov(15,0)) fw_eb(); }
void ef(void){ if(!ov(16,0)) fw_ef(); }
void foot(void){ if(!ov(11,0)) fw_foot(); }
void txf(u32 x,u32 y,u32 f,u32 c){ if(!ov(12,f)) fw_bigfreq(x,y,f,c); }
void panel(u32 a,u32 ch,u32 slot){
  char b[16]; u8*r=REC(slot); u32 big=!a&&slot==ACT,y,x,f=fw_get32(r);
  if(S->app) return;
  S->vfo[slot]=ch==0xffff; if(ov(5,a|slot<<1|ch<<8)) return;
  head(a,slot); y=top(a,slot)+24;
  if(big){ y=slot?135:55; fw_bigfreq(20,y,f,0xffff); y+=slot?47:49; }
  x=8;
  if(ch==0xffff) x=t24(y,x,KV,GREY);
  else { clean(b,r+14,12); if(b[0]) x=t24(y,x,b,big?ACC:GREY); else {fw_sprintf(b,K6,ch+1); x=t24(y,x,b,GREY);} }
  fw_fill(y,x,320-x,25,0);
  if(!big){ fw_sprintf(b,KF,f/100000,f%100000); t24(y,195,b,GREY); }
}
void scr(u32 a){
  u32 s,v;
  if(S->app) return;
  if(!a&&S->last!=ACT+1){ S->z2=3; if(!ov(17,0)) fw_area(2); }
  S->last=a?0:ACT+1;
  for(s=0;s<2;s++) if(!a||s==ACT){
    v=B8(0x20000762)>>(4*s)&15; panel(a,v==1?B8(s?0x2000067c:0x2000067a):0xffff,s); mm(a,s,0,IDLE,0);}
}
void clear5e08(u32 a){ if(!S->app){fw_area(2); S->last=a?0:ACT+1; S->z2=3;} }
void icons(u32 slot,u32 b){ if(slot==ACT&&b!=1&&F1!=2&&!S->app) head(0,slot); }
void icon1(u32 slot){ icons(slot,0); }
/* transmit meter (6118) and receive bar (59dc): only clear, or show transmit */
void txbar(u32 lv,u32 r1,u32 r2){ u32 s=r2?1:0; if(!S->app) mm(F1==2,s,lv*26/10,lv?" TX  ":IDLE,1); }
void rxbar(u32 lv,u32 sl){ if(!lv&&!S->app) mm(F1==2,sl&15?1:0,0,IDLE,0); }
/* status bar */
const u8 icp[5]={2,3,0,5,1}; const u8 icx[5]={84,106,128,250,230};
void status(void){
  u32 i,m=0;
  if(S->app) return;
  if(B8(0x2000074c)&&F1!=1&&F1!=2) m|=1;
  if(B8(0x20000782)) m|=2;
  if(B8(0x20000751)) m|=4;
  if(F1==2||B8(0x200001c0)==1) m|=8;
  i=B8(0x20000785); if(i&&i!=255) m|=16;
  for(i=0;i<5;i++) fw_mono(9,icx[i],16,16,(void*)(0x08018190+32*icp[i]),BAR,m>>i&1?(i==0?ACC:0xffff):BAR);
  fw_lock(); fw_gps();
}
void batt(void){ char b[8]; u32 v; if(S->app||F1==1) return; fw_batt(); v=B8(0x20000568)*492u/1000-3; fw_sprintf(b,"%d.%dV",v/10,v%10); if(!ov(9,(u32)b)) t16(9,40,b,BAR,0xffff);}

/* background module in RAM: checked at startup, then called through one entry */
#define BG 0x20002c00
extern u8 ABI_[];
#define ABI ((u32)ABI_)
typedef u32 (*Ov)(u32,u32);
SEC u32 ov(u32 e,u32 a){ return *(volatile u32*)BG==ABI?((Ov)(BG+17))(e,a):0; }
SEC u32 rxslot(void){ return B8(0x2000062a)==1?!ACT:ACT; }
SEC void note(void){
  u32 s=rxslot(),f=fw_get32(REC(s)),i; Log*g=S->g;
  for(i=0;i<6&&g[i].f!=f;i++);
  for(;i;i--) memcpy(g+i,g+i-1,sizeof(Log));
  g->f=f; g->t=S->t; g->n[0]=0; if(!S->vfo[s]) memcpy(g->n,REC(s)+14,12);
  ov(3,0);
}
SEC void title(const char*s){ fw_area(2); fw_fill(30,0,320,20,0x0a2c); t16(32,8,s,0x0a2c,ACC); }
/* gain on strong AM: steps of about 5 dB, chip AGC is fixed meanwhile */
const u16 GT[10]={0x3be,0x37e,0x35e,0x33e,0x31e,0x27e,0x25e,0x23e,0x21e,0x20e};
SEC void agc(void){
  u32 r,i=S->gi;
  if(B8(0x20000024)==6&&RXS==4&&!F0&&!F1&&S->app!=1&&S->app!=4){
    if(!S->gon){ S->gon=1; r=S->gsave=fw_rd(0x7e); fw_wr(0x7e,(r&0xfff)|0xb000); }
    if(S->gh&3){ S->gh--; return; }
    r=fw_rssi();
    if(r>152){ i+=(r-142)/10; if(i>9)i=9; S->gh=0; }
    else if(r<130&&i){ if((S->gh+=4)>=80){ i--; S->gh=0; } }
    else S->gh=0;
    if(i==S->gi) return;
    S->gh=3;
  } else { if(!S->gon) return; S->gon=0; S->gh=0; i=0; fw_wr(0x7e,S->gsave); }
  S->gi=i; fw_wr(0x13,GT[i]);
}
/* explain a refused key: 2 s in the name line of the active slot. tick draws it, because a refusal is often followed by a redraw */
SEC void why(const char*s){ S->msg=s; S->mt=200; }
SEC void say(const char*s){ fw_beep(7); why(s); }
void lkd(void){ say("Locked: hold * to open"); }
void nosc(void){ say(B8(0x2000067d)?"No channels to scan":"Set Freq Range first"); }
void nogp(void){ say("GPS is off"); }
void nofm(void){ say("FM radio is disabled"); }
void nosh(void){ say("No repeater shift set"); }
void noch(void){ say("Not in this zone"); }
extern void fw_voice2(u32 a,u32 b),fw_disp(void);
void nofr(u32 a,u32 b){ fw_voice2(a,b); why("Out of range"); }
void notx(void){ fw_disp(); why(B8(0x20000686)&&B8(0x20000620)==1?"Channel is busy":B8(0x20000569)>4?"Battery too low to send":"Can't transmit here"); }
u32 image(u32 a,u32 d,u32 max){
  u32*h=(u32*)d,c=~0,i,n; u8*p;
  fw_flash(a,h,max); n=h[2]&0xffff;
  if(h[0]==ABI&&n>=16&&n<=max){
    for(p=(u8*)d+8;n>8;n--){ c^=*p++; for(i=0;i<8;i++) c=c&1?c>>1^0xedb88320:c>>1; }
    if(c==h[1]) return 1;
  }
  h[0]=0; return 0;
}
SEC void quit(void);
SEC void morse(void){
  if(++S->cnt<15) return;
  S->cnt=0;
  if(++S->bit>=34) S->bit=0;
  u32 on=S->bit<27&&(0x05477715u>>S->bit&1);
  if(on) fw_gset(0x48000000,0x10); else fw_gclr(0x48000000,0x10);
  fw_red(on); fw_grn(on);
}
SEC void quit(void){
  u32 a=S->app; S->app=0;
  if(a==4) ov(4,0);
  if(a==4) RXS=0;
  if(a==2){ fw_red(0); fw_grn(0); }
  fw_light(); fw_area(0); as_RD();
}
void tick(void){
  u32 a=S->app,rx; S->t++;
  if(a) H16(0x20000630)=100;      /* no automatic key lock inside an app */
  if(S->mt){ if(F1||a) S->mt=0; else { if(S->mt==200) ov(21,(u32)S->msg); if(!--S->mt) as_RD(); } }
  if(!(S->t&1023)) ov(22,0);
  agc();
  /* p1: the beacon app transmits by itself, the normal transmit routine keeps running */
  if(a==4){ if(S->p1||(!F0&&!F1)){ ov(1,0); if(!F0) return; } else { quit(); a=0; } }
  fw_radio();
  if(a==2) morse();
  rx=RXS==4&&!F0&&(F1==0||F1==3);
  if(rx&&!S->was) note();
  S->was=rx;
  if((rx||(S->live&&!F0&&!F1))&&!S->app&&++S->cnt>=20){ char b[8]; u32 r; if(S->live)fw_wake(); r=fw_rssi()+10*S->gi; S->cnt=0; fw_sprintf(b,"-%03d",160-r/2); r=r<40?0:(r-40)/6; mm(0,rxslot(),r>26?26:r,b,0);}
}
/* scan: update number and name, the full screen comes from the normal routine */
void scanpill(u32 ch,u8*n){
  char b[16]; u32 y; if(S->app||++S->z1<3) return; S->z1=0;
  { u32 v[2]; v[0]=ch; v[1]=(u32)n; if(ov(8,(u32)v)) return; }
  y=top(0,ACT); fw_sprintf(b,K2,ch+1); b[0]+=ACT; pill(y+2,6,b,ACC);
}
void hold(u32 d);
/* save colors, scan speed and meter: each choice adds 1 byte, the last one counts. 0xa0-a3 = colors only (old) */
#define CFG 0x189000
extern void fw_erase(u32 a);
void cfg(u32 w){
  u32 i; u8 b,*z=(u8*)0x20002a00;
  for(i=0;i<256;i++){
    fw_flash(CFG+i,&b,1); if(b==255) break;
    if((b&0xfc)!=0xa0&&(b&0xf0)!=0xc0) return;      /* unknown content is left alone */
    if(!w){ z[8]=b&3; if(b&0x40){ z[3]=b>>2&1; S->live=b>>3&1; } }
  }
  if(!w) return;
  if(i==256){ fw_erase(CFG); i=0; }
  b=0xc0|z[8]&3|z[3]<<2|S->live<<3; fw_prog(CFG+i,&b,1);
}
/* finish half-typed input: * = point (88*9), OK = done (the rest becomes 0) */
extern void fw_vfoin(u32*q),fw_chin(u32*q);
SEC u32 ent(u32 c){
  u32*q=(u32*)0x200005c8,n=q[1],ch=B8(0x2000067e),i; u8*d=(u8*)q+18;
  if(!n||c!=0x11&&(c!=0x17||ch)) return 0;
  while(n<3){ for(i=n++;i;i--) d[i]=d[i-1]; d[0]='0'; }      /* pad on the left: 88 = 088, channel 5 = 005 */
  if(c==0x11&&!ch) while(n<6) d[n++]='0';
  q[0]=50; q[1]=n;
  if(c==0x17) ef(); else if(ch) fw_chin(q); else fw_vfoin(q);
  return 1;
}
/* frequency from an app: broadcast goes to the FM radio, the rest to the VFO; back to the main screen */
extern void fw_main(void),fw_fm(void),fw_parse(void);
u32 go(u32 f){
  if(f-8750000<2050000){ H16(0x200001c2)=f/10000; quit(); fw_fm(); return 1; }
  if(!fw_band(f)){ fw_beep(7); return 1; }
  fw_main();      /* dual watch may still be on the other slot: 67d is then the state of that slot */
  if(B8(0x2000067d)) fw_mode();
  *(u32*)0x200006e0=0; B8(0x200006e6)&=31; B8(0x2000068a)=0;      /* tone and shift of a repeater don't belong to another frequency */
  fw_put32(f,(void*)0x2000060d); fw_vfo1(); fw_vfo2(); fw_parse(); fw_vfo1(); quit(); fw_beep(4); return 1;
}
extern void fw_scoff(void);
/* returns 1 when the key was handled */
u32 key(u32*ev){
  u32 a=S->app,c=ev[1];
  if(!a){
    if(!F1&&ent(c)) return 1;
    if(F1==3&&c==0x10&&!B8(0x2000067d)){ fw_scoff(); return 0; }      /* digit during a VFO scan: scan off, the digit counts; with channels = skip */
    if(F1){ if(c==0x12&&F1==3) ev[1]=0x18; if(F1==5&&c-0x10<9) ev[1]=6; return 0; }      /* monitor started from the menu: any key stops it (6 = side key released); red stops a scan */
    if(c==0x0c){ hold(0); return 1; }
    S->f=c; return c==0x2b||c==0x11?ov(0,13):0; }
  if(a==4){
    if(ov(2,(u32)ev)) return 1;
    c=ev[1]; if(ev[0]<256&&(c==2||c-0x0c<20&&c!=0x12)){ fw_beep(7); return 1; }      /* a key without a function no longer closes the app; red does */
  }
  quit(); hold(ev[0]-256); return 1;      /* 256+digit = chosen in the menu, anything else does nothing */
}
/* digit held on the main screen */
void hold(u32 d){
  u8*z=(u8*)0x20002a00; u32 v;
  if(F1||S->app||d==8||d>9) return;
  fw_entry0();
  if(d!=5&&!(d&1)&&d||d==7){ if(!ov(0,d==2?19:d==7?31:d/2+5)) fw_beep(7); return; }      /* 19 = spectrum, 31 = back to base */
  if(d==0) as_CL();
  else if(d==1){ S->live^=1; cfg(1); }
  else if(d==3||d==9){ z+=d==3?3:4; v=*z^=1; if(d==3) cfg(1); fw_red(0); fw_grn(0); fw_bl(1); as_RD(); fw_beep(v?0:4); return; }
  else { S->app=2; S->cnt=S->bit=0; fw_fill(0,0,320,240,0xffff); fw_text(108,140,"SOS",25,0xffff,0xf800,0); return; }
  fw_beep(4);
}
/* startup without a logo: clear the screen, load the module */
void boot(void){ S->mt=0; image(0x171000,BG,2048); cfg(0); ov(20,0); fw_fill(0,0,320,240,0); fw_bl(1); }
/* color theme: 0 = normal; the SOS light always stays white */
u32 tc(u32 c){ return B8(0x20002a08)&&S->app!=2?ov(19,c):c; }
/* date from RMC sentences, which the stock firmware skips */
void gdate(const u8*p){
  u32 i,k=0,c,v=0,q=0,w=0; if(p[4]!='M') return;      /* only RMC has an M there */
  for(i=0;k<9;i++){
    if(i>75) return; c=p[i];
    if(c==','){ if(q<2) v*=10; if(k==7) w=v; k++; if(k<9) v=q=0; }
    else if(c=='.') q=1; else if(q<2&&c-'0'<10){ v=v*10+c-'0'; if(q) q=2; }
  }
  B8(0x20002a0c)=w>255?255:w; B8(0x20002a0d)=v/20;      /* speed in 0.1 knot, walking direction in steps of 2 degrees */
  p+=i; for(k=0;k<4;k++) if(p[k]-'0'>9u) return;
  B8(0x20002a0a)=p[0]*10+p[1]-528; B8(0x20002a0b)=p[2]*10+p[3]-528;
}
