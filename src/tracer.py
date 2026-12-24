# finds all code that can run before and during the installer; the rest is free for app data
# BAD lists addresses that could not be read. Anything in it means the result cannot be trusted
import re,struct,sys
from capstone import *
B=0x08001000; d=open('plain.bin','rb').read(); md=Cs(CS_ARCH_ARM,CS_MODE_THUMB|CS_MODE_MCLASS)
SW=0x08013d6c; BAD=[]
def reach(roots,stop=()):
    seen=set(); st=[r&~1 for r in roots]; ptr=set()
    while st:
        pc=st.pop()
        while B<=pc<B+len(d)-4 and pc not in seen and pc not in stop:
            i=next(md.disasm(d[pc-B:pc-B+4],pc,1),None)
            if i is None: BAD.append(pc); break
            for k in range(0,i.size,2): seen.add(pc+k)
            m,o=i.mnemonic,i.op_str
            if m=='ldr' and '[pc' in o:
                off=int(o.split('#')[1][:-1],0) if '#' in o else 0; q=((pc+4)&~3)+off
                for k in range(4): seen.add(q+k)
                v=struct.unpack_from('<I',d,q-B)[0]
                if v&1 and B<=v<0x08016560: st.append(v&~1)
            if m in('adr',) :
                q=((pc+4)&~3)+int(o.split('#')[1],0)
                for k in range(40): seen.add(q+k)
            if m=='bl':
                t=int(o[1:],0)
                if t not in stop: st.append(t)
                if t==SW:
                    p=pc+4; n=d[p-B]
                    for k in range(n+1): st.append(p+2*d[p-B+1+k])
                    for k in range(n+3): seen.add(p+k)
                    break
            if m=='b': pc=int(o[1:],0); continue
            if m[0]=='b' and o.startswith('#') and m not in('bl','bics'): st.append(int(o[1:],0))
            if m=='bx' or (m=='pop' and 'pc' in o): break
            pc+=i.size
    return seen
