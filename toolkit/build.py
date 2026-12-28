"""Builds the toolkit into one html file, docs/index.html. Needs only Python 3.
usage: python toolkit/build.py path/to/UV25Pro_NRF_401+_V0.23_250522.kdhx
The firmware comes from patch/*.json. The extra apps are in toolkit/apps; src/build.py makes them (copy src/build/extra/* there)."""
import base64, hashlib, json, pathlib, sys, zlib
H = pathlib.Path(__file__).resolve().parent; S = H / 'src'; b64 = lambda d: base64.b64encode(d).decode(); T = lambda f: (S / f).read_text('utf8')
if len(sys.argv) != 2: sys.exit(__doc__)
orig = pathlib.Path(sys.argv[1]).read_bytes()
def patched(name):
    P = json.loads((H.parent / 'patch' / (name + '.json')).read_text('utf8')); b = bytearray(orig.ljust(P['size'], b'\0'))
    if hashlib.sha256(orig).hexdigest() != P['inSha256']: sys.exit('this is not the original V0.23 file')
    for at, x in P['xor']:
        for i, c in enumerate(base64.b64decode(x)): b[at + i] ^= c
    assert hashlib.sha256(b).hexdigest() == P['outSha256'], name; return {'sha': P['outSha256'], 'b64': b64(bytes(b))}
fw = {k: patched(n) for k, n in dict(v10='1.0', v11a='1.2_step1', v11b='1.2_step2', v13a='1.3_step1', v13b='1.3_step2', v14a='1.4_step1', v14b='1.4_step2', v15a='1.5_step1', v15b='1.5_step2').items()}
# early builds that don't work; the page refuses them
BROKEN = ['a08b7b2791a20f054c35629be140a0fc29fd3ae051eac244619efac41d2511a6',
          '9d052e2a1c170a45b65ce8150903b329a454621c8ba8c735c52850ee7b382b55',
          '03fb4e2cf7b4f89cbba38ffa9ffbd2ad4efc8a9fb127f68f33abdc1f2810294b',
          '5bc184163a3ebcaa61c9b9cb3f2f53a9eb18c1fdaad9e0962307ce6f272c820e']
broken = ''.join(f"'{x}': ['', 'This is an early build that is known not to work. Choose another version.'],\n  " for x in BROKEN)
cat = json.loads(T('apps.json')); names = {'launch.app'} | {x for c in cat for x in [c['app'], c['data']] + [m[1] for m in c.get('more', [])] if x}
files = {}
for n in sorted(names): d = (H / 'apps' / n).read_bytes(); files[n] = [zlib.crc32(d), b64(d)]
abi = json.loads((H / 'apps/abi.json').read_text())['abi']; tones = json.loads(T('tones.json'))
screens = {c['key']: 'data:image/png;base64,' + b64((S / 'screens' / (c['key'] + '.png')).read_bytes()) for c in cat}
page = T('page.html')
for k, v in {'__STYLE__': T('style.css'), '__SCOPE__': T('scope.js'), '__SCR__': json.dumps(screens), '__GUIDE__': T('guide.html'), '__CORE__': T('core.js') + T('apps.js') + T('ch.js'), '__CHUI__': T('chui.js'), '__DCS__': json.dumps(tones['dcs']), '__CT__': json.dumps(tones['ct']),
             '__BROKEN__': broken, '__FILES__': json.dumps(dict(abi=abi, cat=cat, files=files)), '__FW__': json.dumps(fw)}.items():
    assert page.count(k) == 1, k; page = page.replace(k, v)
out = H.parent / 'docs/index.html'; out.write_text(page, 'utf8', newline='\n'); print(out, out.stat().st_size)
