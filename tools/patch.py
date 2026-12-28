# makes the custom firmware from Baofeng's original file, needs only Python 3
# usage: python tools/patch.py path/to/UV25Pro_NRF_401+_V0.23_250522.kdhx [1.4, 1.3, 1.2 or 1.0]
# without a version you get 1.5, which is two files: flash step 1 first, then step 2
import sys,json,base64,hashlib,os
V={'1.5':('1.5_step1','1.5_step2'),'1.4':('1.4_step1','1.4_step2'),'1.3':('1.3_step1','1.3_step2'),'1.2':('1.2_step1','1.2_step2'),'1.0':('1.0',)}; v=sys.argv[2] if len(sys.argv)==3 else '1.5'
if len(sys.argv) not in(2,3) or v not in V: raise SystemExit('usage: python tools/patch.py <original .kdhx> [1.4, 1.3, 1.2 or 1.0]')
d=open(sys.argv[1],'rb').read(); out=[]
for n in V[v]:
    P=json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','patch',n+'.json')))
    if hashlib.sha256(d).hexdigest()!=P['inSha256']: raise SystemExit('Wrong file. You need the original UV25Pro_NRF_401+_V0.23_250522.kdhx')
    b=bytearray(d.ljust(P['size'],b'\0'))
    for at,x in P['xor']:
        for i,c in enumerate(base64.b64decode(x)): b[at+i]^=c
    if hashlib.sha256(b).hexdigest()!=P['outSha256']: raise SystemExit('Checksum of the result is wrong, nothing written')
    out.append((P['name'],b))
for n,b in out: open(n,'wb').write(b); print('Done:',os.path.abspath(n))
