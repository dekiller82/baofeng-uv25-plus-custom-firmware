KEYS={1:b'KDHT',2:b'RBGI'}
def crypt(d):
    N=(len(d)+1023)//1024; o=bytearray(d)
    for n in range(2,N-2):
        k=KEYS.get(n%3)
        if not k: continue
        for i in range(n*1024,(n+1)*1024):
            c=o[i]; q=k[i%4]
            if c not in(0,255,q,q^255): o[i]=c^q
    return bytes(o)
