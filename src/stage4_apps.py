# builds the background module, the apps, the menu, the screens and the fonts for the external flash
import json,subprocess,struct,zlib,re,sys,glob,os
from compiler import FW as F0,T,run
L=json.load(open('fw.json')); ABI=L['ABI']
FW=dict(F0); FW.update(fw_enq=0x08013c6c,fw_erase=0x08011ef4,fw_prog=0x080120d8,fw_mode=0x080122b0,fw_af=0x0800f2cc,fw_tone=0x0800f454,fw_tonon=0x0800f514,fw_tonoff=0x0800f4e4,__aeabi_idiv=0x08001158,fw_win=0x0800fcf2,fw_l1=0x08016290,fw_l2=0x080164d4,fw_px=0x08012164,fw_l3=0x08016508)
FW['as_bank']=L['GS']; FW['as_RD']=L['RD']
for k in('status','batt','top','t16','t24','title','quit','meter','clean','image'): FW[k]=L[k]
GT=L['.rodata.GT']
assert not [k for k,v in FW.items() if k[:3]=='fw_' and any(a<=v&~1<b for a,b in json.load(open('free.json')))],'address in reused space'
def app(src,base,mx):
    o=os.path.basename(src)[:-2]
    run(T+'gcc','-mcpu=cortex-m0','-mthumb','-Os','-ffreestanding','-fno-builtin','-fno-jump-tables','-mlong-calls','-fno-tree-loop-distribute-patterns','-fmerge-constants','-fno-common','-w','-c',src,'-o',o+'.o')
    st='.syntax unified\n.thumb\n'+''.join('.global %s\n.type %s,%%function\n.set %s,0x%x\n'%(k,k,k,v|1) for k,v in FW.items())+'.global GT\n.set GT,0x%x\n'%GT
    open('s.s','w').write(st); run(T+'gcc','-mcpu=cortex-m0','-c','s.s','-o','s.o')
    open('l.ld','w').write('SECTIONS{ .t 0x%x : { KEEP(*(.entry)) *(.text*) *(.rodata*) . = ALIGN(4); *(.data*) *(.bss*) *(COMMON) . = ALIGN(4); } /DISCARD/ : { *(.comment) *(.ARM*) *(.note*) } }\n'%(base+16))
    run(T+'ld','-T','l.ld',o+'.o','s.o','-o',o+'.elf'); run(T+'objcopy','-O','binary','-j','.t','--set-section-flags','.t=alloc,load,contents',o+'.elf',o+'.bin')
    c=open(o+'.bin','rb').read(); n=16+len(c); assert n<=mx,(src,n,mx)
    body=struct.pack('<HH4x',n,0x110)+c; return struct.pack('<II',ABI,zlib.crc32(body)^0xffffffff)+body
if __name__=='__main__':
    im={0x171000:app('../apps/bg.c',0x20002c00,2048)}
    for i,s in enumerate(sorted(glob.glob('../apps/[1-7]_*.c'))): im[0x172000+0x1000*i]=app(s.replace('\\','/'),0x20003400,4096)
    for i,s in enumerate(sorted(glob.glob('../apps/m1[3-5]_*.c'))): im[0x17d000+0x1000*i]=app(s.replace('\\','/'),0x20003400,4096)
    im[0x179000]=app('../apps/scr.c',0x20003400,4096)
    f=struct.pack('<I',ABI)+open('../fonts/screen_fonts.bin','rb').read(); assert len(f)<=0x6000
    for i in range(0,len(f),4096): im[0x17a000+i]=f[i:i+4096]
    import menu_text; b=im[0x17c000]; assert len(b)<=0x400; im[0x17c000]=b.ljust(0x400,b'\xff')+menu_text.blob()
    import pickle; pickle.dump(im,open('im.pkl','wb')); print({hex(a):len(b) for a,b in im.items()},'total',sum(map(len,im.values())),'ABI',hex(ABI))
