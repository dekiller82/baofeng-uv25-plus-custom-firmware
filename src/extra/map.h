#ifndef GEDAAN
#include "../apps/app.h"
#include "../apps/ui2.h"
#endif
/* 1 unit = 10 m, x to the east, y to the south, from 53.72 N 3.2 E */
#define TRK 0x1f0000
#define NTRK 4096
#define WPF 0x1f8000
#define BUFA 0x20004400
#define BUFB 0x20004e00
typedef struct{ u32 mg; int cx,cy; u8 z,fol,on,go; int tx,ty; u16 hd,bi; int lx,ly; char nm[13]; u8 sp; } Pv;      /* 52 bytes */
#define P ((Pv*)0x20002ac0)
#define PMG 0x504d5655
typedef struct{ u32 st; int x,y; char n[16]; u32 r; } Wp;      /* st: ffffffff empty, 5a5a5a5a in use, 0 deleted */
#define LIVE 0x5a5a5a5a
typedef struct{ u32 a,b; } Tp;      /* a = x (24 bits) + type<<24: 1 start 2 point 3 end; b = y */
#define TX(t) ((int)((t).a<<8)>>8)
#define TY(t) ((int)((t).b<<8)>>8)
#define TK(t) ((t).a>>24)
SEC int gd(const u8*p,u32 neg){ int t=p[1]*36000+p[2]*600+fw_get32(p+3); return p[0]==neg?-t:t; }
SEC void conv(const u8*p,int*xy){ xy[1]=(1933920-gd(p,'S'))*316>>10; xy[0]=(gd(p+7,'W')-115200)*194>>10; }
/* 0 = position known, 1 = GPS off, 2 = no position yet */
SEC u32 here(int*xy){ if(!B8(0x20000778)) return 1; if(!POS[0]) return 2; conv(POS+3,xy); return 0; }
SEC void tp(u32 i,Tp*t){ fw_flash(TRK+8*(i&NTRK-1),t,8); }
/* prepare memory after switching on: find the end of the route */
SEC void prep(void){
  u32 i,k,pr=0; Tp t[32]; if(P->mg==PMG) return;
  for(i=0;i<sizeof(Pv);i++) ((u8*)P)[i]=0;
  P->mg=PMG; P->cx=13900; P->cy=16500; P->z=2; P->fol=1;
  tp(NTRK-1,t); pr=t[0].a!=~0u;
  for(i=0;i<NTRK;i++){ if(!(i&31)) fw_flash(TRK+8*i,t,256); k=t[i&31].a!=~0u; if(!k&&(pr||!i)){ P->hd=i; if(pr) break; } pr=k; }
  tp(P->hd-1,t); P->on=t[0].a!=~0u&&TK(t[0])!=3; P->lx=TX(t[0]); P->ly=TY(t[0]);
}
SEC int iabs(int a){ return a<0?-a:a; }
/* distance in units and bearing in degrees; x corrected for the latitude */
#define KXV (*(volatile u32*)(BUFA+256))      /* latitude factor, left here for the spots menu */
#ifndef SPOTS
/* width of a unit at y, 4096 = as in the Netherlands: cos(latitude)/0.6127 */
SEC u32 kx(int y){ u32 u=iabs(596800-y)/1389; u*=u; return ((2073600-4*u<<6)/(2073600+u>>6))*6685>>12; }
#else
#define kx(y) KXV
#endif
SEC u32 vec(int dx,int dy,int y,u32*brg){
  u32 a,b,s=0,r,k,m; if(dx>1227656) dx-=2455312; if(dx<-1227656) dx+=2455312; k=kx(y); dx=iabs(dx)<200000?dx*(int)k>>12:(dx>>6)*(int)k>>6;
  a=iabs(dx); b=iabs(dy); while(a>40000||b>40000){ a>>=1; b>>=1; s++; }
  if(brg){ u32 h=a>b?a:b,l=a>b?b:a,t=h?l*1024/h:0,d; d=(t*(46080+(1024-t)*(14336+(t*39>>3)>>4)/64)>>10)+512>>10; if(a>b) d=90-d; if(dy>0) d=180-d; if(dx<0) d=360-d; *brg=d%360; }
  m=a*a+b*b; for(r=0,k=1u<<15;k;k>>=1) if((r|k)*(r|k)<=m) r|=k;
  return r<<s;
}
static const char NW[]="N\0 NE\0E\0 SE\0S\0 SW\0W\0 NW\0N\0";
SEC void dst(char*b,u32 u){ if(u<100) fw_sprintf(b,"%d m",u*10); else { u+=u<10000?5:50; fw_sprintf(b,u<10005?"%d.%d km":"%d km",u/100,u/10%10); } }
/* saved spots: two erase blocks in turn, the highest number counts */
SEC u32 wsec(u32*seq){ u32 h[2],i,r=0,s=0; for(i=0;i<2;i++){ fw_flash(WPF+4096*i,h,8); if(h[0]==PMG&&h[1]!=~0u&&h[1]>=s){ s=h[1]; r=WPF+4096*i; } } if(seq) *seq=s; return r; }
/* base from "Back to base" (the last slot counts) */
SEC u32 base(int*xy){ u32 a,ok=0; u8 b[16]; for(a=0xa300;a<0xb000;a+=16){ fw_flash(a,b,16); if(b[0]!=0xb5) break; conv(b+1,xy); ok=1; } return ok; }
