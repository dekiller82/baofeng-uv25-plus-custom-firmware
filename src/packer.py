# LZ + adaptive rANS (8-bit bit models); the models carry on across all blocks, one window per block
import math
NP=0x300
LIT,FLG,REP,OFF,LEN=0,0x200,0x208,0x210,0x250
class M:
    def __init__(s): s.p=[128]*NP; s.ops=[]
    def bit(s,c,b):
        p=s.p[c]; s.ops.append((p,b)); s.p[c]=p+((256-p+8)>>4) if b else p-((p+8)>>4)
    def num(s,c,v):          # gamma: continue bit + data bit per place
        n=v.bit_length()-1; k=0
        for i in range(n): s.bit(c+2*k,1); s.bit(c+2*k+1,v>>i&1); k+=1
        s.bit(c+2*k,0)
def cost(p,b): return -math.log2(p/256 if b else (256-p)/256)
def numcost(p,c,v):
    n=v.bit_length()-1; return sum(cost(p[c+2*i],1)+cost(p[c+2*i+1],v>>i&1) for i in range(n))+cost(p[c+2*n],0)
def matches(d):
    n=len(d); R=[]; T={}
    for i in range(n):
        best={}; key=d[i:i+2]
        for j in reversed(T.get(key,())):
            l=2
            while i+l<n and l<400 and d[j+l]==d[i+l]: l+=1
            if l>max(best,default=1): best[l]=i-j
            if len(best)>12: break
        R.append(sorted(best.items())); T.setdefault(key,[]).append(i)
    return R
def parse(d,R,p):
    n=len(d); C=[1e18]*(n+1); B=[None]*(n+1)
    oc={}; lc=[0]+[numcost(p,LEN,l) for l in range(1,402)]
    # forward: state = last offset (one kept per position)
    C[0]=0; last=[0]*(n+1); aft=[0]*(n+1)
    for i in range(n):
        c0=C[i]
        c=1; s=0; x=d[i]; base=LIT+256*(i&1)
        for k in range(7,-1,-1): b=x>>k&1; s+=cost(p[base+c],b); c=c*2+b
        f=FLG+aft[i]*2+(i&1); v=c0+cost(p[f],0)+s
        if v<C[i+1]: C[i+1]=v; B[i+1]=(1,0); last[i+1]=last[i]; aft[i+1]=0
        m1=c0+cost(p[f],1); L=last[i]
        if L and i>=L and not aft[i]:
            l=0
            while i+l<n and l<400 and d[i+l]==d[i+l-L]: l+=1; w=m1+cost(p[REP],1)+lc[l]; \
                C[i+l]>w and (C.__setitem__(i+l,w),B.__setitem__(i+l,(l,L)),last.__setitem__(i+l,L),aft.__setitem__(i+l,1))
        lo=2
        for l,o in R[i]:
            if o not in oc: oc[o]=numcost(p,OFF,o)
            w0=m1+(0 if aft[i] else cost(p[REP],0))+oc[o]
            for q in range(lo,l+1):
                w=w0+lc[q-1]
                if w<C[i+q]: C[i+q]=w; B[i+q]=(q,o); last[i+q]=o; aft[i+q]=1
            lo=l+1
    out=[]; i=n
    while i: out.append(B[i]); i-=B[i][0]
    return out[::-1]
def enc(m,d,tok):
    i=0; L=0; a=0
    for l,o in tok:
        f=FLG+a*2+(i&1)
        if not o:
            m.bit(f,0); c=1; base=LIT+256*(i&1)
            for k in range(7,-1,-1): b=d[i]>>k&1; m.bit(base+c,b); c=c*2+b
            a=0
        else:
            m.bit(f,1); r=(o==L)and not a
            if not a: m.bit(REP,int(r))
            if not r: m.num(OFF,o); L=o
            m.num(LEN,l if r else l-1); a=1
        i+=l
def rans(ops):
    s=4096; out=bytearray()
    for p,b in reversed(ops):
        st,w=(0,p) if b else (p,256-p)
        while s>=(4096*w): out.append(s&255); s>>=8          # 4096<=s<4096*256
        s=(s//w)*256+s%w+st
    for _ in range(3): out.append(s&255); s>>=8
    return bytes(out[::-1])
def pack(blocks):
    R=[matches(d) for d in blocks]; P=[[128]*NP for _ in blocks]; best=None
    for it in range(4):
        m=M(); Q=[]
        for d,r,p in zip(blocks,R,P):
            t=parse(d,r,p); start=list(m.p); enc(m,d,t); Q.append([(x+y)//2 for x,y in zip(start,m.p)])
        P=Q; o=rans(m.ops)
        if best is None or len(o)<len(best): best=o
    return best
def unpack(z,sizes):
    pos=0; s=0; p=[128]*NP; R=[]
    def bit(c):
        nonlocal s,pos
        while s<4096: s=s<<8|z[pos]; pos+=1
        q=p[c]; b=(s&255)<q
        if b: s=q*(s>>8)+(s&255); p[c]=q+((256-q+8)>>4)
        else: s=(256-q)*(s>>8)+(s&255)-q; p[c]=q-((q+8)>>4)
        return b
    def num(c):
        v=0;k=0
        while bit(c): v|=bit(c+1)<<k; k+=1; c+=2
        return v|1<<k
    for n in sizes:
        d=bytearray(); L=0; a=0
        while len(d)<n:
            i=len(d)
            if not bit(FLG+a*2+(i&1)):
                c=1
                while c<256: c=c*2+bit(LIT+256*(i&1)+c)
                d.append(c&255); a=0
            else:
                r=0 if a else bit(REP)
                if not r: L=num(OFF)
                l=num(LEN)+(not r); a=1
                for _ in range(l): d.append(d[-L])
        R.append(bytes(d))
    return R
