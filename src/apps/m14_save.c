#include "app.h"
#include "ui2.h"
/* save a found frequency (S->f) as a channel: bank, free spot, name, check.
   Only writes to a spot that is completely empty (32 x FF); never erases anything. */
#define TXOK(f) (((u32(*)(u32))0x08003021)(f)&255)
static u32 f,tf,tn; static u8 st,bk,sp,ok,nd,dg,nl,lk,tc,cs,tx,wide; static char nm[13];
static const char MT[10][6]={" 0","1.-/","ABC2","DEF3","GHI4","JKL5","MNO6","PQRS7","TUV8","WXYZ9"};
#define AT(k,i) (3200*(k)+32*(i))
SEC u32 blank(u32 k,u32 i){ u8 b[32]; u32 j; fw_flash(AT(k,i),b,32); for(j=0;j<32;j++) if(b[j]!=255) return 0; return 1; }
SEC u32 nfree(u32 k){ u32 i,n=0; for(i=0;i<100;i++) n+=blank(k,i); return n; }
SEC void bname(char*b,u32 k){ fw_flash(0xa200+16*k,b,16); clean(b,(u8*)b,16); if((u8)b[0]<=32) fw_sprintf(b,"Zone %d",k+1); }
SEC void line(u32 y,const char*k,const char*v,u32 c){ fl(y,8,64,k,0,DGR,0,0); fl(y-5,74,238,v,1,c,0,0); }
SEC void foot(const char*a,const char*b){ fw_fill(204,0,320,1,LINE); fl(212,8,150,a,0,ACC,0,0); fl(212,160,152,b,0,DGR,0,1); }
SEC void fline(void){ char b[32]; fs(b,f); fl(32,190,122,b,0,WHT,0x0a2c,1); }
SEC void banks(void){
  char b[24]; u32 i,k,n,o=bk<3?0:bk>7?5:bk-2;
  for(i=0;i<5;i++){ k=o+i; n=nfree(k); cb=k==bk?SEL:CRD2; fw_fill(56+29*i,8,304,28,cb); bname(b,k); T(58+29*i,16,b,1,n?WHT:DGR,220); fw_sprintf(b,n?"%d free":"full",n); fld(62+29*i,222,80,b,0,n?GRN:RED,1); if(k==bk) ok=n; }
}
/* look at spot 0..99 */
SEC void spot(void){
  char b[24]; u8 r[32]; ok=blank(bk,sp);
  fw_sprintf(b,"CH %03d",sp+1); line(100,"Spot",b,ok?WHT:RED);
  if(ok) line(130,"","Empty",GRN); else { fw_flash(AT(bk,sp),r,32); clean(b,r+20,12); line(130,"In use",b[0]?b:"(no name)",RED); }
}
SEC void next(u32 up){ u32 i; for(i=0;i<100;i++){ sp=(sp+(up?1u:99u))%100u; if(blank(bk,sp)) break; } spot(); }
SEC u32 dup(void){ u32 i; u8 r[4],q[4]; u32 v=f; for(i=0;i<4;i++){ q[i]=v%10|v/10%10<<4; v/=100; } for(i=0;i<100;i++){ fw_flash(AT(bk,i),r,4); if(*(u32*)r==*(u32*)q) return i+1; } return 0; }
SEC void name(void){
  char b[20]; u32 i; for(i=0;i<nl;i++) b[i]=nm[i]; b[i]=lk?0:'_'; b[i+1]=0; if(nl>11) b[12]=0;
  round_(80,8,304,40,CARD); cb=CARD; T(88,18,b,1,ACC,310); fl(130,8,80,cs?"abc":"ABC",0,YEL,0,0);
}
SEC void sum(void){
  char b[24]; fs(b,f); line(62,"Freq",b,WHT); bname(b,bk); line(88,"Bank",b,WHT); fw_sprintf(b,"CH %03d",sp+1); line(114,"Spot",b,WHT); line(140,"Name",nm,ACC);
  fl(166,8,150,wide?"2  Wide":"2  Narrow",0,YEL,0,0); fl(166,160,152,tx?"1  Transmit ON":"1  Transmit off",0,tx?RED:YEL,0,0);
}
SEC void show(u32 s){
  char b[24]; u32 i; st=s; title(s==4?"Saved":"Save channel"); fline();
  if(!s){ foot("OK = choose","BACK = stop"); banks(); }
  if(s==1){ bname(b,bk); line(65,"Bank",b,WHT); for(sp=0;sp<99&&!blank(bk,sp);sp++); spot(); nd=0;
    i=dup(); if(i){ fw_sprintf(b,"Already here as CH %03d",i); t16(160,8,b,0,YEL); } t16(182,8,"up/down = next empty, or type 3 digits",0,GREY); foot("OK","BACK"); }
  if(s==2){ t16(60,8,"Name (empty = frequency)",0,GREY); t16(150,8,"2 = A   22 = B   222 = C   0 = space",0,GREY); t16(170,8,"* = capitals / small     # = delete",0,GREY); name(); foot("OK","BACK"); }
  if(s==3){ sum(); foot("OK = SAVE","BACK"); }
}
SEC u32 store(void){
  u8 r[32],q[32]; u32 i,v=f,w=tf;
  if(!blank(bk,sp)) return 0;
  for(i=0;i<32;i++) r[i]=i<16?0:255;
  for(i=0;i<4;i++){ r[i]=v%10|v/10%10<<4; r[4+i]=tx?w%10|w/10%10<<4:255; v/=100; w/=100; }
  if(tx){ r[10]=tn; r[11]=tn>>8; }
  r[15]=4|wide<<6; for(i=0;nm[i]&&i<12;i++) r[20+i]=nm[i];
  fw_prog(AT(bk,sp),r,32); fw_flash(AT(bk,sp),q,32); for(i=0;i<32;i++) if(q[i]!=r[i]) return 0;
  ((void(*)(void))0x0800779d)();                  /* count the zones in use again: first channel in an empty zone */
  B8(0x20002a0f)=255;                             /* have the channel list read again */
  return 1;
}
SEC void type(u32 d){
  const char*m=MT[d]; u32 n;
  if(lk==d+1){ dg++; } else { if(nl>11){ fw_beep(7); return; } nl++; dg=0; lk=d+1; }
  for(n=0;m[n];n++); n=(u8)m[dg%n]; if(cs&&n>='A') n|=32; nm[nl-1]=n; nm[nl]=0; tc=90; name();
}
SEC u32 key(u32*ev){
  u32 c=ev[1],d=ev[0]-'0',i;
  if(c==0x2b||(c==0x12&&!st)) return 0;
  if(st==4){ ev[1]=0x12; return 0; }      /* done: any key closes */
  if(st==5){ show(1); return 1; }
  if(c==0x12){ show(st-1); return 1; }
  if(c==0x11){
    if(st<2&&!ok){ fw_beep(7); return 1; }
    if(st<2){ if(st){ lk=0; for(nl=0;nm[nl];nl++); } show(st+1); return 1; }
    if(st==2){ lk=0; while(nl&&nm[nl-1]==32) nl--; nm[nl]=0; if(!nl) fs(nm,f); show(3); return 1; }
    if(store()){ show(4); bname(nm+0,bk); t24(90,8,nm,WHT); { char b[16]; fw_sprintf(b,"CH %03d",sp+1); t24(120,8,b,GRN); } fw_beep(4); }
    else { fw_fill(56,0,320,148,0); t24(90,8,"Not saved",RED); t16(125,8,"This spot can't be used. Choose another one.",0,GREY); fw_beep(7); st=5; }
    return 1; }
  if(!st){ if(c-0x13<4){ bk=(bk+(c<0x15?9u:1u))%10u; banks(); } return 1; }
  if(st==1){
    if(c-0x13<4){ nd=0; next(c<0x15); return 1; }
    if(c!=0x10) return 1;
    { static u16 v; char b[8]; v=nd?v*10+d:d; if(++nd<3){ fw_sprintf(b,"CH %d_",v); line(100,"Spot",b,ACC); line(130,"","",WHT); ok=0; return 1; } nd=0; if(v-1>99u){ fw_beep(7); v=1; } sp=v-1; spot(); }
    return 1; }
  if(st==2){
    if(c==0x17){ cs^=1; lk=0; name(); }
    else if(c==0x18){ if(nl) nm[--nl]=0; lk=0; name(); }
    else if(c==0x10&&d<10) type(d);
    return 1; }
  if(c==0x10&&d==1){ if(!TXOK(tf)){ fw_beep(7); fl(186,8,304,"Transmit is blocked on this frequency",0,RED,0,0); } else { tx^=1; sum(); } }
  if(c==0x10&&d==2){ wide^=1; sum(); }
  return 1;
}
ENTRY u32 entry(u32 e,u32 a){
  if(!e){ u32*h=(u32*)0x200045c0; f=tf=S->f; tx=0; tn=0; nm[0]=0;
    if(h[0]==0x52505452&&h[1]==f){ tf=h[2]; tn=h[3]; for(tx=0;tx<12;tx++) nm[tx]=((u8*)(h+4))[tx]; nm[12]=0; tx=tf!=f&&TXOK(tf); } h[0]=0;      /* repeater from an extra app */
     cs=0; bk=as_bank(0,ACT); wide=!(f-44600000<20000); show(0); }
  else if(e==1){ if(tc&&!--tc&&lk){ lk=0; if(st==2) name(); } fw_light(); }
  else if(e==2) return key((u32*)a);
  return 1;
}
