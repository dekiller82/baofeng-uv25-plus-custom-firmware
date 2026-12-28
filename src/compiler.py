# compiles ui.c and links every function into its own free hole in the firmware

import subprocess,re,os
T=os.environ.get('ARM_GCC','arm-none-eabi-')   # prefix, e.g. C:/gcc-arm/bin/arm-none-eabi-
def run(*a):
    r=subprocess.run(a,capture_output=True,text=True)
    if r.stderr.strip(): print(r.stderr[:3000])
    if r.returncode: raise SystemExit('failed '+a[0])
    return r.stdout
FW=dict(fw_voice2=0x0801376c,fw_disp=0x0800e858,fw_scoff=0x08010bbc,fw_main=0x08006b78,fw_fm=0x08006d30,fw_parse=0x0800cf34,fw_erase=0x08011ef4,fw_digs=0x080052c0,fw_vfoin=0x080134d4,fw_chin=0x08002c24,fw_rd=0x0800f094,fw_wr=0x0800f550,fw_path=0x0800df0c,fw_mode=0x080122b0,fw_gpage=0x08004aa0,fw_prog=0x080120d8,fw_fill=0x08016068,fw_text=0x0800a724,fw_mono=0x0801619c,fw_sprintf=0x08013ce4,fw_get32=0x08001212,fw_put32=0x08001226,fw_flash=0x08011f5c,fw_bigfreq=0x08004548,fw_menu=0x0800ab4c,fw_eb=0x08005124,fw_ef=0x080052c0,fw_foot=0x08005a4c,fw_area=0x08003848,fw_lock=0x08005ee8,fw_gps=0x08005e74,fw_batt=0x08003f98,fw_radio=0x0800e958,fw_wake=0x0800e774,fw_light=0x0800a110,fw_entry0=0x080037d0,fw_vfo1=0x08002534,fw_vfo2=0x0801348c,fw_rssi=0x0800dea0,fw_band=0x08002fa4,fw_tune=0x0800ea80,fw_rxon=0x0800f14c,fw_pic=0x0801622a,fw_ms=0x08003de8,fw_us=0x08003e04,fw_amp=0x08011ce4,fw_grn=0x0800ace0,fw_red=0x0800ad2c,fw_beep=0x080020f4,fw_bl=0x0800ab20,fw_gset=0x08008822,fw_gclr=0x0800881e,memcpy=0x08001188,__aeabi_uidiv=0x0800112c,__aeabi_uidivmod=0x0800112c)
def compile():
    run(T+'gcc','-mcpu=cortex-m0','-mthumb','-Os','-ffreestanding','-fno-builtin','-fno-jump-tables','-ffunction-sections','-fdata-sections','-fno-tree-loop-distribute-patterns','-fmerge-constants','-fno-common','-w','-c','../ui.c','-o','ui.o')
    d={}
    for l in run(T+'objdump','-h','ui.o').splitlines():
        m=re.match(r'\s*\d+ (\.(?:text|rodata)\S*)\s+([0-9a-f]{8}).*2\*\*(\d)',l)
        if m and int(m[2],16): d[m[1]]=(int(m[2],16),1<<int(m[3]))
    return d
def link(pl,ext):
    s='SECTIONS{\n'
    for i,(n,a) in enumerate(pl.items()): s+=' o%d 0x%x : { *(%s) }\n'%(i,a,n)
    s+=' /DISCARD/ : { *(.comment) *(.ARM*) *(.text) *(.data) *(.bss) }\n}\n'; open('l.ld','w').write(s)
    st='.syntax unified\n.thumb\n'
    for k,v in {**FW,**ext}.items(): st+='.global %s\n.type %s,%%function\n.set %s,0x%x\n'%(k,k,k,v|1)
    open('s.s','w').write(st); run(T+'gcc','-mcpu=cortex-m0','-c','s.s','-o','s.o')
    run(T+'ld','-T','l.ld','ui.o','s.o','-o','ui.elf')
    b={}
    for i,n in enumerate(pl): run(T+'objcopy','-O','binary','-j','o%d'%i,'ui.elf','x.bin'); b[n]=open('x.bin','rb').read()
    sym={}
    for l in run(T+'nm','ui.elf').splitlines():
        a,t,n=l.split()
        if t in'Tt' and n not in FW and n not in ext: sym[n]=int(a,16)&~1
    return b,sym
