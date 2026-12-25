#include "app.h"
static u16 head,cnt,pg; static u32 fq[7]; static u8 sure,sv; static u32 ms;
SEC void foot(const char*s,u32 c){ fw_fill(222,0,320,16,0); t16(222,4,s,0,c); }
SEC void draw(void){
  Ent e; char b[16]; u32 i,k,y,now=0; fw_fill(50,0,320,170,0);
  fw_sprintf(b,"%d saved ",cnt); fw_fill(32,230,90,16,0x0a2c); t16(32,230,b,0x0a2c,WHT);
  fw_flash(LOGF+32*head,&e,32); now=e.r.boot;
  for(i=0;i<7;i++){
    k=pg*7+i; fq[i]=0; if(k>=cnt) break;
    fw_flash(LOGF+32*((head+NLOG-k)%NLOG),&e,32); if(e.r.seq==~0u) break;
    y=54+24*i; fq[i]=e.r.f; b[0]='1'+i; b[1]=0; t16(y,2,b,0,ACC);
    clean(b,(u8*)e.r.n,12); t16(y,18,b[0]?b:"VFO",0,WHT); fs(b,e.r.f); t16(y,122,b,0,GREY);
    if(e.r.hh<24) fw_sprintf(b,"%02d:%02d",e.r.hh,e.r.mm); else fw_sprintf(b,"+%dm",e.r.min);
    t16(y,204,b,0,YEL); k=now-e.r.boot; if(k){ fw_sprintf(b,"-%d",k>999?999:k); t16(y,270,b,0,GREY); }
  }
  if(!cnt) t24(110,90,"Nothing yet",GREY);
  foot(sv?"Save which one? Press 1-7":"up/dn page   1-7 tune   * save   0 clear",sv?YEL:GREY);
}
SEC void open(void){
  Ent e; u32 i; title("Signal log"); ms=0; cnt=0;
  for(i=0;i<NLOG;i++){ fw_flash(LOGF+32*i,&e,4); if(e.r.seq!=~0u){ cnt++; if(e.r.seq>=ms){ ms=e.r.seq; head=i; } } }
  draw();
}
SEC u32 key(u32*ev){
  u32 c=ev[1],d=ev[0]-'0',i;
  if(c-0x13<4){ sure=0; if(c>=0x15){ if((pg+1)*7<cnt) pg++; } else if(pg) pg--; draw(); return 1; }
  if(c==0x17){ sure=0; sv^=1; draw(); return 1; }
  if(c!=0x10) return 0;
  if(d-1<7) return fq[d-1]?sv?save(fq[d-1]):go(fq[d-1]):1;
  if(!d){
    if(!sure){ sure=1; foot("Press 0 again to clear the whole log",RED); return 1; }
    for(i=0;i<8;i++) fw_erase(LOGF+0x1000*i);
    cnt=pg=sure=0; fw_fill(50,0,320,170,0); draw(); return 1;
  }
  return 0;
}
ENTRY u32 entry(u32 e,u32 a){ if(!e) open(); else if(e==2) return key((u32*)a); return 1; }
