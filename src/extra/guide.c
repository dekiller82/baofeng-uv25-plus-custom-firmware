#include "../apps/app.h"
#include "../apps/ui2.h"
#include "cab.h"
/* survival guide. data: u16 chapters, u16 topics, u32 start of topics, u32 start of page table, u32 pages, u32 length of all text;
   chapter 28 bytes, topic 32 bytes, page table u32 per page (+1), then text with \n per line and 0 per page */
typedef struct{ u16 nc,nt; u32 to,pt,np; } Hd;
typedef struct{ char n[24]; u16 a,n_; } Ca;
typedef struct{ char n[28]; u16 p,c; } To;
static Hd h; static u32 at; static u8 st,sel,top_,cat,n,nl,lk,dg,tc; static u16 pg,tp; static char w[13];
#define PB ((char*)0x20004400)          /* 640 bytes page */
#define FT ((u16*)0x20004700)           /* found: topic, page */
#define MF 40
static const char MT[10][6]={" 0","1","abc2","def3","ghi4","jkl5","mno6","pqrs7","tuv8","wxyz9"};
SEC void ca(u32 i,Ca*c){ fw_flash(at+16+28*i,c,28); }
SEC void to(u32 i,To*t){ fw_flash(at+h.to+32*i,t,32); }
SEC u32 tix(u32 i){ Ca c; if(st==4) return FT[2*i]; ca(cat,&c); return c.a+i; }
SEC void row(u32 i){
  char b[4]; u32 y; To t; Ca c; if(i-top_>5) return; y=52+31*(i-top_); cb=i==sel?SEL:CARD; round_(y,4,312,29,cb); b[0]=i<9?'1'+i:i==9?'0':' '; b[1]=0; T(y+7,12,b,0,ACC,320);
  if(!st){ if(i==h.nc) T(y+2,34,"Search",1,YEL,314); else { ca(i,&c); T(y+2,34,c.n,1,WHT,314); } } else { to(tix(i),&t); T(y+2,34,t.n,1,WHT,314); }
}
SEC void show(void){ u32 i; for(i=0;i<n;i++) row(i); }
SEC void list(u32 s,u32 k){
  Ca c; char b[24]; st=s; sel=k; fw_fill(50,0,320,190,0);
  if(!s){ title("Survival guide"); n=h.nc+1; } else if(s==1){ ca(cat,&c); title(c.n); n=c.n_; } else { title("Found"); fw_sprintf(b,n<MF?"%d topics":"first %d",n); fl(32,200,112,b,0,WHT,0x0a2c,1); if(!n){ msg("Nothing found","Try a shorter word"); return; } }
  top_=sel>5?sel-5:0; show();
}
SEC void page(void){
  To t,u; char b[16],*p=PB,*q; u32 a[2],i,c; to(tp,&t); to(tp+1,&u); i=tp+1<h.nt?u.p:h.np;
  title(t.n); fw_sprintf(b,"%d/%d",pg-t.p+1,i-t.p); fl(32,240,72,b,0,WHT,0x0a2c,1);
  fw_flash(at+h.pt+4*pg,a,8); fw_flash(at+a[0],PB,a[1]-a[0]>640?640:a[1]-a[0]); fw_fill(50,0,320,190,0);
  for(i=0;i<11&&*p;i++){ for(q=p;*q&&*q!='\n';q++); c=*q; *q=0; { u32 f=*p=='!'?RED:*p=='>'?ACC:WHT; cb=0; T(53+17*i,6,*p=='!'||*p=='>'?p+1:p,0,f,318); } if(!c) break; p=q+1; }
}
SEC void name(void){ char b[16]; u32 i; for(i=0;i<nl;i++) b[i]=w[i]; b[i]=lk?0:'_'; b[i+1]=0; round_(80,8,304,40,CARD); cb=CARD; T(88,18,b,1,ACC,310); }
/* search a word in titles and text; case doesn't matter, end of line = space */
SEC u32 has(const char*s,u32 l){ u32 i,j,c; for(i=0;i<l&&s[i];i++){ for(j=0;j<nl&&i+j<l;j++){ c=(u8)s[i+j]; if(c-'A'<26) c|=32; if(c=='\n') c=32; if(c!=(u8)w[j]) break; } if(j==nl) return 1; } return 0; }
SEC void find(void){
  u32 i,p,e,k,a[2]; To t,u; n=0; msg("Searching ...","");
  for(k=0;k<2;k++) for(i=0;i<h.nt&&n<MF;i++){
    to(i,&t); if(has(t.n,28)){ if(!k){ FT[2*n]=i; FT[2*n+1]=t.p; n++; } continue; } if(!k) continue;
    if(i+1<h.nt) to(i+1,&u); e=i+1<h.nt?u.p:h.np;
    for(p=t.p;p<e;p++){ fw_flash(at+h.pt+4*p,a,8); a[1]-=a[0]; if(a[1]>640) a[1]=640; fw_flash(at+a[0],PB,a[1]); if(has(PB,a[1])){ FT[2*n]=i; FT[2*n+1]=p; n++; break; } }
  }
  list(4,0);
}
SEC u32 pick(void){
  To t;
  if(!st){ if(sel==h.nc){ st=3; nl=lk=0; title("Search"); fw_fill(50,0,320,190,0); fl(60,8,304,"Type a word, for example: burn",0,SIL,0,0); fl(200,8,304,"2 = a   22 = b   # = delete",0,SIL,0,0); fl(220,8,304,"OK = search      Red = back",0,DGR,0,0); name(); } else { cat=sel; list(1,0); } return 1; }
  if(!n) return 1; tp=tix(sel); to(tp,&t); pg=st==4?FT[2*sel+1]:t.p; st=st==4?5:2; page(); return 1;
}
ENTRY u32 entry(u32 e,u32 a){
  u32*ev=(u32*)a,c,d,o; To t;
  if(!e){ title("Survival guide"); at=need(36); if(at>1){ fw_flash(at,&h,16); list(0,0); } return 1; }
  if(at<2) return e!=2;
  if(e==1){ if(st==3&&lk&&!--tc){ lk=0; name(); } return 1; }
  if(e!=2) return 1;
  c=ev[1]; d=ev[0]-'0'; o=sel;
  if(st==3){
    if(c==0x12){ list(0,h.nc); return 1; }
    if(c==0x18){ if(nl) nl--; lk=0; name(); }
    else if(c==0x11){ while(nl&&w[nl-1]==32) nl--; if(nl) find(); else fw_beep(7); }
    else if(c==0x10&&d<10){ const char*m=MT[d]; u32 k; if(lk==d+1) dg++; else { if(nl>11){ fw_beep(7); return 1; } nl++; dg=0; lk=d+1; } for(k=0;m[k];k++); w[nl-1]=m[dg%k]; tc=90; name(); }
    return 1; }
  if(st==2||st==5){
    if(c==0x12){ d=st; if(d==5) list(4,sel); else { Ca q; ca(cat,&q); list(1,tp-q.a); } return 1; }
    if(c==0x10){ if(d!=2&&d!=8&&d!=4&&d!=6) return 1; c=d==2||d==4?0x13:0x15; }
    if(c-0x13<2||c==0x17){ if(!pg){ fw_beep(7); return 1; } pg--; to(tp,&t); if(pg<t.p) tp--; }
    else if(c-0x15<2||c==0x18||c==0x11){ if(pg+1>=h.np){ fw_beep(7); return 1; } pg++; if(tp+1<h.nt){ to(tp+1,&t); if(pg>=t.p) tp++; } }
    else return 0;
    to(tp,&t); cat=t.c; page(); return 1; }
  if(c==0x12){ if(!st) return 0; list(0,st==4?h.nc:cat); return 1; }
  if(!n) return 1;
  if(c==0x11) return pick();
  if(c==0x10){ d=d?d-1:9; if(d>=n) return 1; sel=d; return pick(); }
  if(c-0x13<4){ sel=c<0x15?(o?o-1:n-1):(o+1<n?o+1:0); if(sel<top_||sel-top_>5){ top_=sel>5?sel-5:0; show(); } else { row(o); row(sel); } return 1; }
  return 0;
}
