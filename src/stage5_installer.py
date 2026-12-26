# builds part 1: a temporary firmware that writes the apps to the external flash
# only code that can never run in the installer is replaced; everything the radio needs to start must stay identical
import pickle,struct,sys
from compiler import FW as F0,T,run
from kdhx import crypt
import tracer
from packer import pack
CR=2000
def main():
    B=0x08001000; o=open('plain.bin','rb').read(); p=bytearray(o); im=pickle.load(open('im.pkl','rb'))
    v=struct.unpack('<48I',o[:192]); FW={k:a for k,a in F0.items() if k not in('fw_vfoin','fw_chin','fw_main','fw_fm')}; FW.update(fw_erase=0x08011ef4,fw_prog=0x080120d8,fw_spi=0x08012000,fw_gin=0x0800880c)
    s=tracer.reach([x for x in v[1:] if x]+[0x080010c0,0x08015494,0x08012bc0]+[a for k,a in FW.items() if a>=0x080010c0 and k!='fw_batt'],stop={0x0800ba00,0x08005364})
    assert not tracer.BAD,('unreadable code',[hex(x) for x in tracer.BAD]); assert all(x in s for x in(0x0801241c,0x08011998,0x080119b0,0x08012bc0,0x08003564))
    fr=[];a=0x080010c0
    lit={struct.unpack_from('<I',o,i)[0]&~1 for i in range(0,len(o)-3,4)}      # every word that points into a hole: don't use small holes then
    while a<0x08014480:
        if a in s: a+=2; continue
        b=a
        while b<0x08014480 and b not in s: b+=2
        x=((a+3)&~3)+16; y=(b&~3)-16
        if y-x>=250 or y-x>=80 and not any(a<=q<b for q in lit): fr.append([x,y])
        a=b
    fr+=[[0x08016ce0,0x08017c50]]   # menu tables: not used by anything the installer runs
    fr.sort(key=lambda r:r[0]-r[1]); print('free',sum(b-a for a,b in fr),len(fr))
    code=fr.pop(0); st=code[0]                       # largest hole: the program, what is left of it holds data
    def build(ch,sl):
        f=open('tab.c','w'); f.write('typedef unsigned char u8; typedef unsigned short u16; typedef struct{u16 a,n;} Ch;\n')
        f.write('const Ch CH[]={%s};\nconst u16 SL[%d]={%s};\n'%(','.join('{0x%x,%d}'%((c[0]-0x08000000)>>2,c[1]) for c in ch),len(sl),','.join('%d'%x for x in sl))); f.close()
        for x in('inst','tab'): run(T+'gcc','-mcpu=cortex-m0','-mthumb','-Os','-ffreestanding','-fno-builtin','-fno-jump-tables','-fno-tree-loop-distribute-patterns','-w','-c',{'inst':'../apps/inst.c','tab':'tab.c'}[x],'-o','%s.o'%x)
        open('s.s','w').write('.syntax unified\n.thumb\n'+''.join('.global %s\n.type %s,%%function\n.set %s,0x%x\n'%(k,k,k,a|1) for k,a in FW.items())); run(T+'gcc','-mcpu=cortex-m0','-c','s.s','-o','s.o')
        open('l.ld','w').write('SECTIONS{ .t 0x%x : { KEEP(*(.entry)) *(.text*) *(.rodata*) . = ALIGN(4); } /DISCARD/ : { *(.comment) *(.ARM*) } }\n'%st)
        run(T+'ld','-T','l.ld','inst.o','tab.o','s.o','-o','inst.elf'); run(T+'objcopy','-O','binary','-j','.t','inst.elf','inst.bin'); return open('inst.bin','rb').read()
    data=pack([im[a] for a in sorted(im)]); print('stream',len(data),'of',sum(map(len,im.values())))
    assert sorted(im)==[0x171000+0x1000*k for k in range(15)]
    ch=[];sl=[len(im[a]) for a in sorted(im)]; room=[[code[0]+CR,code[1]]]+fr; chunks=[]; off=0
    while off<len(data):
        r=max(room,key=lambda r:r[1]-r[0]); n=min(len(data)-off,(r[1]-r[0])&~3); assert n>0,('full',len(data)-off)
        ch.append((r[0],n)); chunks.append((r[0],data[off:off+n])); r[0]+=(n+3)&~3; off+=n
    print('still free',sum(r[1]-r[0] for r in room))
    c=build(ch,sl); assert len(c)<=CR,len(c)
    p[st-B:st-B+len(c)]=c
    for a,b in chunks: p[a-B:a-B+len(b)]=b
    from keystone import Ks,KS_ARCH_ARM,KS_MODE_THUMB
    p[0x080124a0-B:0x080124a4-B]=bytes(Ks(KS_ARCH_ARM,KS_MODE_THUMB).asm('bl #0x%x'%st,0x080124a0)[0])
    KEEP=[x for x in s if x-B<len(o) and not 0x080124a0<=x<0x080124a4]; bad=[hex(x) for x in KEEP if p[x-B]!=o[x-B]]; assert not bad,bad[:9]; print(len(KEEP),'needed addresses unchanged')
    assert len(p)==len(o); open('inst_plain.bin','wb').write(p); e=crypt(bytes(p)); assert crypt(e)==bytes(p); open('inst.kdhx','wb').write(e)
    import json; json.dump({'code':[st,st+len(c)],'data':[[a,a+len(b)] for a,b in chunks]},open('inst.json','w')); print('program',len(c),'pieces',len(ch),'size',len(e))

if __name__=='__main__': main()
