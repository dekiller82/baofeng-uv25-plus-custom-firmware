# builds the custom firmware from Baofeng's original file
# usage: python build.py path/to/UV25Pro_NRF_401+_V0.23_250522.kdhx
import sys,os,shutil,hashlib,subprocess
IN='ff199d6b56ac4833d01925de20f897fa5f58f558c510088adf5f1e293f0e95a5'
here=os.path.dirname(os.path.abspath(__file__)); out=os.path.join(here,'build'); os.makedirs(out,exist_ok=True)
if len(sys.argv)!=2: raise SystemExit('usage: python build.py <original .kdhx>')
if hashlib.sha256(open(sys.argv[1],'rb').read()).hexdigest()!=IN: raise SystemExit('this is not the original V0.23 file')
shutil.copy(sys.argv[1],os.path.join(out,'orig.kdhx'))
sys.path.insert(0,here); from kdhx import crypt
open(os.path.join(out,'plain.bin'),'wb').write(crypt(open(sys.argv[1],'rb').read()))
env=dict(os.environ,PYTHONPATH=here,PYTHONUTF8='1')
for s in ('stage1_name_screen','stage2_receive','stage3_ui','stage4_apps','stage5_installer','extra_apps'):
    r=subprocess.run([sys.executable,os.path.join(here,s+'.py')],cwd=out,env=env,capture_output=True,text=True)
    if r.returncode: raise SystemExit(s+' failed\n'+r.stdout[-2000:]+r.stderr[-2000:])
for f,n in(('inst.kdhx','part 1, installer'),('fw.kdhx','part 2, firmware ')):
    d=open(os.path.join(out,f),'rb').read(); print(n,os.path.join(out,f),len(d),'bytes, sha256',hashlib.sha256(d).hexdigest())
print('extra apps',os.path.join(out,'extra'))
