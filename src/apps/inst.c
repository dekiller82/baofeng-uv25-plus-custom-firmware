/* installer: writes the apps to the empty part of the external flash (0x170000-0x188fff) */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned u32;
extern void fw_fill(u32 y,u32 x,u32 w,u32 h,u32 c); extern u32 fw_text(u32 y,u32 x,const char*s,u32 h,u32 bg,u32 fg,u32 sp);
extern void fw_flash(u32 a,void*d,u32 n),fw_prog(u32 a,const void*d,u32 n),fw_erase(u32 a),fw_bl(u32 v),fw_ms(u32 n),fw_us(u32 n);
extern u32 fw_spi(u32 v),fw_gin(u32 p,u32 b); extern void fw_gset(u32 p,u32 b),fw_gclr(u32 p,u32 b);
typedef struct{const u8*s; u16 n,off;} Ch; typedef struct{u8 first,cnt;} Sl;
extern const Ch CH[]; extern const Sl SL[12];
#define SEC static __attribute__((noinline))
#define BASE 0x170000
static const char MARK[17]="UV25PLUS-APPS-01";
SEC void ln(u32 i,const char*s,u32 c){ fw_text(58+24*i,8,s,16,0,c,0); }
SEC void off(void){ if(fw_gin(0x48000800,1)){ fw_ms(50); if(fw_gin(0x48000800,1)) fw_gclr(0x48000800,0x8000); } }
SEC void stop(const char*s,u32 c){ fw_text(206,8,s,25,0,c,0); for(;;){ off(); fw_ms(20); } }
SEC u32 blank(u32 a,u32 n){ u8 b[256]; u32 i; for(;n;n-=256,a+=256){ fw_flash(a,b,256); for(i=0;i<256;i++) if(b[i]!=255) return 0; } return 1; }
/* 1 = content is equal */
SEC u32 same(u32 a,const Sl*l){
  u8 b[128]; u32 i,k,n,m; const Ch*c=CH+l->first;
  for(k=0;k<l->cnt;k++,c++) for(n=0;n<c->n;n+=m){ m=c->n-n; if(m>128)m=128; fw_flash(a+c->off+n,b,m); for(i=0;i<m;i++) if(b[i]!=c->s[n+i]) return 0; }
  return 1;
}
SEC u32 ramtest(u32 a){ *(volatile u16*)a=0x205a; *(volatile u16*)(a+2)=0x4770; return ((u32(*)(void))(a+1))()==0x5a; }
__attribute__((section(".entry"),used)) void inst(void){
  u32 i,k,a,id=0; u8 b[16]; char t[8]; const Ch*c;
  fw_fill(0,0,320,240,0); fw_fill(0,0,320,40,0x0926); fw_text(8,8,"UV-25 PLUS APP INSTALLER",25,0x0926,0x07ff,0); fw_bl(1);
  ln(0,"1  RUN CODE FROM MEMORY ...",0xffff); fw_ms(300);
  if(!ramtest(0x20002c00)||!ramtest(0x20003400)) stop("NOT POSSIBLE",0xf986);
  ln(0,"1  RUN CODE FROM MEMORY OK ",0x07e0);
  fw_gclr(0x48000000,0x100); fw_us(2); fw_spi(0x9f); for(i=0;i<3;i++) id=id<<8|(u8)fw_spi(0xa5); fw_gset(0x48000000,0x100);
  if((id&255)-0x15>3) stop("UNKNOWN CHIP",0xf986);
  ln(1,"2  FLASH CHIP OK",0x07e0);
  fw_flash(BASE,b,16); for(i=0;i<16&&b[i]==(u8)MARK[i];i++);
  if(i<16){
    ln(2,"3  CHECK AREA IS EMPTY ...",0xffff);
    if(!blank(BASE,0x19000)) stop("IN USE, NOTHING WRITTEN",0xf986);
    fw_prog(BASE,MARK,16);
  }
  ln(2,"3  AREA OK                ",0x07e0);
  ln(3,"4  WRITING",0xffff); t[1]=0;
  for(k=0;k<12;k++){
    a=BASE+0x1000*(k+1);
    if(!same(a,SL+k)){
      if(!blank(a,0x1000)) fw_erase(a);
      for(i=0,c=CH+SL[k].first;i<SL[k].cnt;i++,c++) fw_prog(a+c->off,c->s,c->n);
      if(!same(a,SL+k)){ t[0]=k<10?'0'+k:'A'+k-10; ln(4,"FAILED AT PART",0xf986); fw_text(154,140,t,16,0,0xf986,0); stop("RUN IT AGAIN",0xf986); }
    }
    t[0]=k<10?'0'+k:'A'+k-10; fw_text(130,120+16*k,t,16,0,0x07e0,0);
  }
  ln(3,"4  WRITTEN",0x07e0); ln(5,"NOW FLASH VERSION 1.2",0xffff);
  stop("DONE",0x07e0);
}
