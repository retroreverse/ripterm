"""link.py: build module objects from the matched functions and link RIPTERM.EXE with TLINK 5.1"""
import os,sys,struct,shutil,io,contextlib,re,json,collections
import image,match,objs,join,dos,omf,libdata
from image import *
W=image.WORK+'/lk'
def rows():
    """(name of module, region, start, end) in segment table order"""
    o=[];k=0
    for i,t in enumerate(T):
        if t[2]==1 and i>0 and t[1]>t[3]: o.append((i,'m%03d'%i,'root',t[0]*16+t[3],t[0]*16+t[1]))
        if t[2]==3: k+=1;o.append((i,'v%03d'%k,'ov%02d'%k,0,len(R['ov%02d'%k].data)))
    o.append((314,'m314','root',0x39ce0,0x3a27a))
    return o
APPDATA=(0x94,0xb396);LIBDATA=(0xba0a,0xc9b0)
def refs(S):
    """who refers to which function / data address"""
    F=set();G=set()
    for n,(f,k,b) in S.items():
        m,_=omf.parse(b)
        for g in m.segs:
            if g:
                for x in g['fix']:
                    if x[4][0]&3==2:
                        e=m.ext[x[4][1]]
                        if e.startswith('_g_'): G.add(int(e[3:],16))
                        elif join.canon(e): F.add(join.canon(e))
    return F,G
DATA=image.WORK+'/data'
def dataobjs():
    """compile / assemble the variables of every module"""
    w=image.WORK+'/cc/data';shutil.rmtree(w,ignore_errors=True);os.makedirs(w);F=sorted(os.listdir(DATA));
    for f in F: open(w+'/'+f,'w',newline='\r\n',encoding='latin1').write(open(DATA+'/'+f,encoding='latin1').read())
    C=[f for f in F if f[-1]=='C'];dos.run(w,['T:\\BIN\\BCC -c -ml -d -w- %s >> LOG.TXT'%' '.join(C[i:i+8]) for i in range(0,len(C),8)]+['T:\\BIN\\TASM /ml %s; >> LOG.TXT'%f for f in F if f[-1]=='M'],600)
    lg=open(w+'/LOG.TXT',errors='replace').read();er=[l for l in lg.split('\n') if 'rror ' in l and 'messages:' not in l]
    if er: print(len(er),'errors',er[:10])
    return {f.split('.')[0][:-1]:open(w+'/'+f.split('.')[0]+'.OBJ','rb').read() for f in F}
