#!/usr/bin/env python3
"""build.py: rebuild RIPTERM.EXE and DIALCONV.EXE from src/ and compare them with the originals.

    build.py            delete build/, extract fresh reference copies, build everything, verify
    build.py RIPTERM    only the named program(s)

The build reads src/, tools/ and toolchain/.  The reference copies (build/ref) are used for the comparison only."""
import sys,os,shutil,struct,hashlib,subprocess,zipfile,io,time
P=os.path.dirname(os.path.abspath(__file__));sys.path.insert(0,P+'/tools');sys.dont_write_bytecode=True
import qb45,bc,pklite,ripterm
B=P+'/build';SRC=P+'/src'
ARC=os.path.abspath(P+'/../../../research/door-trials/classic-doors/graphical-clients')
ARCHIVES={'RIPterm.zip':(ARC+'/ripterm/RIPterm.zip','efc6e6aa84236724a446acf298d68254c3b980ba5a4c0169df7bc222f422eccd')}
WANT={'RIPTERM.EXE':(451376,'9a228c976a760107d0aed1e5599adae4ceccaf012e47b625de8a570612083ebd'),
      'DIALCONV.EXE':(15876,'0c2ea23ea560c41fcf2eefb4f717c8d84eb4ad31f12fbad1d9beeb0d481b4d2a')}
sha=lambda b: hashlib.sha256(b).hexdigest()
def fresh(d): shutil.rmtree(d,ignore_errors=True);os.makedirs(d);return d
def references():
    """extract the originals from RIPterm.zip"""
    R=fresh(B+'/ref');Z={}
    for n,(p,h) in ARCHIVES.items():
        b=open(p,'rb').read()
        if sha(b)!=h: raise SystemExit(n+': not the expected archive')
        Z[n]=zipfile.ZipFile(io.BytesIO(b))
    def put(z,member,n): open(R+'/'+n,'wb').write(z.read(member))
    put(Z['RIPterm.zip'],'RIPterm/base/RIPTERM.EXE','RIPTERM.EXE')
    put(Z['RIPterm.zip'],'RIPterm/base/DIALCONV.EXE','DIALCONV.EXE')
    return R
def DIALCONV():
    w=fresh(B+'/dialconv');open(w+'/DIALCONV.C','wb').write(open(SRC+'/DIALCONV.C').read().replace('\n','\r\n').encode('cp437'))
    bc.run(w,['BCC -c -ml -d -K -O -IT:\\INCLUDE DIALCONV.C > CC.LOG','TLINK /c /m /s T:\\LIB\\C0L DIALCONV,DIALCONV,DIALCONV,T:\\LIB\\CL > LK.LOG'])
    return pack_dialconv(w)
def pack_dialconv(w):
    """Pack the DOS linker's DIALCONV.EXE without modifying its input."""
    k=fresh(w+'/pack')
    def stub(total,packed):
        open(k+'/PARAMS.INC','w').write('TOTALP EQU 0%XH\r\nPACKEDP EQU 0%XH\r\n'%(total,packed));m=pklite_code(open(qb45.tasm(k,SRC+'/pklite/STUB112.ASM'),'rb').read());return m
    return pklite.pack(open(w+'/DIALCONV.EXE','rb').read(),stub)
def pklite_code(b):
    """the bytes of the object file, from offset 100h"""
    c=bytearray();q=0
    while q<len(b):
        n=struct.unpack_from('<H',b,q+1)[0]
        if b[q]==0xa0:
            of=struct.unpack_from('<H',b,q+4)[0]-0x100;x=b[q+6:q+2+n];c.extend(bytes(max(0,of+len(x)-len(c))));c[of:of+len(x)]=x
        q+=3+n
    return bytes(c)
def RIPTERM():
    p,n=ripterm.build(B+'/ripterm');print('            %d C and %d assembler sources in %d modules'%n);return open(p,'rb').read()
def main(argv):
    t=time.time();L=[a.upper().removesuffix('.EXE') for a in argv] or [n[:-4] for n in WANT];bad=[n for n in L if n+'.EXE' not in WANT]
    if bad: raise SystemExit('unknown: '+' '.join(bad))
    fresh(B);R=references();out=fresh(B+'/out');res=[]
    for n in L:
        print('building %s.EXE'%n,flush=True);f=out+'/%s.EXE'%n
        try: open(f,'wb').write(globals()[n]())
        except Exception as x: print('   failed: %s'%x);res.append((n,f,None));continue
        res.append((n,f,subprocess.run(['cmp','-s',f,R+'/%s.EXE'%n]).returncode))
    ok=True;print()
    for n,f,c in res:
        b=open(f,'rb').read() if os.path.exists(f) else b'';r=open(R+'/%s.EXE'%n,'rb').read();size,h=WANT[n+'.EXE']
        good=c==0 and sha(b)==sha(r)==h and len(b)==size;ok&=good;print('%-4s %-13s %7d bytes  sha256 %s  cmp -s exit %s\n     %s'%('OK' if good else 'BAD',n+'.EXE',len(b),sha(b),c,f))
    for n,(p,h) in ARCHIVES.items():
        if sha(open(p,'rb').read())!=h: ok=False;print(n,'changed!')
    print('\n%s in %.0f s'%('all identical' if ok else 'NOT identical',time.time()-t));return 0 if ok else 1
if __name__=='__main__': sys.exit(main(sys.argv[1:]))
