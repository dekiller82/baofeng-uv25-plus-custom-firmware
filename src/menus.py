import struct
# pack the English menu texts together, point Chinese entries at their English neighbour
LO,HI=0x08019d80,0x0801a468
KEEP=[(0x0801a004,0x0801a008),(0x0801a2ac,0x0801a2b4)]
def compact(p,o,B):
    ref={}
    for a in range(0x08016b44,0x08017c34,4):
        v=struct.unpack_from('<I',o,a-B)[0]
        if LO<=v<=HI: ref.setdefault(v,[]).append(a)
    s=lambda a:bytes(o[a-B:o.index(0,a-B)+1])
    zh=lambda t:any(c>=0xa0 for c in t)
    en=[a for a in sorted(ref) if not zh(s(a))]
    p[LO-B:HI-B]=b'\0'*(HI-LO)
    for a,b in KEEP: p[a-B:b-B]=o[a-B:b-B]
    cur=LO; new={}; seen={}
    for a in en:
        t=s(a)
        if t in seen: new[a]=seen[t]; continue
        for x,y in KEEP:
            if cur<y and cur+len(t)>x: cur=y
        p[cur-B:cur-B+len(t)]=t; new[a]=seen[t]=cur; cur+=len(t)
    n=0
    for a in ref:
        for r in ref[a]:
            t=a
            if zh(s(a)):
                t=struct.unpack_from('<I',o,r-4-B)[0]; assert t in new,(hex(a),hex(r))
            struct.pack_into('<I',p,r-B,new[t]); n+=1
    cur=(cur+3)&~3; free=[]
    for x,y in KEEP:
        if cur<=x: free.append((cur,x)); cur=y
    free.append((cur,0x0801a4c4)); return free,[(LO,0x0801a4c4)]+[(r,r+4) for a in ref for r in ref[a]]
