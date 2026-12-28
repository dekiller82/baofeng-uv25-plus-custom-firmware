"""Data of the extra apps: survival guide, frequency book and repeaters. Checks that every line fits on the screen."""
import os,struct,zlib,re
HERE=os.path.join(os.path.dirname(os.path.abspath(__file__)),'extra')+os.sep
# widths of characters 32 and up in the small and the large font
W=[[4,5,7,8,8,13,10,3,5,5,6,8,4,5,4,4,8,8,8,8,8,8,8,8,8,8,5,5,8,8,8,9,14,10,10,10,10,9,9,11,10,4,8,10,9,12,10,11,9,11,10,9,9,10,10,14,10,10,9,5,4,5,8,9,5,8,9,8,9,8,5,9,9,4,5,8,4,12,9,9,9,9,6,8,5,9,8,12,8,8,7,6,4,6,8],[6,7,10,12,12,19,15,5,7,7,9,12,6,7,6,6,12,12,12,12,12,12,12,12,12,12,7,7,12,12,12,13,20,15,15,15,15,14,13,16,15,6,12,15,13,18,15,16,14,16,15,14,13,15,14,20,14,14,13,7,6,7,12,13,7,12,13,12,13,12,8,13,13,6,7,12,6,19,13,13,13,13,8,12,7,13,12,18,12,12,11,8,6,8,12]]
W=[{32+i:w for i,w in enumerate(x)} for x in W]
wid=lambda s,f=0:sum(W[f][ord(c)] for c in s)
def blob(b): b+=bytes(-len(b)%4); return struct.pack('<4sIII',b'UVXA',len(b),zlib.crc32(b),0xffffffff)+b
def wrap(t,mx=308):
    m=re.match(r'(- |\d\. )',t); ind=m[0] if m else ''; out=[]; cur=''; pad=' '*(3 if ind else 0) if ind!='- ' else '  '
    for w in t.split(' '):
        n=(cur+' '+w) if cur else w
        if wid(n)>mx and cur: out.append(cur); cur=(pad if ind else '')+w
        else: cur=n
    out.append(cur); return out
def guide():
    C=[];T=[]
    for l in open(HERE+'guide.txt',encoding='utf8').read().split('\n'):
        assert all(32<=ord(c)<127 for c in l),l
        if l.startswith('# '): C.append([l[2:],len(T),0])
        elif l.startswith('## '): T.append((l[3:],len(C)-1,[])); C[-1][2]+=1
        elif l.strip(): T[-1][2].append(l)
    pages=[];tt=b''
    for n,c,L in T:
        assert wid(n,1)<=280 and wid(n)<230 and len(n)<28,(n,wid(n,1))
        blocks=[]
        raw='Morse' in n
        for l in L:
            k=l[0] if l[:2] in('! ','> ') else ''; s=l[2:] if k else l
            if raw and re.match(r'\w +[.-]',s): r=[s]; assert wid(s)<=308,s
            else: r=wrap(s)
            blocks.append([k+x for x in r])
        P=[[]]
        for i,b in enumerate(blocks):
            need=len(b)+(1 if b[0][0]=='>' and i+1<len(blocks) else 0)
            if len(P[-1])+min(need,11)>11: P.append([])
            for x in b:
                if len(P[-1])==11: P.append([])
                P[-1].append(x)
        tt+=struct.pack('<28sHH',n.encode(),len(pages),c); pages+=['\n'.join(p).encode()+b'\0' for p in P if p]
    cc=b''
    for n,a,k in C: assert wid(n,1)<=280 and len(n)<24; cc+=struct.pack('<24sHH',n.encode(),a,k)
    to=16+len(cc); pt=to+len(tt); o=pt+4*(len(pages)+1); off=[]
    for p in pages: assert len(p)<=640,len(p); off.append(o); o+=len(p)
    off.append(o); print('guide',len(C),'chapters',len(T),'topics',len(pages),'pages')
    return struct.pack('<HHIII',len(C),len(T),to,pt,len(pages))+cc+tt+struct.pack('<%dI'%len(off),*off)+b''.join(pages)
