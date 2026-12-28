/* data: u32 count, then rows of 36 bytes, A to Z by place */
typedef struct{ u32 f; short s; u16 t,la,lo; char n[16],c[8]; } Re;      /* s: shift in 2.5 kHz; la = (latitude+90)*360, lo = (longitude+180)*180 */
#define SH(e) ((int)(e).s*250)
#define NNR 80      /* this many nearest */
#define ix ((u16*)0x20004640)
#define ds ((u16*)0x200046e0)      /* free memory while no spots, guide or P2000 is open */
SEC u32 rn(u32 at){ u32 k; fw_flash(at,&k,4); return k; }
SEC void re(u32 at,u32 i,Re*e){ fw_flash(at+4+36*i,e,36); }
SEC void rxy(Re*e,int*p){ p[1]=(1933920-((int)e->la*100-3240000))*316>>10; p[0]=((int)e->lo*200-6480000-115200)*194>>10; }
SEC u32 nearest(u32 at,u32 nr,int*me){
  u32 i,j,d,n=0; Re e; int p[2];
  for(i=0;i<nr;i++){ re(at,i,&e); rxy(&e,p); d=vec(p[0]-me[0],p[1]-me[1],me[1],0)/20; if(d>65000) d=65000;
    if(n==NNR&&d>=ds[n-1]) continue; if(n<NNR) n++; for(j=n-1;j&&ds[j-1]>d;j--){ ds[j]=ds[j-1]; ix[j]=ix[j-1]; } ds[j]=d; ix[j]=i; }
  return n;
}
