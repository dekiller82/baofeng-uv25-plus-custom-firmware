/* apps loaded over the cable: directory at 0x18b000, data blocks with their own checksum */
#define DIRF 0x18b000
#define DMG 0x41585655          /* UVXA */
#define LIVE_ 0x5a5a5a5a
typedef struct{ char n[20],d[32]; u8 id,ty; u16 r; u32 at,len; } De;      /* 64 bytes; ty 1 = app, 0 = data only */
typedef u32 (*Bg)(u32,u32);
#define BGC ((Bg)(0x20002c00+17))
SEC void msg(const char*a,const char*b){ fw_fill(50,0,320,190,0); fl(100,8,304,a,1,YEL,0,0); fl(135,8,304,b,0,SIL,0,0); }
/* row i of the directory; 0 = there is none */
SEC u32 dent(u32 i,De*d){ u32 h[4]; fw_flash(DIRF,h,16); if(h[0]!=DMG||h[1]!=*(u32*)0x20002c00||i>=h[2]>>16) return 0; fw_flash(DIRF+16+64*i,d,64); return 1; }
/* data of an id (header: type, length, crc, checked); verified once. 0 = not loaded, 1 = damaged */
SEC u32 data(u32 id){
  De d; u32 i,h[4],n,k,j,c=~0u; u8 b[256];
  for(i=0;;i++){ if(!dent(i,&d)) return 0; if(d.id==id&&d.at) break; }
  fw_flash(d.at,h,16); if(h[0]!=DMG||h[1]>0x60000) return 1;
  if(h[3]!=LIVE_){
    msg("Checking ...","Only the first time");
    for(n=0;n<h[1];n+=k){ k=h[1]-n; if(k>256) k=256; fw_flash(d.at+16+n,b,k); for(i=0;i<k;i++){ c^=b[i]; for(j=0;j<8;j++) c=c&1?c>>1^0xedb88320:c>>1; } }
    if(~c!=h[2]) return 1;
    h[3]=LIVE_; fw_prog(d.at+12,h+3,4);
  }
  return d.at+16;
}
SEC u32 need(u32 id){ u32 a=data(id); if(a<2) msg(a?"The data is damaged":"Not loaded","Load it with the flasher page"); return a; }
/* repeater: frequency, shift (10 Hz) and transmit tone in the VFO; then back to the main screen.
   v = stored VFO record: +0 digits, +8 receive tone, +10 transmit tone (CTCSS x10, or 1..210 = DCS), +14 direction (top 3 bits), +20 shift */
extern void fw_parse(void);
SEC u32 tune(u32 f,int d,u32 t){
  u8*v=(u8*)0x200006d8; u32 i,o=d<0?-d:d;
  if(!fw_band(f)){ fw_beep(7); return 1; }
  fw_main(); if(B8(0x2000067d)) fw_mode();
  v[8]=v[9]=0; v[10]=t; v[11]=t>>8; v[14]=v[14]&31|(!d?0:d<0?64:32);
  if(d) for(o/=10,i=7;i--;o/=10) v[20+i]=o%10;
  B8(0x20000680+ACT)=0; fw_put32(f,(void*)0x2000060d); fw_vfo2(); fw_parse(); fw_vfo1(); quit(); fw_beep(4); return 1;
}
/* hand over to "save channel": transmit frequency, tone and name */
typedef struct{ u32 mg,f,tx,tone; char n[12]; } Hand;
#define HND ((Hand*)0x200045c0)
#define HMG 0x52505452
SEC u32 savr(u32 f,int d,u32 t,const char*n){ HND->mg=HMG; HND->f=f; HND->tx=f+d; HND->tone=t; memcpy(HND->n,n,12); return save(f); }
/* tone as text */
SEC void tns(char*b,u32 t){
  if(!t) fw_sprintf(b,"no tone"); else if(t>=600) fw_sprintf(b,"%d.%d Hz",t/10,t%10);
  else { u32 i=(t-1)%105,c=*(volatile u16*)(0x08016562+2*i); fw_sprintf(b,"DCS %d%d%d%c",c>>6&7,c>>3&7,c&7,t>105?'I':'N'); }
}
SEC void shs(char*b,int d){ u32 o=(d<0?-d:d)/1000; if(!d) fw_sprintf(b,"no shift"); else fw_sprintf(b,o%100?"%c%d.%02d":"%c%d.0",d<0?'-':'+',o/100,o%100); }
