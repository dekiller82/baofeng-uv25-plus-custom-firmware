#include "../apps/app.h"
#include "../apps/ui2.h"
#include "cab.h"
/* list of loaded apps */
static u8 n,sel,top_,ix[32];
SEC void row(u32 i){ De d; char b[2]; u32 y; if(i-top_>3) return; y=54+45*(i-top_); dent(ix[i],&d); cb=i==sel?SEL:CARD; round_(y,4,312,43,cb); b[0]=i<9?'1'+i:' '; b[1]=0; T(y+4,12,b,1,ACC,320); T(y+2,34,d.n,1,WHT,314); T(y+26,34,d.d,0,i==sel?WHT:SIL,314); }
SEC void show(void){ u32 i; top_=sel>3?sel-3:0; for(i=0;i<n;i++) row(i); }
ENTRY u32 entry(u32 e,u32 a){
  u32*ev=(u32*)a,c,d,o; De q;
  if(!e){ title("Extra apps"); for(d=n=0;d<32&&dent(d,&q);d++) if(q.ty) ix[n++]=d; if(!n) msg("No extra apps yet","Load them with the flasher page"); else show(); return 1; }
  if(e!=2) return 1;
  c=ev[1]; d=ev[0]-'1'; o=sel; if(c==0x12||!n) return 0;
  if(c==0x10){ if(d>=n) return 1; sel=d; c=0x11; }
  if(c==0x11){ dent(ix[sel],&q); return q.id; }
  if(c-0x13<4){ sel=c<0x15?(o?o-1:n-1):(o+1<n?o+1:0); if(sel<top_||sel-top_>3) show(); else { row(o); row(sel); } return 1; }
  return 0;
}
