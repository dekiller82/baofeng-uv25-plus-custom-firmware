#include "app.h"
#include "ui2.h"
/* main screen and menu, in RAM while no app is running */
/* line with channel number, properties and zone */
static const char TG[]="AM\0CT\0DC\0T\0+\0-\0R\0H\0L\0M\0W\0N";
static u16 tx_;
SEC void tag(u32 y,const char*s,u32 c){
  u32 k=cb,n; cb=LINE; fw_fill(y,tx_,3,16,LINE); n=T(y,tx_+3,s,0,c,316); fw_fill(y,tx_+3+n,3,16,LINE); cb=k; fw_fill(y,tx_+6+n,4,16,k); tx_+=n+10;
}
SEC u32 chan(char*b,u32 slot,u32 v){
  u32 c=F1==3&&slot==ACT?*(volatile u16*)0x20000694:B8(slot?0x2000067c:0x2000067a); fw_sprintf(b,v?"VFO":"CH %03d",c+1); return c; }
/* would PTT work here? same two checks as stock; restore the band number */
SEC u32 txok(u32 f){ u32 o=B8(0x2000069a),n=((u32(*)(u32))0x08003021)(f)&255; n=n&&B8(0x20000609+B8(0x2000069a))==1; B8(0x2000069a)=o; return n; }
SEC void hd(u32 a,u32 slot){
  char b[20]; u8*r=REC(slot); u32 big=!a&&slot==ACT,y=top(a,slot)+(big?9:8),c,k;
  cb=big?CARD:CRD2; chan(b,slot,S->vfo[slot]); fld(y,44,58,b,0,big?WHT:DGR,0);
  tx_=104;
  c=B8(0x20000687+slot); tag(y,TG+17+2*c,c==1?GRN:c?0xfd20:0xfb8a);
  tag(y,TG+(r[11]?23:25),SIL);
  k=fw_get32(r); if(k-8750000<2050000) tag(y,"USE FM RADIO",YEL); else if(!txok(fw_get32(r+5))) tag(y,"NO TX",RED);
  if(k-10800000<2800000) tag(y,TG,YEL);
  c=r[10]; if(c==1||c==2) tag(y,TG+9+2*c,SIL);
  c=F0?B8(0x200005f8):r[4]; if(c) tag(y,TG+(c==1?3:6),SIL);
  c=B8(0x20000680+slot); if(c==1||c==2) tag(y,TG+(c==1?15:9),YEL);
  b[0]=0;
  if(!S->vfo[slot]){ k=as_bank(0,slot); fw_flash(0xa200+16*k,b,16); clean(b,(u8*)b,16); if((u8)b[0]<=32) fw_sprintf(b,"ZONE %d",k+1); }
  fld(y,tx_,306-tx_,b,0,DGR,1);
}
SEC void name(u32 slot,u32 y,u32 w,const char*b,u32 big){ fld(y,16,w,b,1,big?ACC:SIL,0); }
SEC void bigt(u32 y,const char*b,const char*c){
  u32 n=T(y,16,b,2,WHT,316)+16; fw_fill(y,n,306-n,13,cb); fw_fill(y+13,n,4,25,cb); fld(y+13,n+4,302-n,c,1,ACC,0); }
