"""Builds the single-file flasher. Usage: python build.py <1.0.kdhx> <1.2 step 1.kdhx> <1.2 step 2.kdhx> <1.3 step 1.kdhx> <1.3 step 2.kdhx> <1.4 step 1.kdhx> <1.4 step 2.kdhx> [broken.kdhx ...]"""
import base64, hashlib, json, pathlib, sys
here = pathlib.Path(__file__).parent
sha = lambda d: hashlib.sha256(d).hexdigest()
if len(sys.argv) < 8: sys.exit(__doc__)
data = [pathlib.Path(p).read_bytes() for p in sys.argv[1:]]
fw = {k: {'sha': sha(d), 'b64': base64.b64encode(d).decode()} for k, d in zip(('v10', 'v11a', 'v11b', 'v13a', 'v13b', 'v14a', 'v14b'), data)}
broken = ''.join(f"'{sha(d)}': ['', 'This is an early build that is known not to work. Choose another version.'],\n  " for d in data[7:])
page = (here / 'src/page.html').read_text('utf8')
for k, v in (('__CORE__', (here / 'src/core.js').read_text('utf8')), ('__BROKEN__', broken), ('__FW__', json.dumps(fw))): page = page.replace(k, v)
out = here / 'UV-25-Plus-flasher.html'; out.write_text(page, 'utf8', newline='\n'); print(out.name, out.stat().st_size)
