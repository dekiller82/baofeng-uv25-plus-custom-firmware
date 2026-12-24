import sys,json,inspect,os
sys.path.insert(0,sys.argv[1]); import mock_bootloader as m
o=json.loads(sys.argv[2]); E=[c for n,c in inspect.getmembers(m,inspect.isclass) if hasattr(c,'reassembled_firmware') and 'BTF' not in n][0]
k={}
if 'nak' in o:k['chunk_nak_once']=o['nak']
if 'fatal' in o:k['chunk_fatal']=(o['fatal'],0xE4)
e=E(**k); buf=bytearray(); i=sys.stdin.buffer.raw; w=sys.stdout.buffer
while True:
    d=i.read(4096)
    if not d: break
    buf+=d
    while True:
        a,n=e.try_extract(buf)
        if a is None: break
        p=bytes(buf[:n]); del buf[:n]
        if a=='drop': continue
        r=e.handle(p)
        if r: w.write(r); w.flush()
if 'out' in o:
    f=e.reassembled_firmware; open(o['out'],'wb').write(f() if callable(f) else f)
