/* UV-25 Plus: apps that run in RAM, loaded from the external flash */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned u32;
#define B8(a) (*(volatile u8*)(a))
#define ACT B8(0x20000676)
#define F0 B8(0x200005f0)
#define F1 B8(0x200005f1)
#define RXS B8(0x20000616)
#define MODE B8(0x20000024)
#define POS ((u8*)0x200027d0)
#define REC(s) ((u8*)0x20000788+30*(s))
#define ACC 0x07ff
#define GREY 0xad75
#define YEL 0xffe0
#define GRN 0x07e0
#define RED 0xf986
#define WHT 0xffff
#define APPF 0x172000
#define LOGF 0x180000
#define CFGF 0x188000
#define NLOG 1024
#define THM 0x20002a08
#define THF 0x189000
#define SAVE 14   /* the app asks to save S->f as a channel */
extern void fw_fill(u32 y,u32 x,u32 w,u32 h,u32 c);
extern int fw_sprintf(char*d,const char*f,...);
extern u32 fw_get32(const void*p); extern void fw_put32(u32 v,void*p);
extern void fw_flash(u32 a,void*d,u32 n),fw_prog(u32 a,const void*d,u32 n),fw_erase(u32 a);
extern void fw_wake(void),fw_light(void),fw_vfo1(void),fw_vfo2(void),fw_mode(void),fw_area(u32 m);
extern u32 fw_rssi(void),fw_band(u32 f),fw_rd(u32 r); extern void fw_wr(u32 r,u32 v),fw_tune(u32 f),fw_rxon(u32 v),fw_path(u32 b,u32 on);
extern void fw_us(u32 n),fw_ms(u32 n),fw_amp(u32 v),fw_grn(u32 v),fw_beep(u32 v),fw_af(u32 v);
extern void fw_tone(u32 n),fw_tonon(u32 v),fw_tonoff(void);
extern u32 t16(u32 y,u32 x,const char*s,u32 bg,u32 fg),t24(u32 y,u32 x,const char*s,u32 fg);
extern void title(const char*s),quit(void),meter(u32 y,u32 n,const char*s,u32 tx),clean(char*d,const u8*p,u32 n);
extern u32 image(u32 a,u32 d,u32 max);
extern const u16 GT[10];
extern void *memcpy(void*,const void*,u32);
typedef struct{u32 f,t; char n[12];} Log;
typedef struct{u8 app,was,cnt,last,vfo[2],step,row,x,pk,pkx,bit,live,p1,p2,p3;u32 mid,t;Log g[7]; u8 gi,gh,gon,path,n,bok,z1,z2; u16 gsave,brg; u32 f; u8 b[16];} St;
#define S ((St*)0x20002b00)
typedef struct{u32 seq,f,min; u16 boot; u8 hh,mm; char n[12];} Rec;   /* 32 bytes with padding */
typedef union{Rec r; u8 b[32]; u32 w[8];} Ent;
#define SEC static __attribute__((noinline,unused))
#define ENTRY __attribute__((section(".entry"),used))
static u8 pth;
/* receiver on f (10 Hz units): right input, AM on the airband */
SEC void rxset(u32 f){
  u8 p=f>=30000000;
  MODE=f-10800000<2800000?6:7;
  fw_rxon(0); if(p+1!=pth){ pth=p+1; fw_path(0,0); fw_path(p,1); }
  fw_tune(f); fw_rxon(1);
}
SEC void aud(u32 on){ fw_af(on); fw_amp(on?5:6); fw_grn(on); }
SEC u32 thr(void){ u32 t=fw_rd(0x78)>>8; return t<56?56:t; }
SEC u32 sq(void){ return B8(0x20000748)?fw_rd(0x0c)>>1&1:fw_rssi()>=60; }
SEC void fs(char*b,u32 f){ fw_sprintf(b,"%d.%05d",f/100000,f%100000); }
SEC void hint(u32 y,u32 x,const char*k,const char*s){ t16(y,x,k,0,ACC); t16(y,x+(x>9?38:62),s,0,GREY); }
SEC void db(char*b,u32 r){ r/=2; fw_sprintf(b,"-%03d",r>160?0:160-r); }
SEC void bar(u32 y,u32 r){ char b[8]; db(b,r); r=r<40?0:(r-40)/6; meter(y,r>26?26:r,b,0); }
SEC u32 save(u32 f){ if(!fw_band(f)){ fw_beep(0); return 1; } S->f=f; return SAVE; }
/* send the frequency to the VFO and return to the main screen */
SEC u32 go(u32 f){
  if(!fw_band(f)){ fw_beep(0); return 1; }
  if(B8(0x2000067d)) fw_mode();
  fw_put32(f,(void*)0x2000060d); fw_vfo1(); fw_vfo2(); quit(); fw_beep(4); return 1;
}