SEC void freq(u32 y,u32 f){ char b[8],c[4]; fw_sprintf(b,"%03d.%03d",f/100000,f%100000/100); fw_sprintf(c,"%02d",f%100); bigt(y,b,c); }
/* digits being typed: channel (3) or frequency (8) */
SEC void typed(u32 e){
  char b[8],c[4]; const u8*d=(u8*)0x200005da; u32 i,n=*(volatile u32*)0x200005cc,y=top(0,ACT); cb=CARD;
#define DG(i) ((i)<n?d[i]:'-')
  for(i=0;i<3;i++) b[i]=DG(i); b[3]=0;
  if(e==15){ fld(y+76,226,80,b,1,WHT,1); return; }
  b[3]='.'; for(;i<6;i++) b[i+1]=DG(i); b[7]=0; c[0]=DG(6); c[1]=DG(7); c[2]=0; bigt(y+33,b,c); if(n) fld(y+76,16,290,"OK = done   * = point",1,SIL,0);
}
SEC void card(u32 a,u32 slot,u32 ch){
  char b[16]; u8*r=REC(slot); u32 big=!a&&slot==ACT,y=top(a,slot),v=S->vfo[slot],f=fw_get32(r);
  cb=big?CARD:CRD2;
  if(S->z2>>slot&1){
    S->z2&=~(1<<slot); fw_fill(y,4,312,1,0); fw_fill(y+(big?125:73),4,312,1,0); round_(y,4,312,big?126:74,cb); if(big) fw_fill(y+6,4,4,114,ACC);
    round_(y+(big?7:6),16,20,20,big?ACC:0x4208); b[0]='A'+slot; b[1]=0; v=cb; cb=big?ACC:0x4208; T(y+(big?9:8),21,b,0,big?0:WHT,99); cb=v; v=S->vfo[slot];
  }
  hd(a,slot);
  clean(b,r+14,12); if(v) b[0]=0; else if(!b[0]) fw_sprintf(b,"CH-%03d",ch+1);
  if(big){ freq(y+33,f); name(slot,y+76,290,b,1); if(*(volatile u32*)0x200005cc&&!B8(0x200005f1)) typed(v?16:15); }      /* keep half-typed input when a signal starts or stops */
  else { name(slot,y+32,160,b,0); fw_sprintf(b,"%d.%05d",f/100000,f%100000); fld(y+32,176,130,b,1,SIL,1); }
}
SEC void mtr(u32*v){
  u32 big=!v[0]&&v[1]==ACT,y=top(v[0],v[1])+(big?107:62),i,n=v[2],h=big?10:5; const char*s=(char*)v[3];
  cb=big?CARD:CRD2;
  for(i=0;i<26;i++) fw_fill(y,16+9*i,7,h,i>=n?LINE:v[4]?0xfb20:i<13?GRN:i<19?YEL:RED);
  if(big) fld(y-3,256,50,v[4]&&n?"TX":s[0]==' '?"":s,0,WHT,1);
}
/* menu list: title and five rows are ready at 0x20000828, 21 characters per row */
#define TXT ((u8*)0x20000828)
extern u32 fw_text(u32 y,u32 x,const char*s,u32 h,u32 bg,u32 fg,u32 sp);
SEC void trim(char*d,const u8*p,u32 n){ u32 i,k=0; for(i=0;i<n&&p[i];i++) if(p[i]>=32&&p[i]<127&&(k||p[i]!=32)) d[k++]=p[i]; while(k&&d[k-1]==32)k--; d[k]=0; }
SEC void row(u32 i){
  char b[24],n[4]; const u8*p=TXT+21*(i+1); u32 y=30+34*i,sel=B8(0x200008ba+20*i),bg=sel?SEL:0,x=20,k=0,c=sel?WHT:SIL;
  fw_fill(y,0,320,1,0); fw_fill(y+33,0,320,1,0); fw_fill(y+1,0,8,32,0); fw_fill(y+1,312,8,32,0);
  fw_fill(y+1,8,304,4,bg); fw_fill(y+30,8,304,3,bg);
  fw_fill(y+5,8,12,25,bg); if(sel) fw_fill(y+7,8,4,20,ACC);
  if(p[0]==6||p[0]==2){
    if(p[0]==6){ n[0]=6;n[1]=p[1];n[2]=0; fw_text(y+5,20,n,25,bg,c,0); x=60; fw_fill(y+5,50,10,25,bg); }
    else { u32 on=p[1]==0x10; fw_fill(y+5,20,28,25,bg); fw_fill(y+9,20,16,16,on?ACC:DGR); fw_fill(y+11,22,12,12,bg); if(on) fw_fill(y+13,24,8,8,ACC); x=48; }
    p+=2; k=2;
  }
  trim(b,p,20-k);
  if(!k){ for(k=0;b[k]>='0'&&b[k]<='9';k++) n[k]=b[k]; if(k&&k<3&&b[k]==' '&&b[k+1]>='A'){ n[k]=0; fl(y+5,20,34,n,1,sel?ACC:DGR,bg,0); x=54; trim(b,(u8*)b+k,20); } }
  fl(y+5,x,312-x,b,1,c,bg,0);
}
SEC u32 menu(u32 e,u32 t){
  char b[24]; u32 i;
  if(e==11){ fw_fill(201,0,320,39,0); fw_fill(204,0,320,1,LINE); fl(214,20,120,"OK",0,ACC,0,0); fl(214,180,120,"BACK",0,DGR,0,1); return 1; }
  trim(b,TXT,21); fw_fill(0,0,20,29,0); fl(2,20,280,b,1,WHT,0,0); fw_fill(0,20,300,2,0); fw_fill(27,0,320,1,0); fw_fill(28,0,320,1,LINE);
  if(t>>6){                                    /* input line; the character after 8 is the cursor */
    const u8*p=TXT+0x69; u32 x=20,k=0; cb=0; while(*p==32)p++;
    for(;*p&&x<296;p++){ if(*p==8){k=1;continue;} if(*p<32||*p>126)continue; b[0]=*p;b[1]=0; if(k){cb=SEL;} x+=T(171,x,b,1,k?ACC:WHT,312); cb=0;k=0; }
    fw_fill(171,x,312-x,25,0); return 1; }
  for(i=0;i<5;i++) row(i);
  return 1;
}
ENTRY u32 entry(u32 e,u32 a){
  u32*v=(u32*)a,s=ACT; char b[16];
  if(e==5) card(a&1,a>>1&1,a>>8);
  else if(e==6) hd(a&1,a>>1&1);
  else if(e==7) mtr(v);
  else if(e==8){ cb=CARD; fw_sprintf(b,"CH %03d",v[0]+1); fld(top(0,s)+9,44,58,b,0,WHT,0); clean(b,(u8*)v[1],12); name(s,top(0,s)+76,160,b,1); }
  else if(e==12){ cb=CARD; freq(top(0,s)+33,a); }
  else if(e==17){ fw_fill(30,0,4,210,0); fw_fill(30,316,4,210,0); fw_fill(30,4,312,1,0); fw_fill(s?105:157,4,312,s?6:3,0); fw_fill(s?237:234,4,312,s?3:6,0); }
  else if(e==21){ cb=CARD; fld(top(0,s)+76,16,290,(char*)a,1,YEL,0); }
  else if(e>14) typed(e);
  else return menu(e,a);
  return 1;
}
