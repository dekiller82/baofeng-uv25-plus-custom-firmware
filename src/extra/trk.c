#include "map.h"
/* records the route; loaded into free memory for a moment every 10 s. e: 0 = clock, 1 = start, 2 = end, 3 = prepare only */
SEC void put(int x,int y,u32 k){
  Tp t; u32 h=P->hd; t.a=x&0xffffff|k<<24; t.b=y&0xffffff;
  if(!h){ Tp q; tp(0,&q); if(q.a!=~0u) fw_erase(TRK); }
  fw_prog(TRK+8*h,&t,8); h=(h+1)&NTRK-1; P->hd=h; P->lx=x; P->ly=y;
  if(!(h&511)){ Tp q; tp(h,&q); if(q.a!=~0u) fw_erase(TRK+8*h); }      /* erase the next block in advance: that is how the end is found */
}
ENTRY u32 entry(u32 e,u32 a){
  int p[2]; e&=3; prep();
  if(e==2){ if(P->on) put(P->lx,P->ly,3); P->on=0; return 1; }
  if(e==3||here(p)) return 0;
  if(e==1){ if(P->on) put(P->lx,P->ly,3); P->on=1; put(p[0],p[1],1); return 1; }
  if(P->on&&(iabs(p[0]-P->lx)>=5||iabs(p[1]-P->ly)>=5)) put(p[0],p[1],2);
  return 1;
}
