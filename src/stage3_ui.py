import struct,re
from keystone import *
from kdhx import crypt
B=0x08001000; o=open('v3_plain.bin','rb').read(); p=bytearray(o); ks=Ks(KS_ARCH_ARM,KS_MODE_THUMB)
from capstone import Cs,CS_ARCH_ARM,CS_MODE_THUMB
_md=Cs(CS_ARCH_ARM,CS_MODE_THUMB)
def A(s,a):
    # refuse anything that is not a Cortex-M0 instruction
    c=bytes(ks.asm(s,a)[0])
    for i in _md.disasm(c,a):
        assert i.size==2 or i.mnemonic=='bl' or i.mnemonic[-2:]!='.w',(hex(i.address),i.mnemonic,i.op_str)
        assert i.mnemonic not in('cbz','cbnz') and not i.mnemonic.startswith('it'),i.mnemonic
    return c
FREE=[(0x0801a6e0,0x0801a88c),(0x0801a46c,0x0801a4c4),(0x0801abb8,0x0801abfc),(0x08007b90,0x08007c06),(0x080025bc,0x08002604),(0x08002608,0x0800263c),(0x08005b44,0x08005b7a),(0x08005af8,0x08005b1a),(0x080051b8,0x080051dc),(0x08007328,0x08007348),(0x080050dc,0x080050f6),(0x080050b4,0x080050cc),(0x08007268,0x08007280)]
import menus
fr,used=menus.compact(p,o,B); FREE=[f for f in FREE if f[0]!=0x0801a46c]+fr
FREE+=[(0x080040f0,0x08004548),(0x080045bc,0x080045fc),(0x08004674,0x08004770),(0x080059dc,0x08005a4c),(0x08005c58,0x08005e74),(0x08005f28,0x080060e4),(0x08006118,0x08006234),(0x0800a178,0x0800a22c),(0x0800a4e0,0x0800a5e4),(0x08005364,0x08005474),(0x0800bdc4,0x0800bdd8),(0x0800bf54,0x0800bf68),(0x08004632,0x08004642),(0x08005abc,0x08005ace),(0x08008b2c,0x08008b3c),(0x0800bc44,0x0800bc54),(0x08005bbc,0x08005bcc),(0x08005bd4,0x08005be4),(0x0800bc90,0x0800bc9c),(0x0800bf80,0x0800bf8c),(0x08004668,0x08004674),(0x0800925c,0x08009268),(0x08009424,0x08009430),(0x08004004,0x080040ac),(0x08004ed4,0x08004ee0),(0x0800bdfc,0x0800be0c),(0x08012404,0x08012414)]
FREE+=[(0x08013940,0x08013c6c),(0x08007354,0x08007390),(0x08016bac,0x08016bd4)] # stock NOAA screen (US weather radio)
import compiler as cbuild; print('menu block free',[(hex(a),b-a) for a,b in fr])
def put(a,s,room):
    c=A(s,a); assert len(c)<=room,(hex(a),len(c),room); c+=b'\x00\xbf'*((room-len(c))//2); p[a-B:a-B+room]=c; used.append((a,a+room))
C={}
P='0x20002a00'
C['GS']='''push {r1, r2, r3, lr}
b gs
.global GG
GG: push {r1, r2, r3, lr}
ldr r1, =0x2000065c
ldrb r1, [r1, #0x1a]
gs: ldr r2, =0x20000768
ldrb r0, [r2, #5]
cmp r1, #0
beq out
ldrb r1, [r2, #10]
subs r1, #1
cmp r1, #9
bhi out
ldrb r3, [r2, #7]
lsls r3, r3, #8
ldrb r2, [r2, #6]
orrs r3, r2
lsrs r3, r1
lsls r3, r3, #31
beq out
mov r0, r1
out: pop {r1, r2, r3, pc}'''
C['GL']='''push {r1, r2, lr}
bl {G}
ldr r1, =0x20002a00
strb r0, [r1, #15]
pop {r1, r2, pc}'''
C['G1']='''push {r0, r2, lr}
bl {G}
mov r1, r0
ldr r2, =0x20002a00
movs r0, #0xff
strb r0, [r2, #15]
pop {r0, r2, pc}'''

C['SB']='''ldr r0, =0x2000065c
ldrb r0, [r0, #0x1a]
cmp r0, #0
beq a
adds r4, #1
strb r4, [r7, #10]
b c
a: strb r4, [r7, #5]
c: ldr r0, =0x080105b3
bx r0'''
C['EN']='''push {r0, r1, lr}
bl {G}
ldr r1, =0x20002a00
ldrb r1, [r1, #15]
cmp r0, r1
beq k
bl #0x080029c0
k: pop {r0, r1}
lsrs r3, r0, #3
lsls r0, r0, #0x1d
pop {pc}'''
C['ES']='''push {lr}
bl #0x08006b78
movs r0, #0
movs r1, #0
bl #0x08002f4c
movs r1, #1
movs r0, #0
bl #0x08011674
lsrs r0, r0, #8
beq a
bl {CL}
a: pop {pc}'''
C['LG']='''push {lr}
movs r3, #0
strb r3, [r1, #8]
bl #0x08001188
pop {pc}'''
C['BQ']='''push {r1, lr}
ldr r0, =0x20000748
ldrb r0, [r0, #6]
ldr r1, =0x20002a00
ldrb r1, [r1, #4]
cmp r1, #0
beq a
movs r0, #0
a: pop {r1, pc}'''
C['VO']='''ldr r2, =0x20002a00
ldrb r2, [r2, #4]
cmp r2, #0
bne z
ldr r2, =0x20000748
ldrb r2, [r2, #7]
bx lr
z: movs r2, #0
bx lr'''
C['V1']='''push {r2, lr}
bl {VO}
mov r1, r2
ldr r0, =0x20000748
pop {r2, pc}'''
C['DK']='''ldr r1, =0x20002a00
ldrb r1, [r1, #4]
ldr r0, =0x20000638
ldrb r0, [r0]
orrs r0, r1
bx lr'''
C['BL']='''ldr r1, =0x20002a00
ldrb r1, [r1, #4]
cmp r1, #0
beq a
movs r0, #0
a: movs r2, #9
ldr r1, =0x20000630
bx lr'''
C['LED']='''ldr r1, =0x20002a00
ldrb r1, [r1, #4]
cmp r1, #0
beq a
movs r0, #0
a: mov r1, r0
movs r5, #0
bx lr'''
C['PS']='''ldr r1, =0x20002a00
ldrb r1, [r1, #4]
lsls r1, r1, #3
adds r1, #8
strh r1, [r2, #0x36]
bx lr'''
C['W']='''ldr r0, =0x200005f0
ldrb r0, [r0, #1]
cmp r0, #3
bne o
ldr r0, =0x20002a00
ldrb r0, [r0, #3]
cmp r0, #0
bne o
ldr r0, =0x2000067c
ldrb r0, [r0, #1]
cmp r0, #1
bne o
bx lr
o: ldr r0, =0x080033f9
bx r0'''

C['K']='''push {r4, lr}
str r6, [r4]
ldr r1, [r5, #4]
ldr r0, =0x08016754
ldrb r0, [r0, r1]
bl {hold}
movs r0, #0xff
pop {r4, pc}'''
C['KH']='''push {r4, lr}
mov r4, r0
bl {key}
cmp r0, #0
beq n
pop {r4, pc}
n: mov r0, r4
bl #0x08013c6c
pop {r4, pc}'''
C['RD']='''push {r4, lr}
ldr r0, =0x200005f0
ldrb r0, [r0, #1]
cmp r0, #0
bne out
bl #0x080050f8
out: pop {r4, pc}'''
# r0 of 8008918 = bearing in degrees, keep it for the base screen
C['BR']='''ldr r1, =0x20002bae
strh r0, [r1]
mov r1, r0
movs r0, #0xff
bx lr'''
C['H']='''push {r4, r5, r6, lr}
bl {tick}
ldr r4, =0x20002a00
ldr r5, =0x200005f0
ldrb r6, [r5, #1]
nb: cmp r6, #3
bne out
ldrb r0, [r4, #3]
cmp r0, #0
bne out
ldr r0, =0x2000067c
ldrb r0, [r0, #1]
cmp r0, #1
bne out
ldr r6, =0x200001f0
ldrb r0, [r6]
cmp r0, #1
bne out
mov r1, r5
adds r1, #0x20
ldrb r0, [r1, #6]
cmp r0, #3
bne zr
bl #0x0800deb0
cmp r0, #1
beq sg
ldrb r0, [r4, #6]
cmp r0, #0
bne go
ldrb r0, [r4, #5]
adds r0, #1
strb r0, [r4, #5]
cmp r0, #4
blo out
go: bl {U}
b zr
sg: ldrb r0, [r4, #6]
cmp r0, #0
beq out
movs r1, #0
strb r1, [r4, #6]
bl #0x08002bcc
bl #0x08005674
movs r0, #2
strh r0, [r6, #2]
zr: movs r0, #0
strb r0, [r4, #5]
out: pop {r4, r5, r6, pc}'''
# r4=state, r5=200005f0, r6=200001f0 (preserved)
C['U']='''push {r4, r5, r6, r7, lr}
sub sp, #12
ldr r7, =0x2000065c
movs r0, #3
str r0, [sp, #8]
lp: ldrb r1, [r4, #7]
adds r1, #1
strb r1, [r4, #7]
lsls r1, r1, #27
beq full
ldrh r0, [r7, #0x38]
movs r1, #1
ldrb r2, [r6, #1]
cmp r2, #1
bne bk
bl #0x08011674
b gt
bk: bl #0x08011634
gt: mov r5, r0
lsrs r1, r0, #8
bne full
bl {G}
movs r1, #100
muls r0, r1, r0
adds r0, r0, r5
lsls r0, r0, #5
add r1, sp, #4
movs r2, #4
bl #0x08011f5c
bl {BCD}
bl {RS}
cmp r0, #0
bne full
strh r5, [r7, #0x38]

qt: movs r0, #1
strb r0, [r4, #6]
movs r0, #2
strh r0, [r6, #2]
ldr r0, [sp, #8]
subs r0, #1
str r0, [sp, #8]
bne lp
bl {SP}
b out
full: movs r0, #0
strb r0, [r4, #6]
strh r0, [r6, #2]
subs r6, #2
strb r0, [r6]
bl #0x08010b64
out: add sp, #12
pop {r4, r5, r6, r7, pc}
'''
C['SP']='''push {r4, lr}
sub sp, #16
ldrh r4, [r7, #0x38]
bl {G}
movs r1, #100
muls r0, r1, r0
adds r0, r0, r4
lsls r0, r0, #5
adds r0, #20
mov r1, sp
movs r2, #12
bl #0x08011f5c
mov r0, r4
mov r1, sp
bl {scanpill}
add sp, #16
pop {r4, pc}'''
C['RS']='''push {r4, r5, r6, lr}
mov r4, r0
ldr r6, =0x2000067c
ldrb r5, [r6, #0x1e]
bl #0x08002fa4
movs r0, #0
bl #0x0800f14c
ldr r0, =0x200004fc
str r4, [r0]
mov r0, r4
bl #0x0800ea80
bl #0x0800f1c0
ldrb r0, [r6, #0x1e]
movs r1, #1
eors r5, r0
lsls r5, r5, #31
bl #0x0800df0c
movs r0, #1
bl #0x0800f14c
movs r0, #125
lsls r0, r0, #4
lsrs r5, r5, #19
adds r0, r0, r5
bl #0x08003e04
movs r0, #0x78
bl #0x0800f094
lsrs r5, r0, #8
bl #0x0800dea0
adds r0, #8
cmp r0, r5
sbcs r0, r0
adds r0, #1
pop {r4, r5, r6, pc}'''
C['BCD']='''push {r4, r5, lr}
movs r0, #0
movs r1, #3
add r4, sp, #16
l: ldrb r2, [r4, r1]
lsrs r3, r2, #4
movs r5, #6
muls r3, r5, r3
subs r2, r2, r3
movs r3, #100
muls r0, r3, r0
adds r0, r0, r2
subs r1, #1
bpl l
pop {r4, r5, pc}'''

C['SF']='''push {r3, r5, lr}
ldrb r5, [r4, r3]
ands r5, r2
beq o
bl {SI}
ands r0, r2
beq o
movs r5, #0
o: mov r0, r5
pop {r3, r5, pc}'''
# r3=byte index -> r1=address in the skip list of the current zone, r0=value
C['SI']='''push {lr}
bl {G}
movs r1, #13
muls r0, r1, r0
adds r0, r0, r3
ldr r1, =0x20002a20
adds r1, r1, r0
ldrb r0, [r1]
pop {pc}'''
C['CL']='''push {lr}
movs r1, #130
ldr r0, =0x20002a20
bl #0x080011ba
pop {pc}'''
C['SK']='''push {r3, r6, r7, lr}
cmp r0, #0x10
bne bad
ldrb r0, [r4]
cmp r0, #1
beq bad
ldr r6, =0x2000067c
ldrb r0, [r6, #1]
cmp r0, #1
bne bad
subs r6, #0x20
ldrh r0, [r6, #0x38]
lsrs r3, r0, #3
movs r7, #7
ands r7, r0
movs r2, #1
lsls r2, r7
mov r7, r2
bl {SI}
orrs r0, r7
strb r0, [r1]
mov r2, r1
str r2, [sp]
ldrh r0, [r6, #0x38]
movs r1, #1
bl #0x08011674
lsrs r0, r0, #8
bne un
pop {r3, r6, r7}
pop {r0}
ldr r0, =0x0800c617
bx r0
un: ldr r1, [sp]
ldrb r0, [r1]
eors r0, r7
strb r0, [r1]
bad: movs r0, #0
bl #0x080020f4
pop {r3, r6, r7, pc}'''
C['TA']='''push {r0, r1, r2, r3, lr}
mov r1, sp
movs r0, #18
bl {ov}
cmp r0, #0
beq o
add sp, #16
pop {pc}
o: ldr r0, [sp, #16]
mov lr, r0
pop {r0, r1, r2, r3}
add sp, #4
push {r0, r1}
ldr r0, =0x0800a725
str r0, [sp, #4]
pop {r0, pc}'''
C['TB']='''push {r0, r1, r2, r3, lr}
mov r1, sp
movs r0, #18
bl {ov}
cmp r0, #0
beq o
add sp, #16
pop {pc}
o: ldr r0, [sp, #16]
mov lr, r0
pop {r0, r1, r2, r3}
add sp, #4
push {r0, r1}
ldr r0, =0x0800a5e5
str r0, [sp, #4]
pop {r0, pc}'''
C['HF']='''push {r4, lr}
bl #0x0800fcf2
ldr r0, [sp, #0x20]
bl {tc}
str r0, [sp, #0x20]
pop {r4, pc}'''
C['HM']='''push {r4, lr}
bl #0x0800fcf2
ldr r0, [sp, #0x34]
bl {tc}
str r0, [sp, #0x34]
ldr r0, [sp, #0x38]
bl {tc}
str r0, [sp, #0x38]
pop {r4, pc}'''
C['PX']='''push {r4, lr}
bl {tc}
bl #0x08012164
pop {r4, pc}'''
C['DT']='''mov r0, r4
bl {gdate}
movs r0, #0
ldr r1, =0x0800d279
bx r1'''
# VFO input 87.5-108 MHz is broadcast, so use the separate FM radio on that station. Doesn't return to 134d4 (same stack)
C['FR']='''ldr r1, =8750000
subs r1, r0, r1
ldr r2, =2050000
cmp r1, r2
bhs n
ldr r1, =10000
bl #0x0800112c
ldr r1, =0x200001c0
strh r0, [r1, #2]
bl #0x08006d30
pop {r3, r4, r5, r6, r7, pc}
n: ldr r1, =0x08002fa5
bx r1'''
# measure and place
FIX={'G':None}
def size(n,L,a=0x08010000):
    s=C[n]
    for k,v in L.items(): s=s.replace('{%s}'%k,'#0x%x'%v if '=\x7b'+k not in s else '0x%x'%v)
    s=s.replace('=#0x','=0x').replace('.global GG\n','')
    return A(s,a)
def sub(n,L,a):
    s=C[n].replace('.global GG\n','')
    for k,v in L.items(): s=s.replace('{%s}'%k,'#0x%x'%v)
    return A(s,a)
CS=cbuild.compile()   # name -> (size, alignment)
EXT=['lkd','nosc','nogp','nofm','nosh','noch','nofr','notx','cfg','go','tick','hold','key','scanpill','ov','tc','gdate']
dummy={k:0x08010000 for k in list(C)+['G']+EXT}
sz={n:len(sub(n,dummy,0x08010000)) for n in C}; asmn=list(sz)
for n,(k,al) in CS.items(): sz[n]=k
print('totaal',sum(sz.values()),'C',sum(k for k,_ in CS.values()),'vrij',sum(b-a for a,b in FREE))
L={}; free=[[a,b] for a,b in FREE]; miss=[]
AL={n:(CS[n][1] if n in CS else 4) for n in sz}; up=lambda x,a:(x+a-1)&~(a-1)      # byte tables may sit at any address
for n in sorted(sz,key=lambda n:-sz[n]):
    c=[f for f in free if f[1]-up(f[0],AL[n])>=sz[n]]
    if not c: miss.append((n,sz[n])); continue
    f=min(c,key=lambda f:f[1]-f[0]); L[n]=up(f[0],AL[n])
    if L[n]>f[0]: free.append([f[0],L[n]])
    f[0]=L[n]+sz[n]
print('over',sorted([f[1]-f[0] for f in free if f[1]>f[0]])[::-1])
if miss: print('DOES NOT FIT',miss,sum(k for _,k in miss)); print(sorted(CS.items(),key=lambda x:-x[1][0])); raise SystemExit(1)
L['G']=L['GS']+4; import json; json.dump(FREE,open('free.json','w'))
import zlib
ABI=0x55560000|zlib.crc32(repr(sorted((k,L[k]) for k in CS)).encode())&0xffff|1; L['ABI']=ABI
blob,sym=cbuild.link({n:L[n] for n in CS},{'ABI_':ABI-1,'as_bank':L['GS'],'as_RD':L['RD'],'as_CL':L['CL'],'fw_text':L['TA']})
for n in CS: p[L[n]-B:L[n]-B+len(blob[n])]=blob[n]
for k in sym: L[k]=sym[k]
print({k:hex(v) for k,v in L.items()})
for n in asmn:
    c=sub(n,L,L[n]); assert len(c)==sz[n],(n,len(c),sz[n]); p[L[n]-B:L[n]-B+len(c)]=c
for a,b in FREE: used.append((a,b))
J=lambda n:'bl #0x%x'%L[n]
# language
put(0x08007cb6,J('LG'),4); put(0x080102fa,'nop',2)
# zones
put(0x080029c2,J('GL')+'\nmovs r1, #0x19',6)
put(0x0800777a,J('G1')+'\nmovs r2, #0x19',6); put(0x08007842,J('G1')+'\nmovs r2, #0x64',6)
for a in(0x08007e8a,0x0800e626,0x0800ffb8,0x0801183a): put(a,J('G')+'\nmovs r1, #0x19',6)
put(0x08008a90,'push {r4, lr}\n'+J('G')+'''
mov r4, r0
ldr r1, l
ldrb r2, [r1, #7]
lsls r2, r2, #8
ldrb r1, [r1, #6]
orrs r2, r1
movs r0, #0
k: subs r4, #1
bmi d
lsrs r2, r2, #1
bcc k
adds r0, #1
b k
d: pop {r4, pc}
.align 2
l: .word 0x20000768''',0x08008ac4-0x08008a90)
put(0x080105a2,J('SB'),4); put(0x08002f4e,J('EN'),4); put(0x08010bee,J('ES'),4)
# NOAA screen: nothing calls it any more
for a in(0x08003a8a,0x0800bab6,0x0800e296,0x0800e2a4,0x0800ca1a,0x0800ca0e): put(a,'nop\nnop',4)
# VFO: 0 may be the first digit (088.9)
assert p[0x080134ee-B:0x080134f0-B].hex()=='40d0'; put(0x080134ee,'nop',2)
# store the VFO below 100 MHz with eight digits and a leading zero, otherwise it comes back as garbage after power-off
assert p[0x080136fc-B:0x08013701-B]==b'%06d\0'; p[0x080136fe-B]=ord('8'); used.append((0x080136fe,0x080136ff))
assert o[0x0801354a-B:0x0801354e-B]==A('bl #0x08002fa4',0x0801354a); put(0x0801354a,J('FR'),4)
# the FM radio refused to open while there was a signal: now it starts as soon as that ends (the 'receiving' state goes back to idle first)
assert o[0x08006d40-B:0x08006d42-B]==A('beq #0x08006d5e',0x08006d40); put(0x08006d40,'nop',2)
# settings that no longer belong to anything
for t,k in((b'Language',1),(b'CH-MDF',1),(b'Power on Display',1)):
    a=p.index(t+b'\0',0x08019d80-B); assert a<0x0801a468-B; p[a:a+len(t)]=b'Unused'.ljust(len(t)); used.append((a+B,a+B+len(t)))
# scan
put(0x08002f5e,J('SF'),4); put(0x0800c5f8,J('SK')+'\nnop',6)
put(0x08003ae8,J('H'),4); put(0x0800e312,J('W'),4)
# dark mode + power
put(0x08002108,J('BQ'),4); put(0x0801376e,J('VO'),4); put(0x0801378e,J('VO'),4); put(0x0801370c,J('V1'),4)
put(0x0800ab22,J('BL'),4); put(0x0800ace2,J('LED'),4); put(0x0800ad2e,J('LED'),4); put(0x0800ce5c,J('PS'),4)
assert p[0x080029b6-B:0x080029bc-B].hex()=='002010bd0000'; put(0x080029b6,'wfi\nmovs r0, #0\npop {r4, pc}',6)
# messages + keys
put(0x0800a076,J('K')+'\nstr r0, [r4, #4]\nb #0x0800a01e',8); put(0x08010b46,J('KH'),4); put(0x08010b04,J('DK'),4)
put(0x08004cf6,J('BR'),4)
put(0x08004d3a,'nop',2) # bearing dot always on the edge, also close by
# receive 18-999 MHz (the transmit table at 080168a8 is not changed)
assert p[0x080166f4-B:0x080166fe-B].hex()=='01013602000104000620'
p[0x080166f4-B:0x080166fe-B]=bytes.fromhex('01001802000104000999'); used.append((0x080166f4,0x080166fe))
# AM below 30 MHz too when bandwidth is Wide
put(0x0800f262,'''subs r0, #0x75
cmp r0, #0xaf
blo y
adds r0, #0xe1
cmp r0, #30
bhs n
y: movs r0, #1
pop {pc}
n: movs r0, #0
pop {pc}
.align 2
.word 100000
.word 0x2000067c''',0x0800f280-0x0800f262)
put(0x0800f24e,'ldr r1, [pc, #0x28]',2); put(0x0800f254,'ldr r1, [pc, #0x24]',2)
put(0x0800f25c,'blo #0x0800f26e',2); put(0x0800f260,'bne #0x0800f272',2)
# refused keys: explain on the screen
for a,t,n in((0x08010b36,0x080020f4,'lkd'),(0x08010c5e,0x080020f4,'nosc'),(0x08010c66,0x080020f4,'nosc'),(0x08006dce,0x080020f4,'nogp'),(0x08006d60,0x080020f4,'nofm'),(0x0800e8fe,0x080020f4,'nosh'),(0x08002ca6,0x080020f4,'noch'),(0x0801359a,0x0801376c,'nofr'),(0x0800d50a,0x0800e858,'notx')):
    assert o[a-B:a-B+4]==A('bl #0x%x'%t,a),hex(a); put(a,J(n),4)
# redirect every call to the old screen routines
MAP={0x080040f0:None,0x0800438c:'panel',0x08004674:'scr',0x08005e08:'clear5e08',0x08005c58:'icons',0x0800608c:'icon1',0x08006118:'txbar',0x080059dc:'rxbar',0x08005f28:'status',0x08003f98:'batt',0x08005364:'boot',0x0800ab4c:'menu',0x08005124:'eb',0x08003848:'ar',0x080052c0:'ef',0x08005a4c:'foot',0x08004548:'txf',0x0800a4e0:None,0x0800a724:'TA',0x0800a5e4:'TB'}
put(0x08016084,J('HF'),4); put(0x080161ce,J('HM'),4)
for a in(0x0800fbe6,0x0800fcda,0x08016276): put(a,J('PX'),4)
put(0x0800d2f6,J('DT'),4)
inC=lambda x: any(a<=x<b for a,b in FREE)
cnt={}
for a in range(0x080010c0,0x08016560,2):
    if inC(a): continue
    h1,h2=struct.unpack_from('<HH',o,a-B)
    if h1>>11!=30 or h2>>11!=31: continue
    off=((h1&0x7ff)<<12|(h2&0x7ff)<<1); off-=(1<<23) if off&(1<<22) else 0
    t=a+4+off
    if t in MAP: put(a,J(MAP[t]) if MAP[t] else 'nop\nnop',4); cnt[hex(t)]=cnt.get(hex(t),0)+1
    elif inC(t) and p[a-B:a-B+4]==o[a-B:a-B+4] and t>=0x080040f0: print('POINTS INTO FREE SPACE',hex(a),hex(t))
print('redirected',cnt)
for a in(0x08005690,0x080040dc,0x08006108): p[a-B:a-B+4]=A('nop\nnop',a) # header is already part of panel
# always show the transmit frequency large; status bar color
put(0x080062c8,'b #0x080062e4',2)
for a in range(0x08002098,0x08006300,4):
    if o[a-B:a-B+4]==b'\x14\x9d\0\0' and not inC(a): p[a-B:a-B+4]=struct.pack('<I',0); used.append((a,a+4)); print('bar',hex(a))
put(0x08003fbe,'movs r3, #0x3f',2); put(0x08005ef4,'subs r1, #2',2); put(0x08005ea8,'subs r2, #2',2)
assert len(p)==len(o); d=[i+B for i in range(len(p)) if p[i]!=o[i]]
bad=[x for x in d if not any(a<=x<b for a,b in used)]; assert not bad,[hex(x) for x in bad[:9]]
open('fw_plain.bin','wb').write(p); e=crypt(bytes(p)); open('fw.kdhx','wb').write(e); assert crypt(e)==bytes(p)
import json; json.dump(L,open('fw.json','w')); print('changed',len(d),'size',len(e),'chunks',(len(e)+1023)//1024)
