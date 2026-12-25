/* shared by the background module and the screens: field in the smooth font */
#define FNT 0x17a000
#define SCRF 0x179000
#define CARD 0x10e5
#define CRD2 0x0862
#define LINE 0x2146
#define DGR 0x8c71
#define SIL 0xc638
#define SEL 0x0a53
typedef struct{u16 y,x,w; const char*s; u16 fg,bg; u8 f,right;} Fld;
extern void fw_win(u32 x0,u32 x1,u32 y0,u32 y1),fw_l1(void),fw_l2(void),fw_px(u32 c),fw_l3(void);
extern u32 as_bank(u32 z,u32 slot),top(u32 a,u32 slot);
#ifndef BGMOD
typedef u32 (*Ov)(u32,u32);
static u16 cb;
SEC u32 mod(u32 e,u32 y,u32 x,u32 w,const char*s,u32 f,u32 fg,u32 right){
  Fld q; q.y=y;q.x=x;q.w=w;q.s=s;q.f=f;q.fg=fg;q.bg=cb;q.right=right; return ((Ov)(0x20002c00+17))(e,(u32)&q); }
#define fld(y,x,w,s,f,fg,r) mod(13,y,x,w,s,f,fg,r)
#define T(y,x,s,f,fg,lim) mod(14,y,x,lim,s,f,fg,0)
SEC void round_(u32 y,u32 x,u32 w,u32 h,u32 c){ fw_fill(y+1,x,w,h-2,c); fw_fill(y,x+1,w-2,1,c); fw_fill(y+h-1,x+1,w-2,1,c); }
#define fl(y,x,w,s,f,fg,bg,r) (cb=bg,fld(y,x,w,s,f,fg,r))
#endif
