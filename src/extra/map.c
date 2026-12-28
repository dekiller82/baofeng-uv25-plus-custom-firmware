#include "map.h"
#include "cab.h"
#define BW 80
#define BH 28
#define X2 __attribute__((noinline,section(".x2")))
#define NB ((u8*)BUFB)             /* 28 rows of 40 bytes, 4 bits per pixel */
#define RB ((u8*)(BUFB+1120))      /* 512 bytes of a tile */
typedef struct{u8 q,r,tx,ty; u32 at;} Lv;
static Lv lv[3]; static int ox,oy,bx0,by0; static u32 tmr,tot,mp; static int kk; static u8 bad,nl,held; static u16 pal[16]; static struct{short x,y,w;} lb[20];
static const u16 C[16]={0x0861,0x0a72,0x1c5a,0x7b0d,0xbdd7,0xe60b,0xfd00,0xfa86,0xb11a,GRN,ACC,YEL,WHT,0,0,0};
static const u8 KM[9]={1,1,2,5,10,20,50,100,200},MR[9]={5,5,5,4,4,3,2,2,1};
/* position to pixel */
X2 int sx(int x){ x-=P->cx; if(iabs(x)>250000) return 9999; return ((x*kk>>12)>>P->z)+160; }
X2 int sy(int y){ return (y-P->cy>>P->z)+84; }
X2 void dot(int x,int y,u32 w,u32 c){ int i,j; for(j=y;j<y+(int)w;j++) for(i=x;i<x+(int)w;i++) if((u32)i<BW&&(u32)j<BH){ u8*p=NB+j*40+(i>>1); *p=i&1?*p&15|c<<4:*p&240|c; } }
X2 void line(int x0,int y0,int x1,int y1,u32 w,u32 c){
  int dx=iabs(x1-x0),dy=iabs(y1-y0),n=dx>dy?dx:dy,sx,sy,x,y;
  if((x0<-2&&x1<-2)||(y0<-2&&y1<-2)||(x0>BW&&x1>BW)||(y0>BH&&y1>BH)) return;
  if(!n){ dot(x0,y0,w,c); return; }
  if(n>30000) return;
  sx=(x1-x0)*65536/n; sy=(y1-y0)*65536/n; x=(x0<<16)+32768; y=(y0<<16)+32768;
  for(;n>=0;n--,x+=sx,y+=sy) if((u32)(x+131072)<(BW+2)<<16&&(u32)(y+131072)<(BH+2)<<16) dot(x>>16,y>>16,w,c);
}
/* areas: every edge flips the pixel, then it carries on to the right */
X2 void edge(int x0,int y0,int x1,int y1){
  int k,x,y; if(y0==y1) return; if(y0>y1){ k=y0;y0=y1;y1=k; k=x0;x0=x1;x1=k; }
  if(y1<=0||y0>=BH) return;
  k=(x1-x0)*65536/(y1-y0); x=(x0<<16)+32768; if(y0<0){ x+=k*-y0; y0=0; } if(y1>BH) y1=BH;
  for(y=y0;y<y1;y++,x+=k){ int i=x>>16; if(i<0) i=0; if(i<BW) NB[y*40+(i>>1)]^=i&1?16:1; }
}
X2 void fillw(void){ u32 y,x,c; for(y=0;y<BH;y++){ u8*p=NB+40*y; for(c=x=0;x<40;x++){ u32 v=p[x]; c^=v&1; v=c|(c^v>>4)<<4; c=v>>4; p[x]=v; } } }
SEC Lv*lvl(void){ return lv+(P->z<4?0:P->z<6?1:2); }
/* start of a tile in flash; 0 empty, 1 all water */
X2 u32 tile(Lv*l,int X,int Y){ u16 o; if((u32)X>=l->tx||(u32)Y>=l->ty) return 0; fw_flash(mp+l->at+2*(Y*l->tx+X),&o,2); return o==65535?1:o?mp+8*o:0; }
X2 void tl(Lv*l,int X,int Y,u32 pass){
  u32 a=tile(l,X,Y),t,n,i,z=P->z,w,o=0,L; int x,y,u=0,v=0; u8*p; if(!a||(a==1&&pass)) return;
  X=X*255; Y=Y*255;
  if(a==1){ RB[0]=1; RB[1]=5; for(i=0;i<11;i++) RB[2+i]=0xb4>>i&1?255:0; } else fw_flash(a,RB,512);
  for(;;o+=L){
    p=RB+o; t=p[0]; n=p[1]; L=o>507?999:!t?0:t==9?5+p[4]:2+2*n;
    if(o+L>512){ a+=o; fw_flash(a,RB,512); o=L=0; continue; }
    if(!t||(!pass&&t>1&&t<9)) return;
    if(t==9||(t==1)==!!pass||(z>2&&t==4)) continue;
    w=t==7?z<3?3:2:t==6||t==5?z<2?2:1:1;
    for(i=0;i<n;i++){ p+=2; x=((X+p[0])*l->q>>z)-bx0; y=((Y+p[1])*l->q>>z)-by0; if(i){ if(t==1) edge(u,v,x,y); else line(u,v,x,y,w,t); } u=x; v=y; }
  }
}
X2 void span(Lv*l,int x0,int y0,int w,int h,int*r){ int s=255*l->q,z=P->z; r[0]=(x0<<z)/s; r[1]=(((x0+w)<<z)-1)/s; r[2]=(y0<<z)/s; r[3]=(((y0+h)<<z)-1)/s; }
X2 void trk(void){
  u32 i,n=P->hd,s,k=0; Tp t; int u=0,v=0,x,y;
  for(i=n-tot;i!=n;){ tp(i,&t); x=sx(TX(t))+ox-bx0; y=sy(TY(t))+oy-by0; if(k) line(u,v,x,y,2,9); else k=1; u=x; v=y; s=1+tot/300; if(n-i<=s&&i!=n-1) i=n-1; else i=n-i<=s?n:i+s; }
}
X2 void block(u32 i,u32 j){
  Lv*l=lvl(); int r[4],X,Y; u32 k,y;
  bx0=ox+BW*i; by0=oy+BH*j; for(k=0;k<1120;k+=4) *(u32*)(NB+k)=0;
  span(l,bx0,by0,BW,BH,r);
  if(mp) for(k=0;k<2;k++){ for(Y=r[2];Y<=r[3];Y++) for(X=r[0];X<=r[1];X++) tl(l,X,Y,k); if(!k) fillw(); }
  if(tot) trk();
  fw_win(i*BW,i*BW+BW,50+j*BH,50+j*BH+BH); fw_l1(); fw_l2(); for(k=0;k<1120;k++){ fw_px(pal[NB[k]&15]); fw_px(pal[NB[k]>>4]); } fw_l3();
}
SEC void mark(int x,int y,const char*s,u32 c,u32 must){
  int w,i,X; x=sx(x); y=sy(y); if((u32)(x-4)>312||(u32)(y-4)>160) return;
  w=T(999,0,s,0,0,320)+2; X=x+6; if(X+w>320) X=x-6-w; y-=8; if(y<0)y=0; if(y>152)y=152;
  if(!must) for(i=0;i<nl;i++) if(X<lb[i].x+lb[i].w&&lb[i].x-10<X+w&&y<lb[i].y+16&&lb[i].y<y+16) return;
  if(nl<20&&s[0]){ lb[nl].x=X; lb[nl].y=y; lb[nl++].w=w; cb=0; T(y+50,X+1,s,0,c==WHT?SIL:c,320); }
  i=c==WHT?1:3; fw_fill(y+58-i-1,x-i-1,2*i+3,2*i+3,0); fw_fill(y+58-i,x-i,2*i+1,2*i+1,c);
}
SEC void labels(void){
  Lv*l=lvl(); int r[4],X,Y; u32 k,a,i; u8 b[30]; u32 w; Wp q; int p[2];
  if(P->go==1) mark(P->tx,P->ty,P->nm,YEL,1);
  w=wsec(0); if(w) for(i=1;i<128;i++){ fw_flash(w+32*i,&q,32); if(q.st==~0u) break; if(q.st==LIVE&&!(P->go==1&&q.x==P->tx&&q.y==P->ty)) mark(q.x,q.y,q.n,GRN,0); }
  if(base(p)) mark(p[0],p[1],"Base",GRN,0);
  if(!mp) return;
  span(l,ox,oy,320,168,r);
  for(k=1;k<=MR[P->z];k++) for(Y=r[2];Y<=r[3];Y++) for(X=r[0];X<=r[1];X++){
    a=tile(l,X,Y); if(a<2) continue;
    for(;;){ fw_flash(a,b,29); if(b[0]!=9) break; i=b[4]; if(i>24) break; b[5+i]=0; if(b[1]==k) mark((X*255+b[2])*l->q,(Y*255+b[3])*l->q,(char*)b+5,WHT,0); a+=5+i; }
  }
}
SEC void me(void){ int p[2]; if(!here(p)){ int x=sx(p[0]),y=sy(p[1]); if((u32)(x-6)<308&&(u32)(y-6)<156){ fw_fill(y+44,x-6,13,13,0); fw_fill(y+45,x-5,11,11,WHT); fw_fill(y+47,x-3,7,7,0x025f); } } }
/* bottom line: where to go, or where the middle is */
X2 void info(void){
  char b[48],d[16]; int p[2],x,y; u32 e=here(p),u,g,c=WHT; Tp t; char*s="";
  if(e){ fl(221,6,308,e==1?"GPS is off. Turn it on in Settings":"No GPS fix. Go outside and wait",0,YEL,0,0); return; }
  x=P->cx; y=P->cy;
  if(P->go==1){ x=P->tx; y=P->ty; s=P->nm; c=YEL; }
  if(P->go==2){      /* route back: nearest point, then two points further back */
    u32 i,n,best=~0u,bi=P->bi,f=P->hd-tot,sum=0; int lx,ly;
    for(i=0;i<40;i++){ n=P->bi+8-i-f; if(n>=tot) continue; tp(f+n,&t); u=vec(TX(t)-p[0],TY(t)-p[1],p[1],0); if(u<best){ best=u; bi=f+n; } }
    P->bi=bi; n=bi-f; n=n<2?0:n-2; tp(f+n,&t); lx=x=TX(t); ly=y=TY(t);
    for(i=n;i--;){ tp(f+i,&t); sum+=vec(TX(t)-lx,TY(t)-ly,ly,0); lx=TX(t); ly=TY(t); }
    u=vec(x-p[0],y-p[1],p[1],&g); dst(d,sum+u); fw_sprintf(b,"Back %s  Go %d %s",d,g,NW+(g+22)/45*3); c=GRN; if(sum+u<4) fw_sprintf(b,"You are back at the start");
  } else {
    if(!P->go&&P->fol){ fl(221,6,200,P->on?"Recording route":"",0,GRN,0,0); fl(221,206,108,"OK = menu",0,DGR,0,1); return; }
    u=vec(x-p[0],y-p[1],p[1],&g); dst(d,u); if(u<3&&P->go) fw_sprintf(b,"%s  You are here",s); else fw_sprintf(b,"%s  %s  %d %s",P->go?s:"Cross",d,g,NW+(g+22)/45*3);
  }
  fl(221,6,212,b,0,c,0,0); b[0]=0;
  if(P->go&&B8(0x20002a0c)>=12){ g=(g+360-2*B8(0x20002a0d))%360; if(g<12||g>348) fw_sprintf(b,"Straight on"); else fw_sprintf(b,g<181?"Right %d":"Left %d",g<181?g:360-g); }
  fl(221,220,94,b,0,WHT,0,1);
}
static int mx,my;
SEC void draw(void){
  u32 i,j,k=0,z=P->z; char b[12]; int p[2]; Tp t;
  if(P->fol&&!here(p)){ P->cx=p[0]; P->cy=p[1]; }
  kk=mp?4096:kx(P->cy); ox=(P->cx>>z)-160; oy=(P->cy>>z)-84; nl=0; tmr=0;
  for(tot=0,i=P->hd;tot<NTRK-1;){ tp(--i,&t); if(t.a==~0u) break; if(TK(t)==3&&tot) break; tot++; if(TK(t)==1) break; }      /* last route */
  j=100*KM[z]>>z; fw_fill(30,150,170,20,0x0a2c); fw_sprintf(b,"%d km",KM[z]); fl(31,150,160-j,b,0,WHT,0x0a2c,1); fw_fill(41,314-j,j,2,WHT); fw_fill(37,314-j,2,6,WHT); fw_fill(37,312,2,6,WHT);
  for(j=0;j<6;j++) for(i=0;i<4;i++) block(i,j);
  labels(); me(); if(!P->fol){ fw_fill(133,153,15,2,WHT); fw_fill(127,159,2,15,WHT); }
  if(!here(p)){ mx=p[0]; my=p[1]; }
  info();
}
/* look for a map (not part of the release); without one, spots and route just work */
SEC void open(void){ u32 h[13],i; mp=data(47); if(mp<2) mp=0; else { fw_flash(mp,h,52); memcpy(lv,h+7,24); } for(i=0;!mp&&i<3;i++) lv[i].q=1; }
ENTRY u32 entry(u32 e,u32 a){
  u32*ev=(u32*)a,c,d,s; int p[2];
  if(!e){ prep(); title("Spots and route"); open(); bad=!image(0x190000,BUFA,2560); if(bad) return 1; title("Spots and route"); for(d=0;d<16;d++) pal[d]=((u32(*)(u32,u32))(0x20002c00+17))(19,C[d]); draw(); return 1; }
  if(bad) return e!=2;
  if(e==1){
    if(++tmr%100) return 1;
    if(!here(p)&&tmr>=300){ s=3<<P->z; if(iabs(p[0]-mx)>=s||iabs(p[1]-my)>=s){ draw(); return 1; } }
    if(!(tmr%200)) info(); if(!(tmr%1000)) ((u32(*)(u32,u32))(0x20002c00+17))(22,4);
    return 1; }
  if(e!=2) return 1;
  c=ev[1]; d=ev[0]-'0'; s=P->z;
  if(c==0x11) { KXV=kx(P->cy); return 35; }
  if(c==0x10){
    if(d==1){ P->sp=1; { KXV=kx(P->cy); return 35; } }
    if(d==5) P->fol=1;
    else if(d==2||d==8){ P->fol=0; P->cy+=d==2?-(60<<s):60<<s; }
    else if(d==4||d==6){ P->fol=0; P->cx+=d==4?-(80<<s):80<<s; }
    else return 1;
    draw(); return 1; }
  if(c-0x13<4||c==0x17||c==0x18){ d=c<0x15||c==0x17; if(d?!s:s==8){ fw_beep(7); return 1; } P->z=d?s-1:s+1; draw(); return 1; }
  return 0;
}
