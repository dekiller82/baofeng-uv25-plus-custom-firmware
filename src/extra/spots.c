#define SPOTS
#include "map.h"
/* spots menu: save, choose and delete spots; route on/off and back */
#define ix ((u8*)BUFA)      /* slot numbers of the list */
static u8 st,sel,n,top_,arm,lk,dg,nl; static u16 tc; static int xy[2]; static char nm[13];
static const char MT[10][6]={" 0","1.-/","ABC2","DEF3","GHI4","JKL5","MNO6","PQRS7","TUV8","WXYZ9"};
static const char ML[5][20]={"Save this spot","Saved spots","Record route","Go back along route","Stop guiding"};
SEC u32 trk(u32 e){ return ((u32(*)(u32,u32))(0x20002c00+17))(22,e+4); }
SEC void rd(u32 i,Wp*q){ if(ix[i]==255){ q->n[0]=0; base(&q->x); fw_sprintf(q->n,"Base"); } else fw_flash(wsec(0)+32*ix[i],q,32); q->n[12]=0; }
SEC void scan(void){ u32 i,w=wsec(0); int p[2]; u32 s; n=0; if(base(p)) ix[n++]=255; if(w) for(i=1;i<128;i++){ fw_flash(w+32*i,&s,4); if(s==~0u) break; if(s==LIVE) ix[n++]=i; } }
SEC void row(u32 i){
  u32 on=i==sel,y,g; char b[24],d[12]; Wp q; int p[2]; cb=on?SEL:CARD;
  if(!st){ y=54+33*i; round_(y,4,312,31,cb); b[0]='1'+i; b[1]=0; T(y+7,14,b,0,ACC,320); T(y+3,36,ML[i],1,WHT,316);
    if(i==1) fw_sprintf(b,"%d",n); else if(i==0) fw_sprintf(b,P->fol?"where I am":"at the cross"); else if(i==2) fw_sprintf(b,P->on?"On":"Off"); else return;
    fld(y+8,220,88,b,0,i==2&&P->on?GRN:SIL,1); return; }
  y=54+28*(i-top_); if(i-top_>4) return; round_(y,4,312,26,cb); rd(i,&q); T(y+1,12,q.n,1,WHT,190);
  if(!here(p)){ dst(d,vec(q.x-p[0],q.y-p[1],p[1],&g)); fw_sprintf(b,"%s %s",d,NW+(g+22)/45*3); fld(y+5,196,112,b,0,YEL,1); }
}
SEC void foot(const char*a,const char*b,u32 c){ fl(200,8,304,a,0,c,0,0); fl(220,8,304,b,0,DGR,0,0); }
SEC void name(void){ char b[16]; u32 i; for(i=0;i<nl;i++) b[i]=nm[i]; b[i]=lk?0:'_'; b[i+1]=0; round_(80,8,304,40,CARD); cb=CARD; T(88,18,b,1,ACC,310); }
SEC void show(u32 s){
  u32 i; st=s; arm=0; fw_fill(50,0,320,190,0); title(!s?"Menu":s==1?"Saved spots":"Name this spot");
  if(s==2){ foot("2 = A   22 = B   # = delete","OK = save      Red = cancel",SIL); name(); return; }
  scan(); if(s==1&&sel>=n) sel=n?n-1:0; top_=s&&sel>4?sel-4:0;
  if(s&&!n){ fl(110,8,304,"No spots yet",1,YEL,0,0); return; }
  for(i=0;i<(s?n:5u);i++) row(i);
  if(s) foot("OK = go there    # = delete","Red = back",SIL);
}
SEC void say(const char*s){ fw_beep(7); st=3; fw_fill(50,0,320,190,0); fl(100,8,304,s,1,YEL,0,0); }
/* find an empty slot; full: copy what is in use to the other block, header last */
SEC u32 add(Wp*q){
  u32 s,w=wsec(&s),o,i=1,j,h[2]; Wp r;
  if(w) for(;i<128;i++){ fw_flash(w+32*i,&j,4); if(j==~0u) goto put; }
  if(n>100) return 0;
  o=w==WPF?WPF+4096:WPF; fw_erase(o);
  for(i=j=1;w&&j<128;j++){ fw_flash(w+32*j,&r,32); if(r.st==LIVE) fw_prog(o+32*i++,&r,32); }
  h[0]=PMG; h[1]=s+1; fw_prog(o,h,8); w=o;
put:
  fw_prog(w+32*i,q,32); fw_flash(w+32*i,&r,32); return r.st==LIVE&&r.x==q->x;
}
SEC void ask(void){ xy[0]=P->cx; xy[1]=P->cy; if(P->fol){ if(here(xy)){ say("No GPS position yet"); return; } } nl=lk=0; nm[0]=0; show(2); }
SEC u32 pick(void){
  Wp q; u32 i;
  if(st==1){ if(!n) return 1; rd(sel,&q); P->tx=q.x; P->ty=q.y; memcpy(P->nm,q.n,13); P->go=1; return 34; }
  if(!sel) ask();
  else if(sel==1){ sel=0; show(1); }
  else if(sel==2){ if(!trk(P->on?2:1)) say("No GPS position yet"); else { fw_beep(4); row(2); } }
  else if(sel==3){ if(P->hd==0&&!P->lx) { say("No route recorded"); return 1; } trk(2); P->go=2; P->bi=P->hd-1; P->fol=1; return 34; }
  else { P->go=0; return 34; }
  return 1;
}
SEC u32 key(u32 c,u32 d){
  u32 o=sel,m=st?n:5,i;
  if(st==3) return 34;
  if(st==2){
    if(c==0x12) return 34;
    if(c==0x18){ if(nl) nm[--nl]=0; lk=0; name(); }
    else if(c==0x10&&d<10){ const char*m=MT[d]; u32 k; if(lk==d+1) dg++; else { if(nl>11){ fw_beep(7); return 1; } nl++; dg=0; lk=d+1; } for(k=0;m[k];k++); nm[nl-1]=m[dg%k]; nm[nl]=0; tc=90; name(); }
    else if(c==0x11){ Wp q; if(!nl) fw_sprintf(nm,"Spot %d",n+1); q.r=~0u; q.st=LIVE; q.x=xy[0]; q.y=xy[1]; memcpy(q.n,nm,13); if(!add(&q)){ say("List is full"); return 1; } fw_beep(4); return 34; }
    return 1; }
  if(c==0x12){ if(st){ sel=1; show(0); return 1; } return 34; }
  if(c==0x11) return pick();
  if(c==0x10&&!st&&d-1<5){ sel=d-1; row(o); row(sel); return pick(); }
  if(c==0x18&&st&&n){ if(ix[sel]==255){ foot("Set by Back to base","Red = back",YEL); return 1; } if(!arm){ arm=1; foot("Press # again to delete this spot","Red = back",RED); return 1; } i=0; fw_prog(wsec(0)+32*ix[sel],&i,4); fw_beep(4); show(1); return 1; }
  if(c-0x13<4&&m){ sel=c<0x15?(o?o-1:m-1):(o+1<m?o+1:0); if(arm) foot("OK = go there    # = delete","Red = back",SIL); arm=0; if(st&&sel-top_>4){ show(1); return 1; } row(o); row(sel); }
  return 1;
}
ENTRY u32 entry(u32 e,u32 a){
  u32*ev=(u32*)a;
  if(!e){ prep(); sel=0; scan(); if(P->sp){ P->sp=0; title(""); ask(); } else show(0); return 1; }
  if(e==1){ if(st==2&&lk&&!--tc){ lk=0; name(); } return 1; }
  if(e==2) return key(ev[1],ev[0]-'0');
  return 1;
}
