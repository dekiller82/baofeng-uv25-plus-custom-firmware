#include "app.h"
#include "ui2.h"
/* sun compass: position of the sun from GPS position, time and date; angles in 2^32 per turn */
#define A(d) ((u32)((d)*11930464.711))
static const u32 AT[18]={536870912,316933406,167458907,85004756,42667331,21354465,10679838,5340245,2670163,1335087,667544,333772,166886,83443,41722,20861,10430,5215};
static u8 n,ask,nd,dg[4],was; 
typedef struct{int x,y;} V;
/* rotate (r,0) by angle a */
SEC V rot(int r,u32 a){
  V v; u32 i; int x,y,t; if(a+0x40000000>=0x80000000){ a+=0x80000000; r=-r; }
  x=r*311/2; y=0;
  for(i=0;i<18;i++){ t=x; if((int)a>=0){ x-=y>>i; y+=t>>i; a-=AT[i]; } else { x+=y>>i; y-=t>>i; a+=AT[i]; } }
  v.x=(x+128)>>8; v.y=(y+128)>>8; return v;
}
/* angle and length of (x,y) */
SEC u32 pol(int y,int x,int*len){
  u32 a=0,i; int t; if(x<0){ x=-x; y=-y; a=0x80000000; }
  for(i=0;i<18;i++){ t=x; if(y>0){ x+=y>>i; y-=t>>i; a+=AT[i]; } else { x-=y>>i; y+=t>>i; a-=AT[i]; } }
  if(len) *len=(x>>9)*311; return a;
}
#define Q 16384
SEC int mul(int a,int b){ return (a*b+Q/2)>>14; }
SEC u32 deg(u32 a){ return ((a>>16)*360+32768>>16)%360; }
/* position: degrees, minutes, tenths of seconds */
SEC int pos(const u8*p,u32 neg){ int t=p[1]*36000+p[2]*600+fw_get32(p+3); return p[0]==neg?-t:t; }
SEC u32 ang(int t){ u32 u=t<0?-t:t; u=u*331+(u*13>>5); return t<0?-u:u; }
static __attribute__((noinline,noclone)) void line_(int cx,int cy,u32 a,int r0,int r1,u32 w,u32 c){ int r; V v; for(r=r0;r<r1;r+=w+1>>1){ v=rot(r,a); fw_fill(cy-v.x-w/2,cx+v.y-w/2,w,w,c); } }
SEC u32 day(void){
  static const u16 M[12]={0,31,59,90,120,151,181,212,243,273,304,334}; u32 d=B8(0x20002a0a),m=B8(0x20002a0b);
  return d-1<31&&m-1<12?M[m-1]+d:0; }
/* bearing and height of the sun; days from 1 Jan 2027 (within about half a degree for any year) */
SEC u32 sun(u32 dd,u32 min,int lat,int lon,int*alt){
  u32 g,L,ra,h; V s,c,t; int sd,cd; u32 n1=9861+dd;   /* days since 1 Jan 2000 12:00, plus a half */
  #define LIN(a0,day,mn) (A(a0)+(n1-1)*(day)+(min+720)*(mn))
  g=LIN(357.529,11758669u,8166u); L=LIN(280.459,11759231u,8166u);
  s=rot(Q,g); c=rot(Q,2*g); L+=(u32)(s.y*1394)+(u32)(c.y*15);     /* 1.915 and 0.020 degrees */
  s=rot(Q,L); ra=pol(mul(15032,s.y)<<8,s.x<<8,0); sd=mul(6517,s.y);
  { V q; q.x=s.x; q.y=mul(15032,s.y); pol(q.y<<10,q.x<<10,&cd); cd>>=10; }
  h=A(280.46062)+(n1-1)*11759231u+(min+720)*2990782u+ang(lon)-ra;
  c=rot(cd,h); t=rot(Q,ang(lat));
  { int x=mul(c.x,t.y)-mul(sd,t.x),y=c.y,z=mul(t.y,sd)+mul(t.x,c.x),l; g=pol(y<<10,x<<10,&l)+0x80000000; *alt=(int)pol(z<<10,l,0)/11930465; }
  return g;
}
static const char NW[]="N\0 NE\0E\0 SE\0S\0 SW\0W\0 NW\0N\0";
SEC void val(u32 y,const char*k,u32 a,u32 c){ char b[16]; u32 d=deg(a); if(k) fl(y,190,60,k,0,DGR,0,0); fw_sprintf(b,"%d %s",d,NW+(d+22)/45*3); fl(y+16,190,126,b,1,c,0,0); }
SEC void msg(const char*a,const char*b){ if(was!=1){ fw_fill(50,0,320,190,0); was=1; } fl(100,8,304,a,1,YEL,0,0); fl(135,8,304,b,0,DGR,0,0); }
SEC u32 nofix(void){
  if(!B8(0x20000778)) msg("GPS is off","Turn it on in Settings"); else if(!POS[0]) msg("No GPS fix","Go outside and wait"); else return 0;
  return 1; }
