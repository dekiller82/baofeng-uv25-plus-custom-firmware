import struct
from keystone import *
from kdhx import crypt
B=0x08001000
o=open('orig.kdhx','rb').read(); p=bytearray(crypt(o)); assert len(p)==105400
ks=Ks(KS_ARCH_ARM,KS_MODE_THUMB)
A=lambda s,a: bytes(ks.asm(s,a)[0])
def put(a,old,new):
    i=a-B; assert len(old)==len(new) and p[i:i+len(old)]==old,(hex(a),p[i:i+len(old)].hex(),old.hex()); p[i:i+len(new)]=new
cave=B+len(p)
c=A('''mov r7, lr
ldr r0, [sp, #0x3c]
bl #0x08001212
mov r2, r0
adr r1, fmt
add r0, sp, #0x10
bl #0x08013ce4
adds r0, r5, #5
movs r1, #58
add r2, sp, #0x10
adds r2, #3
ldr r3, [sp, #0xc]
bl #0x0800a1ac
add r2, sp, #0x10
strb r6, [r2, #3]
adds r0, r5, #5
movs r1, #20
ldr r3, [sp, #0xc]
bl #0x0800a1ac
mov r0, r5
movs r1, #114
add r2, sp, #0x2c
movs r3, #0x19
bl #0x0800a724
bx r7
.align 2
fmt: .asciz "%08d"
.align 2''',cave); assert len(c)<72,len(c); p+=c
put(0x08004268,A('bl #0x0800a724',0x08004268),A('bl #0x%x'%cave,0x08004268))
put(0x0800426c,A('b #0x08004204',0x0800426c),A('b #0x0800430c',0x0800426c))
# inactive line: share the identical tail with the active line; the space gained draws the decimal point
assert p[0x0800424e-B:0x08004258-B-4]==p[0x0800430a-B:0x08004314-B-4] and p[0x08004258-B:0x08004268-B]==p[0x08004314-B:0x08004324-B]
d=A('b #0x0800424e',0x0800430a)+A('''ldr r0, [sp, #0xc]
str r0, [sp]
mov r0, r5
adds r0, #16
movs r1, #54
movs r2, #3
movs r3, #2
bl #0x08016068
b #0x08004204''',0x0800430c); n=0x0800432a-0x0800430a; assert len(d)<=n; d+=b'\x00\xbf'*((n-len(d))//2)
p[0x0800430a-B:0x0800432a-B]=d
put(0x08004236,A('movs r2, #0x48',0),A('movs r2, #0x5e',0))   # cleared area left of the name, active line
put(0x080042f2,A('movs r2, #0x20',0),A('movs r2, #0x5e',0)); put(0x080042ec+0,A('uxth r1, r4',0),A('movs r1, #0x14',0))   # same, inactive line
# 0800438c..08004487 rewritten; from 08004488 (channel number) stock
def zone(lit):
    # lit: offsets into the existing literal pool
    return '''push {r0, r1, r2, r4, r5, r6, r7, lr}
sub sp, #0x28
mov r7, r1
mov r4, r2
movs r6, #0
ldr r2, [pc, #%d]
ldrb r0, [r2, #0x1a]
movs r5, #0x3e
ldr r1, [sp, #0x28]
cmp r1, #0
bne inact
cmp r4, #0
bne lineb
cmp r0, #0
bne inact
movs r5, #0x67
b act
lineb: movs r5, #0xb7
cmp r0, #1
beq act
movs r5, #0xc0
inact: movs r1, #3
b go
act: movs r1, #0
go: str r1, [sp, #0xc]
str r6, [sp]
movs r3, #0x11
movs r2, #0xb4
movs r1, #0x36
mov r0, r5
bl #0x08016068
ldr r0, [pc, #%d]
cmp r7, r0
bne mem
movs r1, #0x82
ldr r2, [sp, #0xc]
adds r2, r2, #2
b icon
mem: ldr r0, fnt
add r1, sp, #0x10
movs r2, #16
bl #0x08011f5c
ldr r7, [sp, #0x18]
ldr r1, [sp, #0x1c]
orrs r7, r1
ldr r0, [sp, #0x10]
ldr r1, [sp, #0x14]
orrs r0, r1
beq fok
movs r7, #0
fok: ldr r1, [pc, #%d]
ldrb r2, [r1, #5]
lsls r4, r2, #4
adds r2, r2, #1
adr r1, #%d
add r0, sp, #0x10
bl #0x08013ce4
movs r0, #0xa2
lsls r0, r0, #8
adds r0, r0, r4
add r1, sp, #0x10
adds r1, r1, #3
movs r2, #16
bl #0x08011f5c
ldr r4, [sp, #0x30]
add r0, sp, #0x10
movs r1, #3
loop: ldrb r2, [r0, r1]
subs r2, #0x20
cmp r2, #0x5e
bhi stop
adds r1, r1, #1
cmp r1, #19
blo loop
stop: strb r6, [r0, r1]
ldrb r2, [r0, #3]
cmp r2, #0x20
bls plain
cmp r7, #0
beq plain
movs r2, #0x20
strb r2, [r0, #2]
ldr r1, [pc, #%d]
str r6, [sp]
str r1, [sp, #4]
str r6, [sp, #8]
mov r2, r0
movs r3, #16
movs r1, #0x36
mov r0, r5
bl #0x0800a724
b done
plain: movs r1, #0x80
ldr r2, [sp, #0xc]
adds r2, r2, #1
mov r0, r5
bl #0x0800a4e0
add r2, sp, #0x10
ldr r3, [pc, #%d]
mov r0, r5
ldr r1, [sp, #0xc]
cmp r1, #0
bne small
movs r1, #0xae
bl #0x0800a22c
b done
small: movs r1, #0xa8
bl #0x0800a1ac
b done
icon: mov r0, r5
bl #0x0800a4e0
done: ldr r7, [sp, #0x2c]
b #0x08004488
.align 2
fnt: .word 0xd1f08'''%lit
from capstone import *
md=Cs(CS_ARCH_ARM,CS_MODE_THUMB)
want=[0x08004528,0x08004530,0x0800452c,0x08004534,0x08004530,0x08004530]
def pcs(code):
    r=[]
    for i in md.disasm(code,0x0800438c):
        if '[pc' in i.op_str or i.mnemonic=='adr': r.append((i.address+4)&~3)
    if len(r)==7: del r[1+1]
    return r
q=pcs(A(zone((0,)*6),0x0800438c)); z=A(zone(tuple(w-x for w,x in zip(want,q))),0x0800438c)
room=0x08004488-0x0800438c; print('zone-code',len(z),'of',room); assert len(z)<=room
z+=b'\x00\xbf'*((room-len(z))//2); assert len(z)==room
p[0x0800438c-B:0x08004488-B]=z
open('patched_plain.bin','wb').write(p); e=crypt(bytes(p)); open('patched.kdhx','wb').write(e); assert crypt(e)==bytes(p)
ch=[i for i in range(len(o)) if o[i]!=e[i]]
print('chunks',(len(o)+1023)//1024,(len(e)+1023)//1024,'size',len(e)); 
assert all(0x080042ff>i+B>=0x08004236 or 0x0800430a<=i+B<0x08004488 for i in ch); print('changed within 08004236-08004487:',len(ch),'bytes +',len(c),'appended')
for i in md.disasm(z,0x0800438c): print('%x %s %s'%(i.address,i.mnemonic,i.op_str))
