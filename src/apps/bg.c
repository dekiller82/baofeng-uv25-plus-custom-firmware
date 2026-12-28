#include "app.h"
#define BGMOD
#include "ui2.h"
#define APP 0x20003400
typedef u32 (*Ov)(u32,u32);
static u32 seq,lf,lt; static u16 idx,boot; static u8 id,rdy,busy,pend,in;
SEC u32 openapp(u32 a); SEC void lognote(void); SEC u32 ui(u32 e,u32 a);
extern void as_RD(void);
SEC u32 run(u32 e,u32 a){
  u32 r; if(in!=id) return e!=2;
  busy++; r=((Ov)(APP+17))(e,a); busy--;
  if(pend&&!busy){ pend=0; S->z2=3; as_RD(); }
  if(r>1&&!busy){ ((Ov)(APP+17))(4,0); if(!openapp(r)){ fw_beep(7); openapp(13); } }   /* an app or the menu asks for another module */
  return r;
}
ENTRY u32 entry(u32 e,u32 a){
  u32*ev=(u32*)a;
  if(!e) return openapp(a);
  if(e==3){ lognote(); return 0; }
  if(e>4) return ui(e,a);
  return run(e,a);
}
/* a = block in the external flash: 2..8 apps, 13 menu, 14 save channel, 15 sun compass; +16 = second part in that block; the log (7) is in block 2, block 7 is P2000 (23) */
SEC u32 openapp(u32 a){
  in=0; if(!image(0x170000+((a==7?2:a&15)+(a>>5)*26)*0x1000,APP,4096)) return 0; in=a;
  fw_wake(); fw_grn(0); RXS=0; fw_amp(6);
  if(S->gon){ S->gon=S->gh=S->gi=0; fw_wr(0x7e,S->gsave); fw_wr(0x13,GT[0]); }
  S->app=4; S->cnt=S->bit=S->row=0; id=a; run(0,a); return 1;
}
/* signal log: ring of 1024 slots, one erase block per 128 */
SEC void lognote(void){
  Ent e; u32 i,h; Log*g=S->g;
  if(!rdy){
    rdy=1; idx=NLOG-1;
    for(i=0;i<NLOG;i++){ fw_flash(LOGF+32*i,&e,16); if(e.r.seq!=~0u&&e.r.seq>=seq){ seq=e.r.seq; idx=i; boot=e.r.boot; } }
    boot++;
  }
  if(g[0].f==lf&&g[0].t-lt<30000) return;       /* same station within 5 min */
  lf=g[0].f; lt=g[0].t;
  idx=(idx+1)%NLOG;
  if(!(idx&127)) fw_erase(LOGF+32*idx);
  fw_flash(LOGF+32*idx,&e,32);
  for(i=0;i<8;i++) if(e.w[i]!=~0u){ idx=((idx|127)+1)%NLOG; fw_erase(LOGF+32*idx); break; }
  for(i=0;i<8;i++) e.w[i]=0;
  e.r.seq=++seq; e.r.f=g->f; e.r.min=g->t/6000; e.r.boot=boot; memcpy(e.r.n,g->n,12);
  h=POS[0x15]+B8(0x20000783)+12; e.r.hh=255;
  if(POS[0]&&B8(0x20000778)&&POS[0x15]<24){ e.r.hh=h%24; e.r.mm=POS[0x16]; }
  fw_prog(LOGF+32*idx,&e,32);
}

