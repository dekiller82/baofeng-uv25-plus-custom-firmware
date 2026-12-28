"""Builds the extra apps that the toolkit page loads over the cable. Gives build/extra/*.app, *.bin and abi.json"""
import os,json,struct,zlib
from stage4_apps import app,run,T,ABI
import extra_data as D
os.makedirs('extra',exist_ok=True); E='../extra/'
def second(name,limit):      # part of an app that is loaded separately
    run(T+'objcopy','-O','binary','-j','.x2','--set-section-flags','.x2=alloc,load,contents',name+'.elf',name+'_x2.bin'); x=open(name+'_x2.bin','rb').read(); x+=bytes(-len(x)%4); n=16+len(x); assert n<=limit,n
    x=struct.pack('<HH4x',n,0x110)+x; return struct.pack('<II',ABI,zlib.crc32(x)^0xffffffff)+x
B={k:app(E+k+'.c',0x20003400,4096) for k in('launch','spots','guide','book','rep','tone')}
B['view']=app(E+'map.c',0x20003400,4096,0x20004410); B['draw']=second('map',2560)
B['act']=app(E+'act.c',0x20003400,4096,0x200047a0); B['act2']=second('act',1648); B['trk']=app(E+'trk.c',0x20004e00,1024)
for k,v in B.items(): open('extra/%s.app'%k,'wb').write(v)
for k,v in(('guide',D.guide()),('book',D.book()),('rep',D.reps())): open('extra/%s.bin'%k,'wb').write(D.blob(v))
json.dump(dict(abi=ABI),open('extra/abi.json','w')); print(len(B),'files')