NEED=set();FN=set()
def main():
    with contextlib.redirect_stdout(io.StringIO()): S=objs.main()
    F,G=refs(S);Dn,Cn,_=libdata.scan();shutil.rmtree(W,ignore_errors=True);os.makedirs(W)
    A2=sorted((v,n) for n,v in Dn.items() if n not in('DATASEG@',) and v in(0x7f,) or v>=0xb396)
    KN={0xa70:'F_FTOL@',0x21b8:'_coreleft',0x4465:'_fnmerge',0x4490:'_fnsplit',0x5bb2:'_read',0x6e8f:'_write'}      # thunks with several possible names
    def libname(x):
        m=re.match(r'_?lib_([0-9a-f]+)$',x)
        if not m: return x
        if int(m[1],16) in KN: return KN[int(m[1],16)]
        c=sorted(Cn.get(int(m[1],16),()),key=lambda q:(not q.startswith(('N_','F_')),q));
        if not c: P['lib'].add(x);return x
        return c[0]
    P=collections.defaultdict(set)
    DO=dataobjs();used=set()
    for b in DO.values(): F|={join.canon(n) for n in omf.parse(b)[0].ext if n and join.canon(n)}
    F.discard('f_1b1c0')
    names={}
    for i,nm,reg,lo,hi in rows():
        fs=[(n,f[1],f[2]-f[1],k,b) for n,(f,k,b) in S.items() if f[0]==reg and lo<=f[1]<hi]
        if not fs: P['no source'].add((nm,i,hex(lo),hex(hi)));continue
        fs.sort(key=lambda q:q[1]);p=lo
        for n,o,z,k,b in fs:
            if o!=p: P['gap'].add((nm,hex(p),hex(o)))
            p=o+z
        if p<hi and any(R[reg].data[p:hi]): P['gap'].add((nm,hex(p),hex(hi)))
        if reg=='root': pub=[n for n,*_ in fs if n in F]+[x for x in F if x[0]=='f' and lo<=int(x[2:],16)<hi and x not in S]
        else:
            q=reg[2:];pub=['o%s_%04x'%(q,o) for o in reversed(R[reg].ent)]      # TLINK numbers the stub entries from the last public back
        ob,bad,own=join.join(nm.upper(),nm.upper()+'_TEXT',lo,fs,pub,libname,size=hi-lo,ovl=reg!='root',**{9:dict(tasm=True),314:dict(cls='',align=3),55:dict(align=2),91:dict(align=2,tasm=True),92:dict(align=2,tasm=True),93:dict(align=2,tasm=True),94:dict(align=2,tasm=True),}.get(i,{}),data=DO.get(nm.upper()));used.add(nm.upper())
        if bad: P['bad'].update(bad)
        for x in pub:
            if x not in own: P['no label'].add(x)
        names[nm]=ob
    # library data by its own name
    for nm,ob in names.items(): open(W+'/%s.OBJ'%nm.upper(),'wb').write(ob)
    X=[(r,'m%03d'%r) for r in (4,7,53,73,81,98)]
    for r,n in X: open(W+'/%s.OBJ'%n.upper(),'wb').write(join.dataonly(n.upper(),DO.get(n.upper()),[('CONST','CONST')] if r==98 else ()));used.add(n.upper())
    if set(DO)-used: print('data without a module',sorted(set(DO)-used))
    json.dump([[a,b,c,d,e] for a,b,c,d,e in sorted(rows()+[(r,n,'root',0,0) for r,n in X]) if b in names or a in [x[0] for x in X]],open(W+'/rows.json','w'))
    for k,v in P.items(): print(k,len(v),sorted(v)[:12])

def tlink(over=None):
    """BGIOBJ, TLIB and TLINK 5.1 as the author must have run them"""
    rw=json.load(open(W+'/rows.json'));shutil.copy(ROOT+'/toolchain/bgi/BGIOBJ.EXE',W);shutil.copy(ROOT+'/toolchain/bgi/EGAVGA.BGI',W)
    M=[r for r in rw if r[2]=='root' and r[0]<56];V=[r for r in rw if r[2]!='root'];L=[r for r in rw if r[2]=='root' and 58<r[0]<200];Z=[r for r in rw if r[0]==314]
    U=lambda r:r[1].upper()+'.OBJ'
    open(W+'/LIB.RSP','w',newline='').write('RIPLIB.LIB /P64 '+' &\r\n'.join('+'+U(r) for r in L)+'\r\n')
    obs=['T:\\LIB\\C0L.OBJ']+[U(r) for r in M]+['EGAVGA.OBJ']+[U(r) for r in Z]+['/o+']+[U(r) for r in V]+['/o-']
    open(W+'/RIP.RSP','w',newline='').write('/c /s /o- '+' +\r\n'.join(obs)+'\r\nRIPTERM.EXE\r\nRIPTERM.MAP\r\nT:\\LIB\\OVERLAY.LIB T:\\LIB\\GRAPHICS.LIB RIPLIB.LIB T:\\LIB\\EMU.LIB T:\\LIB\\MATHL.LIB T:\\LIB\\CL.LIB\r\n')
    dos.run(W,['date 07/15/1993','BGIOBJ /F EGAVGA EGAVGA.OBJ _EGAVGA_driver_far > BGI.TXT','T:\\BIN\\TLIB @LIB.RSP > LIB.TXT','T:\\BIN\\TLINK @RIP.RSP > LINK.TXT'],300)
    for f in ('BGI.TXT','LIB.TXT','LINK.TXT'): print(f,open(W+'/'+f,errors='replace').read()[-900:] if os.path.exists(W+'/'+f) else 'none')
if __name__=='__main__':
    if sys.argv[1:]!=['l']: main()
    tlink()
