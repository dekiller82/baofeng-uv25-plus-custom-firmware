/* spectrum: three steps per round */
static const u16 COL[8]={0x0010,0x033f,0x07f0,0x07e0,0xffe0,0xfd20,0xf980,0xf800}; static const u8 STP[6]={2,5,10,20,40,80};
static u8 old_[160],raw_[160],bs_[160],lv_[160],hide,row_,px_,xx,fl_,pr_,pq_; static int pk_; static u32 pf;
SEC u32 binf(u32 x){ return S->mid+((int)x-80)*(STP[S->step]*125); }
/* measure with the stock routines: wait 3 ms */
SEC u32 meas(u32 f){ fw_rxon(0); fw_tune(f); fw_rxon(1); fw_us(3000); return fw_rssi(); }
/* noise floor: 40% of the n measurements (step k) is at or below this value */
SEC void flr(u32 k){
  u32 v=0,i,n;
  do{ v++; for(n=i=0;i<160;i+=k) n+=raw_[i]<=v; }while(n*k<64);
  fl_=v;
}
SEC void sopen(void){
  char b[16]; u32 i,f; row_=xx=hide=pf=0; pk_=-999; for(i=0;i<160;i++) old_[i]=lv_[i]=0;
  title("Scope");
  i=S->mid<30000000?0x2000:0x40; if((*(volatile u32*)0x48000814&0x2040)!=i) rxset(S->mid);      /* only switch when the wrong input is on */
  for(i=0;i<160;i+=8) raw_[i]=meas(binf(i));
  flr(8);
  for(i=0;i<3;i++){ f=binf(i*80); fw_sprintf(b,"%d.%03d",f/100000,f%100000/100); t16(222,i*128+4,b,0,WHT); }
}
/* height and color = level above the noise (or above what was already there) */
SEC void stick(void){
  char b[32]; u32 k,x,r,h,o,c,f; int d;
  for(k=3;k--;){
    x=xx; r=meas(binf(x)); if(r>255) r=255; raw_[x]=r;
    if(hide>1&&r>bs_[x]) bs_[x]=r;
    o=fl_; if(hide&&bs_[x]>o) o=bs_[x];
    d=r-o; h=lv_[x]; h=h>3?h-3:0; if(d<(int)h) d=h; lv_[x]=d<10?0:d;      /* peaks fall slowly: otherwise short messages are invisible */
    if(d>pk_){ pk_=d; px_=x; pr_=o+d; }
    d=d>30?66+(d-30)*5/8:6+2*d; h=d<2?2:d>112?112:d;      /* noise = low blue band, the first 15 dB get most of the room */ o=old_[x]; old_[x]=h;
    c=COL[h>>4]; if(!o) fw_fill(54,x*2,2,112-h,0x0041); else if(h<o) fw_fill(166-o,x*2,2,o-h,0x0041);
    if(h!=o) fw_fill(166-h,x*2,2,h,c);
    fw_fill(170+2*row_,x*2,2,2,c);
    if(++xx<160) continue;
    xx=0; if(++row_>=25) row_=0; fw_fill(170+2*row_,0,320,2,WHT);
    pf=f=binf(px_); fw_sprintf(b,"%d.%05d -%03ddBm",f/100000,f%100000,160-pr_/2); t16(32,100,b,0x0a2c,WHT); pk_=-999;
    flr(1); if(hide>1) hide--; fw_sprintf(b,hide?"hidden ":"N -%03d ",160-fl_/2); t16(32,254,b,0x0a2c,YEL);
    if(!(row_&3)) fw_light();
  }
}
/* strongest signal: with wide steps search finer first and take the middle */
SEC u32 best(void){
  u32 w=STP[S->step]*125,c=pf?pf:binf(px_),f,r,p,m=0,a=0,z=0;
  if(w<1250) return c;
  for(p=0;p<2;p++) for(f=(c-w+624)/625*625;f<=c+w;f+=625){
    r=meas(f); if(!p){ if(r>m) m=r; } else if(r+6>=m){ if(!a) a=f; z=f; }
  }
  return !a||m<fl_+8?c:(a+z)/1250*625;
}
SEC u32 skey(u32*ev){
  u32 c=ev[1],d=ev[0]-'0',f=STP[S->step]*5000;
  if(c-0x13<4){ S->mid+=c<0x15?f:-f; if(S->mid-1800000>98100000) S->mid=c<0x15?99900000:1800000; sopen(); return 1; }
  if(c==0x17) return save(best());
  if(c==0x0c) return go(best());      /* holding 0 does the same as pressing it */
  if(c!=0x10) return 0;
  if(d-1<6){ S->step=d-1; sopen(); return 1; }
  if(d==7){ hide=hide?0:4; for(f=0;f<160;f++) { bs_[f]=raw_[f]; lv_[f]=0; } return 1; }
  return !d?go(best()):1;
}
