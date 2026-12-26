/* installer: writes the apps to the empty part of the external flash (0x170000-0x188fff) */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned u32;
extern void fw_fill(u32 y,u32 x,u32 w,u32 h,u32 c); extern u32 fw_text(u32 y,u32 x,const char*s,u32 h,u32 bg,u32 fg,u32 sp);
extern void fw_flash(u32 a,void*d,u32 n),fw_prog(u32 a,const void*d,u32 n),fw_erase(u32 a),fw_bl(u32 v),fw_ms(u32 n),fw_us(u32 n);
extern u32 fw_spi(u32 v),fw_gin(u32 p,u32 b); extern void fw_gset(u32 p,u32 b),fw_gclr(u32 p,u32 b);
typedef struct{u16 a,n;} Ch;      /* adres /4 vanaf 0x08000000 */
extern const Ch CH[]; extern const u16 SL[15];      /* pieces of one packed stream; unpacked length per block */
#define BUF ((u8*)0x20003400)
#define SEC static __attribute__((noinline))
#define BASE 0x170000
static const char MARK[17]="UV25PLUS-APPS-01";
SEC void ln(u32 i,const char*s,u32 c){ fw_text(58+24*i,8,s,16,0,c,0); }
SEC void off(void){ if(fw_gin(0x48000800,1)){ fw_ms(50); if(fw_gin(0x48000800,1)) fw_gclr(0x48000800,0x8000); } }
SEC void stop(const char*s,u32 c){ fw_text(206,8,s,25,0,c,0); for(;;){ off(); fw_ms(20); } }
SEC u32 blank(u32 a,u32 n){ u8 b[256]; u32 i; for(;n;n-=256,a+=256){ fw_flash(a,b,256); for(i=0;i<256;i++) if(b[i]!=255) return 0; } return 1; }
/* unpack: LZ with adaptive rANS; the probabilities carry on across all blocks */
typedef struct{u32 c,o,s;} Pk;
#define PR ((u8*)0x20004400)
SEC u32 bit(Pk*p,u32 c){
  u32 q=PR[c],s=p->s,b;
  while(s<4096){ if(p->o==CH[p->c].n){ p->c++; p->o=0; } s=s<<8|((const u8*)(0x08000000+4*CH[p->c].a))[p->o++]; }
  b=(s&255)<q;
  if(b){ s=q*(s>>8)+(s&255); q+=(264-q)>>4; } else { s=(256-q)*(s>>8)+(s&255)-q; q-=(q+8)>>4; }
  PR[c]=q; p->s=s; return b;
}
SEC u32 num(Pk*p,u32 c){ u32 v=0,k=0; for(;bit(p,c);c+=2) v|=bit(p,c+1)<<k++; return v|1<<k; }
SEC void unpack(Pk*p,u32 n){
  u32 i=0,l,a=0,o=0,c; u8*d=BUF;
  while(i<n){
    if(!bit(p,0x200+a*2+(i&1))){ l=(i&1)<<8; for(c=1;c<256;) c=c*2+bit(p,l+c); d[i++]=c; a=0; }
    else {
      l=0; if(a||!bit(p,0x208)){ o=num(p,0x210); l=1; }
      l+=num(p,0x250); a=1;
      if(o>i) return;
      for(;l&&i<n;l--,i++) d[i]=d[i-o];
    }
  }
}
/* 1 = content is equal */
SEC u32 same(u32 a,u32 len){
  u8 b[128]; u32 i,n,m;
  for(n=0;n<len;n+=m){ m=len-n; if(m>128)m=128; fw_flash(a+n,b,m); for(i=0;i<m;i++) if(b[i]!=BUF[n+i]) return 0; }
  return 1;
}
SEC u32 ramtest(u32 a){ *(volatile u16*)a=0x205a; *(volatile u16*)(a+2)=0x4770; return ((u32(*)(void))(a+1))()==0x5a; }
__attribute__((section(".entry"),used)) void inst(void){
  u32 i,k,a,id=0; Pk p; u8 b[16]; char t[8]; p.c=p.o=p.s=0; for(i=0;i<0x300;i++) PR[i]=128;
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
  for(k=0;k<15;k++){
    a=BASE+0x1000*(k+1);
    unpack(&p,SL[k]);
    if(!same(a,SL[k])){
      if(!blank(a,0x1000)) fw_erase(a);
      fw_prog(a,BUF,SL[k]);
      if(!same(a,SL[k])){ t[0]=k<10?'0'+k:'A'+k-10; ln(4,"FAILED AT PART",0xf986); fw_text(154,140,t,16,0,0xf986,0); stop("RUN IT AGAIN",0xf986); }
    }
    t[0]=k<10?'0'+k:'A'+k-10; fw_text(130,120+13*k,t,16,0,0x07e0,0);
  }
  ln(3,"4  WRITTEN",0x07e0); ln(5,"NOW FLASH PART 2",0xffff);
  stop("DONE",0x07e0);
}