L,H,F,D=0,1,2,3
def groups():
    G=[]
    def g(n,*e): G.append((n,list(e)))
    S='Shore side. Ships talk 4.6 MHz lower'
    g('Distress and rescue',('Ship ch 16',156.8,'Distress and calling at sea',D),('Air distress',121.5,'Aircraft and rescue beacons',L),('Air rescue',123.1,'Search and rescue teams, with aircraft',L),('Ship ch 6',156.3,'Ships with rescue aircraft',D),('Ship ch 13',156.65,'Bridge to bridge, danger of collision',H),('Beacon 406',406.028,'Data bursts from distress beacons',L),('CB ch 9',27.065,'CB emergency channel. Listening varies',D),('UHF CB ch 5',476.525,'Australia: emergency only',D),('Ham Europe',145.5,'Calling channel, often monitored',H),('Ham America',146.52,'Calling channel, often monitored',H))
    m=[]
    sx={6:'Safety, ships with aircraft',8:'Ship to ship',9:'Harbour. USA: calling',10:'Ship to ship, some coast guards',11:'Harbour',12:'Harbour',13:'Bridge to bridge',14:'Harbour',15:'On board',16:'Distress and calling',17:'On board',67:'Coast guard in some countries',68:'Harbour, USA: pleasure boats',69:'Ship to ship, USA: pleasure boats',70:'Digital distress calls only, no voice',71:'Harbour, USA: pleasure boats',72:'Ship to ship',73:'Coast guard in some countries',74:'Harbour and locks',77:'Ship to ship',87:'Harbour',88:'Harbour'}
    for c in list(range(1,29))+[c for c in range(60,89) if c not in(75,76)]:
        ship=156.05+.05*(c-1) if c<60 else 156.025+.05*(c-60)
        m.append(('Channel %d'%c,ship if c in sx else ship+4.6,sx.get(c,S),D if c in(16,) else L if c==70 else H))
    g('Ship channels',*m)
    g('Ships USA and Canada',('Channel 9',156.45,'Second calling channel',H),('Channel 13',156.65,'Bridge to bridge',H),('Channel 16',156.8,'Distress and calling',D),('Channel 22A',157.1,'US Coast Guard, after a call on 16',H),('Channel 68',156.425,'Pleasure boats',H),('Channel 69',156.475,'Pleasure boats',H),('Channel 71',156.575,'Pleasure boats',H),('Channel 72',156.625,'Ship to ship',H),('Channel 78A',156.925,'Pleasure boats',H))
    g('PMR446 Europe',*[('Channel %d'%c,446.00625+.0125*(c-1),'Walkie-talkies in Europe, 0.5 W',F) for c in range(1,17)])
    fr=[462.5625+.025*i for i in range(7)]+[467.5625+.025*i for i in range(7)]+[462.55+.025*i for i in range(8)]
    g('FRS and GMRS (USA)',*[('Channel %d'%(i+1),f,'Walkie-talkies in USA and Canada' if i<14 else 'Also GMRS repeaters, input 5 MHz up',F) for i,f in enumerate(fr)])
    g('MURS (USA)',*[('MURS %d'%(i+1),f,'Free VHF channels, 2 W',F) for i,f in enumerate((151.82,151.88,151.94,154.57,154.6))])
    cb=[26.965,26.975,26.985,27.005,27.015,27.025,27.035,27.055,27.065,27.075,27.085,27.105,27.115,27.125,27.135,27.155,27.165,27.175,27.185,27.205,27.215,27.225,27.255,27.235,27.245]+[27.265+.01*i for i in range(15)]
    cn={9:'Emergency channel in many countries',11:'USA: AM calling',19:'Trucks and calling in many countries',16:'Sideband calling, use the Sideband app',38:'USA: sideband calling'}
    g('CB 27 MHz',*[('Channel %d'%(i+1),f,cn.get(i+1,'Europe mostly FM, USA mostly AM'),F) for i,f in enumerate(cb)])
    g('CB UK channels',*[('UK %d'%(i+1),27.60125+.01*i,{9:'Emergency',14:'Calling',19:'Calling and trucks'}.get(i+1,'UK only, FM'),F) for i in range(40)])
    un={5:'Emergency only, repeater output',35:'Emergency only, repeater input',11:'Calling. New Zealand: trucks',18:'Caravans and campers',29:'Road safety, Pacific Highway',40:'Trucks and road safety',10:'4WD clubs and parks',9:'General chat'}
    g('UHF CB Australia, NZ',*[('Channel %d'%c,476.425+.025*(c-1) if c<41 else 476.4375+.025*(c-41),un.get(c,'Repeater, input 0.75 MHz up' if c<9 or 41<=c<49 else 'Repeater input' if 31<=c<39 or 71<=c<79 else 'General use'),D if c in(5,35) else F) for c in range(1,81) if c not in(22,23,61,62,63)])
    g('Freenet Germany',*[('Freenet %d'%(i+1),f,'Free VHF channels, 1 W',F) for i,f in enumerate((149.025,149.0375,149.05,149.0875,149.1,149.1125))])
    g('China public',*[('Channel %d'%(i+1),409.75+.0125*i,'Free UHF channels, 0.5 W',F) for i in range(20)])
    g('LPD433 Europe',*[('Channel %d'%(i+1),433.075+.025*i,'Very low power only, 10 mW',F) for i in range(69)])
    g('Weather radio (USA)',*[('WX %d'%(i+1),f,'Weather and alerts, USA and Canada',L) for i,f in enumerate((162.55,162.4,162.475,162.425,162.45,162.5,162.525))])
    g('Aircraft',('Distress',121.5,'Emergency, worldwide',L),('Air to air',123.45,'Pilots talking to each other',L),('Rescue',123.1,'Search and rescue',L),('Airfields USA 1',122.8,'Airfields without a tower',L),('Airfields USA 2',122.9,'Airfields without a tower',L),('Helicopters USA',123.025,'Helicopters talking to each other',L))
    g('Ham Europe, Africa',('2 m calling',145.5,'Voice, FM',H),('70 cm calling',433.5,'Voice, FM',H),('6 m calling',51.51,'Voice, FM',H),('10 m calling',29.6,'Voice, FM',H),('APRS',144.8,'Position data',H))
    g('Ham Americas',('2 m calling',146.52,'Voice, FM',H),('70 cm calling',446.0,'Voice, FM',H),('1.25 m calling',223.5,'Voice, FM',H),('6 m calling',52.525,'Voice, FM',H),('10 m calling',29.6,'Voice, FM',H),('APRS',144.39,'Position data',H))
    g('Ham Asia, Pacific',('Australia 2 m',146.5,'Voice, FM',H),('Australia 70 cm',439.0,'Voice, FM',H),('Japan 2 m',145.0,'Voice, FM',H),('Japan 70 cm',433.0,'Voice, FM',H),('APRS Austr.',145.175,'Position data',H),('APRS NZ',144.575,'Position data',H),('APRS Japan',144.66,'Position data',H))
    g('Space station',('ISS voice',145.8,'Astronauts, school contacts, pictures',L),('ISS repeater',437.8,'Repeater output. Tune 5-10 kHz around it',L),('ISS packet',145.825,'Data',L),('ISS pictures',437.55,'Slow-scan pictures at times',L))
    g('Rescue USA (listen)',('VCALL10',155.7525,'Calling, all services',L),('VFIRE21',154.28,'Fire',L),('VMED28',155.34,'Ambulance',L),('VLAW31',155.475,'Police',L),('VSAR16',155.16,'Search and rescue',L),('UCALL40',453.2125,'Calling, UHF repeater output',L))
    return G
