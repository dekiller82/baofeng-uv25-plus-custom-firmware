#include "app.h"
#include "ui2.h"
/* main menu (OK): everything that is otherwise behind a key. Hold red = the 9 apps as tiles */
extern void fw_enq(const u32*ev),status(void),batt(void);
#define HOLD(d) (0x40|(d))      /* same as holding a digit */
#define KEYC(c) (0x80|(c))      /* key code of the stock firmware */
#define COLS 0xff
typedef struct{char n[20],h[42]; u8 act,st;} It;      /* the texts are in flash behind the font, see menu_text.py */
#define TXT 0x17c400
static const u8 GS[6]={0,9,18,22,26,30};
SEC void row(It*q,u32 g,u32 i){ fw_flash(TXT+64*(GS[g]+i),q,64); }
static const char M[6][2][24]={{"Scan & find","scan, scope, log"},{"Radio","VFO, power, FM"},{"Position","base, sun, GPS"},{"Emergency","SOS, finder, alarm"},{"Screen","colours, dark, lock"},{"Settings","zones and the rest"}};
static const char N[9][12]={"Finder","Sideband","Range scan","Full watch","Morse","Signal log","Catcher","Sun","Colours"};
static const char C[3][24]={"Normal","Night: red on black","Daylight: dark on white"};
/* shortcut of an action */
SEC const char*sc(u32 a){
  switch(a){
    case HOLD(0): return "hold 0"; case HOLD(1): return "hold 1"; case HOLD(2): return "hold 2"; case HOLD(3): return "hold 3";
    case HOLD(5): return "hold 5"; case HOLD(7): return "hold 7"; case HOLD(9): return "hold 9, also to go back";
    case 7: return "hold 4"; case 8: return "hold 6"; case KEYC(0x1c): return "hold #"; case KEYC(0x1f): return "hold OK";
    case KEYC(0x12): return "red"; case KEYC(0x0a): return "hold 8"; case KEYC(0x17): return "*"; case KEYC(0x18): return "#";
    case KEYC(2): return "hold *, also to unlock"; }
  return 0;
}
SEC const char*state(u32 k){
  u32 v;
  switch(k){
    case 1: return B8(0x20002a03)?"Normal":"Fast"; case 2: v=B8(0x20002a04); break; case 3: v=S->live; break;
    case 4: return B8(0x2000067d+ACT)?"Channels":"VFO"; case 5: return ACT?"B":"A";
    case 6: v=B8(0x20000687+ACT); return v==1?"Low":v?"Medium":"High";
    case 7: v=B8(0x20000680+ACT); if(v==2) return "Talkaround"; break;
    case 8: return B8(0x20000759)?"Transmits!":"Sound only";
    case 9: return !B8(0x20000778)?"GPS is off":POS[0]?"GPS OK":"No GPS fix";
    default: return ""; }
  return v?"On":"Off";
}
static u8 pg,sel,top_,arm;      /* pg 0 = menu, 1..5 = group, 6 = apps, 7 = colors */
SEC u32 cnt(void){ return !pg?6:pg<6?GS[pg]-GS[pg-1]:pg==6?9:3; }
SEC void item(u32 i){
  u32 on=i==sel,x,y; char b[2]; b[0]='1'+i; b[1]=0; cb=on?SEL:CARD;
  if(!pg){ x=4+158*(i&1); y=54+62*(i>>1); round_(y,x,154,58,cb); T(y+5,x+8,b,1,ACC,320); T(y+5,x+26,M[i][0],1,WHT,x+153); T(y+36,x+8,M[i][1],0,on?WHT:SIL,x+153); }
  else if(pg==6){ x=4+105*(i%3); y=54+62*(i/3); round_(y,x,102,58,cb); T(y+5,x+8,b,1,ACC,320); T(y+36,x+8,N[i],0,WHT,x+101); }
  else if(pg==7){ cb=B8(THM)==i?SEL:CARD; round_(62+50*i,8,304,42,cb); T(71+50*i,18,b,1,ACC,320); T(71+50*i,46,C[i],1,WHT,310); }
  else {
    It q; const char*s; char h[48];
    if(i-top_>4) return;
    row(&q,pg-1,i); s=q.st?state(q.st):sc(q.act);
    y=54+28*(i-top_); round_(y,4,312,26,cb); T(y+5,12,b,0,ACC,320); T(y+1,30,q.n,1,WHT,316);
    if(s) fld(y+5,212,98,q.act==KEYC(2)?"hold *":s,0,q.st==8&&s[0]=='T'?RED:q.st?YEL:SIL,1);
    if(on){
      cb=0; fld(200,8,304,arm?"Press OK again to start the alarm":q.st==9&&!B8(0x20000778)?"GPS is off. Turn it on in Settings":q.h,0,arm?RED:WHT,0);
      s=sc(q.act); if(s) fw_sprintf(h,"Shortcut: %s",s); else h[0]=0;
      fld(220,8,304,h,0,GREY,0);
    }
  }
}
SEC void page(u32 p,u32 s){
  u32 i; pg=p; sel=s; arm=0; top_=s>4&&p&&p<6?s-4:0; if(p==7){ fw_area(0); i=S->app; S->app=0; status(); batt(); S->app=i; } fw_fill(50,0,320,190,0); cb=0;
  title(!p?"Menu":p<6?M[p-1][0]:p==6?"Apps":"Colours");
  if(p&&p<6&&cnt()>5) fl(32,200,112,"9 items, scroll",0,SIL,0x0a2c,1);
  for(i=0;i<cnt();i++) item(i);
}
/* next free byte; unknown content is left alone */
SEC void keep(u32 k){
  u32 i; u8 b; for(i=0;i<256;i++){ fw_flash(THF+i,&b,1); if(b==255) break; if((b&0xfc)!=0xa0) return; }
  if(i==256){ fw_erase(THF); i=0; } b=0xa0|k; fw_prog(THF+i,&b,1);
}
SEC u32 act(u32 a,u32*ev){
  if(a==COLS){ page(7,B8(THM)); return 1; }
  if(a==KEYC(3)&&!arm){ arm=1; fw_beep(0); item(sel); return 1; }
  if(a&0x80){ u32 e[2]; e[0]=0; e[1]=a&0x3f; quit(); fw_enq(e); return 1; }
  if(a&0x40){ ev[0]=0x100|a&15; return 0; }       /* the firmware closes the menu and starts the tool */
  return a;
}
SEC u32 pick(u32*ev){
  if(!pg) return sel==5?act(KEYC(0x11),ev):(page(sel+1,0),1);
  if(pg==6) return act(sel==8?COLS:sel==7?15:sel+2,ev);
  if(pg==7){ B8(THM)=sel; keep(sel); fw_beep(4); page(7,sel); return 1; }
  { It q; row(&q,pg-1,sel); return act(q.act,ev); }
}
ENTRY u32 entry(u32 e,u32 a){
  u32*ev=(u32*)a,c,d,o,n=0;
  if(!e){ page(S->f==0x2b?6:0,0); return 1; }
  if(e!=2) return 1;
  c=ev[1]; n=cnt(); o=sel;
  if(c==0x11) return pick(ev);
  if(c==0x10){ d=ev[0]-'1'; if(d>=n) return 1; if(d!=o) arm=0; sel=d; if(pg&&pg<6&&d!=o) page(pg,d); return pick(ev); }
  if(c-0x13<4){
    if(pg==7) return 1;
    arm=0; sel=c<0x15?(o?o-1:n-1):(o+1<n?o+1:0);
    if(pg&&pg<6&&sel-top_>4){ page(pg,sel); return 1; }
    item(o); item(sel); return 1;
  }
  if(c==0x12&&pg&&pg!=6){ page(0,pg<6?pg-1:4); return 1; }
  return 0;
}