SEC void date(void){
  char b[8]; u32 i; if(was!=2){ was=2; nd=0; fw_fill(50,0,320,190,0); t16(70,8,"The GPS didn't give a date. Type it once:",0,GREY); t16(150,8,"day and month, for example 0906 = 9 June",0,GREY); }
  for(i=0;i<4;i++) b[i+(i>1)]=i<nd?'0'+dg[i]:'_'; b[2]='-'; b[5]=0; t24(105,110,b,ACC);
}
/* storage of the base: free part of the settings flash, next slot each time */
#define BA 0xa300
SEC void base(u32 save){
  u32 a,i; u8 b[16];
  for(a=BA;a<0xb000;a+=16){
    fw_flash(a,b,16);
    if(b[0]==0xb5){ if(!save){ memcpy(S->b,b,16); S->bok=1; } continue; }
    if(!save) return;
    for(i=0;i<16&&b[i]==255;i++);
    if(i==16){ fw_prog(a,S->b,16); return; }
  }
}
/* bearing to the base; *m = distance in meters */
SEC u32 way(int lat,int lon,u32*m){
  int dx,dy,len; u32 r,brg; V v;
  dy=pos(S->b+1,'S')-lat; dx=pos(S->b+8,'W')-lon; if(dx>6480000)dx-=12960000; if(dx<-6480000)dx+=12960000;
  v=rot(Q,ang(lat)); dx=(dx>>7)*v.x/128+(((dx&127)*v.x)>>14); for(r=0;r<20&&dx<4000000&&dx>-4000000&&dy<4000000&&dy>-4000000;r++){dx*=2;dy*=2;}
  brg=pol(dx*32,dy*32,&len); len=(len>>5)+(1<<r>>1)>>r;     /* 3.087 m per unit */
  *m=len*3+len*87/1000; return brg;
}
SEC void turn(char*b,u32 i){ u32 r=deg(i); if(r<6||r>354) fw_sprintf(b,"Straight on"); else fw_sprintf(b,r<181?"Turn %d right":"Turn %d left",r<181?r:360-r); }
SEC void dial(u32 a){
  u32 i; V v; fw_fill(52,8,180,168,0);
  for(i=0;i<48;i++){ v=rot(76,i*89478485u); fw_fill(138-v.x,96+v.y,2,2,LINE); }
  v=rot(76,-a); cb=0; T(138-v.x-8,96+v.y-4,"N",0,WHT,320);
}
static u8 bm,kn; static u32 lh,li;
SEC void drawb(void){
  u32 m,h=0,i,mv,k; int lat; V v; char b[24]; if(nofix()) return;
  if(!S->bok){ msg("No base yet","Press 0 to save this spot"); return; }
  if(was!=3){ was=3; kn=0; fw_fill(50,0,320,190,0); fl(224,190,126,"0 = save here",0,DGR,0,0); }
  lat=pos(POS+3,'S'); i=way(lat,pos(POS+10,'W'),&m);
  mv=B8(0x20002a0c)>=12; if(mv) h=B8(0x20002a0d)*23860929u;      /* from 2 km/h the walking direction of the GPS is reliable */
  if(m<10000) fw_sprintf(b,"%d",m); else fw_sprintf(b,m<1000000?"%d.%d":"%d",m/1000,m/100%10);
  fl(54,190,126,b,2,WHT,0,0); fl(90,190,126,m<10000?"meters":"km",1,DGR,0,0);
  val(106,0,i,GRN);
  turn(b,i-h); fl(156,190,126,m<8?"You are here":mv?b:"Up = north",0,YEL,0,0); fl(174,190,126,mv?"Up = walking way":"Walk to get turns",0,DGR,0,0);
  h=i-h; k=h-lh+0x01ffffff; if(kn==1+mv&&k<0x03fffffe&&(i-li+0x01ffffff)<0x03fffffe) return;      /* less than 3 degrees different: don't redraw */
  kn=1+mv; lh=h; li=i; dial(i-h);
  line_(96,138,h,-52,18,12,GRN);
  v=rot(64,h); for(k=A(150);k<=A(210);k+=A(5)) line_(96+v.y,138-v.x,h+k,0,46,5,GRN);      /* punt */
}
SEC void draw(void){
  u32 a,i,brg=0,r; int alt,lat,lon; V v; char b[24]; 
  if(nofix()) return;
  if(!day()){ date(); return; }
  lat=pos(POS+3,'S'); lon=pos(POS+10,'W'); a=sun(day(),POS[0x15]*60+POS[0x16],lat,lon,&alt);
  if(alt<1){ msg("The sun is down","Use Back to base (hold 7)"); return; }
  if(was!=3){ was=3; fw_fill(50,0,320,190,0); t16(222,8,"Point the radio at the sun",0,GREY); }
  dial(a);
  fw_fill(60,91,12,12,YEL); fw_fill(57,95,4,18,YEL); fw_fill(64,87,20,4,YEL);
  val(56,"Sun",a,YEL);
  if(S->bok){
    brg=way(lat,lon,&r);
    i=brg-a; line_(96,138,i,6,52,4,GRN); v=rot(58,i); fw_fill(138-v.x-5,96+v.y-5,10,10,GRN);
    val(106,"Base",brg,GRN); if(r<10000) fw_sprintf(b,"%d m",r); else fw_sprintf(b,"%d km",r/1000); fl(156,190,126,b,1,WHT,0,0);
    turn(b,i); fl(192,190,126,b,0,WHT,0,0);
  } else { fl(110,190,126,"No base yet",0,DGR,0,0); line_(96,138,-a,6,52,4,ACC); }
}
SEC u32 key(u32*ev){
  if(was==2&&ev[1]==0x10){
    dg[nd++]=ev[0]-'0'; if(nd==4){ B8(0x20002a0a)=dg[0]*10+dg[1]; B8(0x20002a0b)=dg[2]*10+dg[3]; if(!day()){ fw_beep(7); nd=0; date(); } else { fw_beep(4); draw(); } } else date();
    return 1; }
  return 0;
}
ENTRY u32 entry(u32 e,u32 a){
  u32*ev=(u32*)a;
  if(!e){ bm=a==31; title(bm?"Back to base":"Sun compass"); was=0; if(!S->bok) base(0); bm?drawb():draw(); }
  else if(e==1){ if(++n>=(bm?100:200)){ n=0; if(bm) drawb(); else if(was!=2) draw(); } }
  else if(e==2){
    if(!bm) return key(ev);
    if(ev[1]!=0x10||ev[0]!='0') return 0;
    if(!POS[0]||!B8(0x20000778)){ fw_beep(7); return 1; }
    S->b[0]=0xb5; memcpy(S->b+1,POS+3,14); S->b[15]=0; S->bok=1; base(1); fw_beep(4); drawb(); return 1;
  }
  return 1;
}
