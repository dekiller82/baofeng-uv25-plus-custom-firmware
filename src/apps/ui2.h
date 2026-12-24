/* shared by the background module and the screens: field in the smooth font */
#define FNT 0x17a000
#define SCRF 0x179000
#define CARD 0x10e5
#define CRD2 0x0862
#define LINE 0x2146
#define DGR 0x8c71
#define SIL 0xc638
#define SEL 0x0a53
typedef struct{u16 y,x,w; const char*s; u16 fg,bg; u8 f,right;} Fld;
extern void fw_win(u32 x0,u32 x1,u32 y0,u32 y1),fw_l1(void),fw_l2(void),fw_px(u32 c),fw_l3(void);
extern u32 as_bank(u32 z,u32 slot),top(u32 a,u32 slot);
