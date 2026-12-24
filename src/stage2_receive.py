import struct
from keystone import *
from capstone import *
from kdhx import crypt
B=0x08001000
o=open('patched_plain.bin','rb').read(); p=bytearray(o)
ks=Ks(KS_ARCH_ARM,KS_MODE_THUMB)
A=lambda s,a: bytes(ks.asm(s,a)[0])
used=[]
def put(a,new,room):
    assert len(new)<=room,(hex(a),len(new),room); new=new+b'\x00\xbf'*((room-len(new))//2)
    p[a-B:a-B+room]=new; used.append((a,a+room))
# 1. receive: every region uses the factory row, without gaps
put(0x08007a0c,A('mov r2, r5\nsubs r2, #0xc\nb #0x08007a24',0x08007a0c),6)
row=0x080166f4-B; assert p[row:row+15].hex()=='010136017401040005200102200260'
p[row+1:row+5]=bytes.fromhex('01360200'); p[row+6:row+10]=bytes.fromhex('04000620'); p[row+11:row+15]=bytes.fromhex('02000300')
r4=0x08016744-B; assert p[r4:r4+5].hex()=='0003500390'; p[r4+1:r4+5]=bytes.fromhex('03000400')
used+= [(row+B,row+B+15),(r4+B,r4+B+5)]
# 2. transmit: regions 1..8 equal; region 0 (Factory) stays stock
for i in range(1,9): p[0x080168a8-B+12*i:0x080168a8-B+12*i+12]=struct.pack('<6H',1360,1740,4000,4800,2200,2250)
used.append((0x080168b4,0x08016914))
# 3. squelch calibration with a clamped index + AM test
cal=A('''push {r3, r4, r5, r6, r7, lr}
ldr r0, l_fc
ldr r1, l_38
ldrb r6, [r0, #0xa]
mov r7, r1
ldrb r5, [r1, r6]
subs r7, #0x14
strh r5, [r7, #4]
ldr r1, [r0]
mov r3, r0
ldrh r0, [r7, #6]
ldr r2, l_400
cmp r1, r2
blo n1
subs r0, #0xff
subs r0, #0x91
movs r1, #10
mov r3, r7
adds r3, #0x2e
b calc
n1: ldr r2, l_300
cmp r1, r2
blo n2
subs r0, #0xff
subs r0, #0x5f
subs r3, #0x10
b five
n2: ldr r2, l_200
cmp r1, r2
blo n3
subs r0, #0xc8
subs r3, #0x20
b five
n3: subs r0, #0x82
cmp r0, #50
bhs #0x0800f28c
mov r3, r7
adds r3, #0x3e
five: movs r1, #5
calc: str r3, [sp]
cmp r0, #0
bge pos
movs r0, #0
pos: bl #0x0800112c
cmp r0, #15
bls idx
movs r0, #15
idx: ldr r2, [sp]
ldrb r0, [r2, r0]
cmp r5, r0
bls #0x0800f29c
subs r1, r5, r0
strh r1, [r7, #4]
ldr r1, l_38
adds r1, #0xd
ldrb r1, [r1, r6]
subs r0, r1, r0
uxtb r4, r0
b #0x0800f29c
.align 2
l_fc: .word 0x200004fc
l_38: .word 0x20000038
l_400: .word 40000000
l_300: .word 30000000
l_200: .word 20000000''',0x0800f1c0)
pred=0x0800f1c0+len(cal); assert pred%4==0
am=A('''push {lr}
ldr r1, k
bl #0x0800112c
ldr r1, bw
ldrb r1, [r1, #6]
subs r0, #108
cmp r0, #28
blo y
cmp r1, #0
bne n
subs r0, #117
cmp r0, #175
bhs n
y: movs r0, #1
pop {pc}
n: movs r0, #0
pop {pc}
.align 2
k: .word 100000
bw: .word 0x2000067c''',pred)
print('cal',len(cal),'am',len(am),'van',0x0800f28c-0x0800f1c0)
put(0x0800f1c0,cal+am,0x0800f28c-0x0800f1c0)
# 4. choose AM/FM on receive
put(0x0800dfe4,A('''ldr r0, l
ldrb r1, [r0, #1]
cmp r1, #0xb
beq fm
adds r0, #0x1d
bl #0x08001212
bl #0x%x
b go
fm: movs r0, #0
go: bl #0x0800e0a0
pop {r4, pc}
.align 2
l: .word 0x200005f0'''%pred,0x0800dfe4),0x0800e018-0x0800dfe4)
# 5. AM icon
put(0x08005cfc,A('''mov r0, r5
bl #0x08001212
movs r6, #0xff
adds r6, #0x19
bl #0x%x
cmp r0, #0
beq #0x08005d7e'''%pred,0x08005cfc),0x08005d10-0x08005cfc)
assert len(p)==len(o); d=[i+B for i in range(len(p)) if p[i]!=o[i]]
assert all(any(a<=x<b for a,b in used) for x in d); print('changed',len(d),'bytes')
open('v3_plain.bin','wb').write(p); e=crypt(bytes(p)); open('v3.kdhx','wb').write(e); assert crypt(e)==bytes(p); print('size',len(e),'chunks',(len(e)+1023)//1024)
md=Cs(CS_ARCH_ARM,CS_MODE_THUMB)
for a,b in ((0x08005cfc,0x08005d10),(0x08007a0c,0x08007a12),(0x0800dfd4,0x0800e014),(0x0800f1c0,0x0800f28c)):
    for i in md.disasm(bytes(p[a-B:b-B]),a): print('%x %s %s'%(i.address,i.mnemonic,i.op_str))