/* ---- screens ---- */
static u16 cb; static u8 fok,tg;
/* 1 = red for the night, 2 = dark on white for sunlight */
SEC u32 th(u32 c){
  u32 k=B8(THM),r=c>>11,g=c>>6&31,b=c&31,x,n;
  if(k==1) return (3*r+4*g+b)>>3<<11;
  if(!k) return c;
  x=r>g?r:g; if(b>x)x=b; n=r<g?r:g; if(b<n)n=b; c=62-(x-n); x=31-x-n;
  return (r+x)*c/62<<11|(g+x)*c/62<<6|(b+x)*c/62;
}
/* text in the 2-bit font; returns the width, draws when y<240 */
SEC u32 T(u32 y,u32 x,const char*s,u32 f,u32 fg,u32 lim){
  u8 h[4],b[240]; u16 c[4],o; u32 i,n,w,k,ch,first,t,e,x0=x;
  fw_flash(FNT+4+4*f,h,4); o=h[0]|h[1]<<8; ch=h[2]; first=h[3]; { u32 z=th(cb); fg=th(fg);
  for(i=0;i<4;i++){ k=3-i; c[i]=(((fg>>11)*i+(z>>11)*k)/3)<<11|(((fg>>5&63)*i+(z>>5&63)*k)/3)<<5|((fg&31)*i+(z&31)*k)/3; } }
  for(;*s;s++){
    fw_flash(FNT+o+4*((u8)*s-first),h,4); w=h[2]; if(x+w>lim) break;
    if(y<240){
      t=(h[3]&15)*w; e=(ch-(h[3]>>4))*w; fw_flash(FNT+(h[0]|h[1]<<8),b,(e-t+3)>>2);
      fw_win(x,x+w,y,y+ch); fw_l1(); fw_l2();
      for(i=0,n=ch*w;i<n;i++) fw_px(c[i<t||i>=e?0:b[(i-t)>>2]>>((i-t&3)*2)&3]);
      fw_l3();
    }
    x+=w-tg;
  }
  return x-x0;
}
static const u8 HT[3]={16,25,35};
SEC void fld(u32 y,u32 x,u32 w,const char*s,u32 f,u32 fg,u32 right){
  u32 e=x+w,n;
  if(right){ n=T(999,x,s,f,0,e); fw_fill(y,x,w-n,HT[f],cb); T(y,e-n,s,f,fg,e); }
  else { n=T(y,x,s,f,fg,e); fw_fill(y,x+n,w-n,HT[f],cb); }
}
/* text of the stock screens in the new font, within the same space; 0 = use the old letters */
SEC u32 old(u32*v){
  const u8*s=(u8*)v[2]; u32 n=0,w,f=v[3]!=16,k=f?13:8,x=v[1];
  if(v[3]!=16&&v[3]!=25) return 0;
  for(;s[n];n++) if(s[n]<32||s[n]>126||s[n]==39) return 0;      /* ' = GPS position: the degree sign is drawn separately at a fixed place */
  k*=n; tg=0; w=T(999,0,(char*)s,f,0,2000); if(w>k+4){ w-=n; tg=1; }                /* up to 4 pixels wider is fine, otherwise 1 pixel closer together */
  if(w<=k+4){ cb=v[5]; w=T(v[0],x,(char*)s,f,v[6],320); if(w>k) k=w; if(x+k>320) k=320-x; if(k>w) fw_fill(v[0],x+w,k-w,f?25:16,cb); w=k; } else w=0;
  tg=0; return w;
}
SEC u32 ui(u32 e,u32 a){
  if(e==22) return (a||!S->app)&&image(0x18bc00,0x20004e00,1024)?((Ov)0x20004e11)(a,a):0;      /* record the route (Spots and route) */
  if(e==19) return th(a);
  if(!fok){ u32 m; fw_flash(FNT,&m,4); if(m!=*(u32*)0x20002c00) return 0; fok=1; }
  if(e==20) return 1;
  if(e==18) return old((u32*)a);
  if(e==13||e==14){ Fld*q=(Fld*)a; cb=q->bg; if(e==14) return T(q->y,q->x,q->s,q->f,q->fg,q->w); fld(q->y,q->x,q->w,q->s,q->f,q->fg,q->right); return 1; }
  if(e==9){ cb=0; fld(9,40,42,(char*)a,0,WHT,0); return 1; }
  if(busy){ pend=1; return 1; }                 /* an app is still on the stack: draw later */
  if(in!=9){ in=0; if(!image(SCRF,APP,4096)) return 0; in=9; }
  return ((Ov)(APP+17))(e,a);
}
