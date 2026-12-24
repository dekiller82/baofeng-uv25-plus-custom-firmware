# makes the custom firmware from Baofeng's original file, needs only Python 3
# usage: python tools/patch.py path/to/UV25Pro_NRF_401+_V0.23_250522.kdhx
import sys,json,base64,hashlib,os
P=json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','patch','v8.json')))
if len(sys.argv)!=2: raise SystemExit('usage: python tools/patch.py <original .kdhx>')
d=open(sys.argv[1],'rb').read()
if hashlib.sha256(d).hexdigest()!=P['inSha256']: raise SystemExit('Wrong file. You need the original UV25Pro_NRF_401+_V0.23_250522.kdhx')
b=bytearray(d.ljust(P['size'],b'\0'))
for at,x in P['xor']:
    for i,v in enumerate(base64.b64decode(x)): b[at+i]^=v
if hashlib.sha256(b).hexdigest()!=P['outSha256']: raise SystemExit('Checksum of the result is wrong, nothing written')
open(P['name'],'wb').write(b); print('Done:',os.path.abspath(P['name']))