def book():
    G=groups(); N=[]; gg=b'';ee=b'';n=0
    for name,E in G:
        assert wid(name,1)<=280 and len(name)<28,(name,wid(name,1)); gg+=struct.pack('<28sHH',name.encode(),n,len(E)); n+=len(E)
        for nm,f,note,fl in E:
            assert wid(nm,1)<=194 and len(nm)<18,(nm,wid(nm,1)); assert wid(note)<=304 and len(note)<44,(note,wid(note))
            if note not in N: N.append(note)
            ee+=struct.pack('<I18sBB',round(f*100000),nm.encode(),N.index(note),fl)
    assert len(N)<256; eo=12+len(gg); no=eo+len(ee); print('book',len(G),'groups',n,'channels')
    return struct.pack('<HHII',len(G),n,eo,no)+gg+ee+b''.join(x.encode().ljust(44,b'\0') for x in N)
def reps():
    import csv
    R=list(csv.reader(open(HERE+'repeaters.csv',encoding='utf8'))); o=struct.pack('<I',len(R))
    for c,n,f,s,t,la,lo in R:
        n=n[:15].strip()
        while wid(n,1)>180: n=n[:-1].strip()
        o+=struct.pack('<IhHHH16s8s',int(f),int(s)//250,round(float(t)*10),round((float(la)+90)*360),round((float(lo)+180)*180),n.encode(),c.encode())
    print('repeaters',len(R)); return o
