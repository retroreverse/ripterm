"""Decompile functions, compile them with BC++ 3.1 in batches, and compare every byte."""
import re,sys,os,pickle,struct,shutil,time,traceback,collections
from concurrent.futures import ThreadPoolExecutor
import image,bcdec,omf,dos
from image import R,Ctx
FUN=pickle.load(open(image.WORK+'/funcs.pkl','rb'))
def _join(F):
    o=[];F=list(F)
    for f in F:
        b=R[f[0]].data[f[1]:f[1]+5]
        if o and o[-1][0]==f[0] and o[-1][2]==f[1] and b[:1] in(b'\x5f',b'\x5e',b'\x5d') or b[:3]==b'\x8b\xe5\x5d': o[-1]=(o[-1][0],o[-1][1],f[2],f[3],o[-1][4])
        else: o.append(f)
    return o
BGI=(0x1b1c0,0x1c772)      # EGAVGA.BGI of the compiler, linked in with BGIOBJ
TAIL={0x183e2,0x19b20}     # ends of switch tables that look like functions
FUN=[f for f in _join(FUN) if f[0]!='root' or f[1]<0x25e10 and not BGI[0]<=f[1]<BGI[1]]
FUN=[(f[0],f[1],{0x181d2:0x183e9,0x19825:0x19b2a}.get(f[1],f[2]) if f[0]=='root' else f[2])+tuple(f[3:]) for f in FUN if not(f[0]=='root' and f[1] in TAIL)]
_TAIL=[0x39ce0,0x39d04,0x39d3c,0x39d8c,0x39dac,0x39dce,0x39e8c,0x39f5c,0x3a02b,0x3a0fe,0x3a27a]      # the module behind the stack
FUN+=[('root',a,b)+tuple(FUN[0][3:]) for a,b in zip(_TAIL,_TAIL[1:])]
# functions without a frame that follow a switch table: the first scan did not see where they start
SPLIT={}
def _split(F):
    o=[]
    for f in F:
        c=[f[1]]+[x for x in SPLIT.get(f[0],()) if f[1]<x<f[2]]+[f[2]]
        o+=[(f[0],a,b)+tuple(f[3:]) for a,b in zip(c,c[1:])]
    return o
FUN0=_split(FUN)
MERGE=[('root',0x19b94,0x1b1b1)]        # assembler modules: one source for the whole range (SPAWNO)
FUN=[f for f in FUN0 if not any(r==f[0] and a<f[1]<b for r,a,b in MERGE)]
FUN=[next(((f[0],f[1],b)+tuple(f[3:]) for r,a,b in MERGE if (r,a)==f[:2]),f) for f in FUN]
OPT=os.environ.get('OPT','-d -O1 -k')
OPTSEG={x:'-d -O2 -k' for x in (0x808,0xa35,0xa74,0x15fa)}      # segments built with other switches
MODS=sorted((t[0]*16+t[3],t[0]) for t in image.T if t[2]==1)+[(0x39ce0,0x39ce)]
def module(s): return [g for a,g in MODS if a<=s][-1]      # segment of the module a root function belongs to
OPTF={'f_15fa0':'-d -O1 -k'}
NCHK=os.environ.get('NOPT','-N')      # 0x24160-0x25e0f: a library built with stack checks
def opt(reg,s):
    if fname(reg,s) in OPTF: return OPTF[fname(reg,s)]
    if reg!='root': return OPT+' -Yo'
    if 0x24160<=s<0x25e10: return NCHK
    return OPTSEG.get(module(s),OPT)
def cmds(items):
    """items [(basename,opt)] -> BCC command lines, 8 files each"""
    g={}
    for n,o in items: g.setdefault(o,[]).append(n)
    return ['T:\\BIN\\BCC -c -ml %s -w- -IT:\\INCLUDE %s >> LOG.TXT'%(o,' '.join(x+'.C' for x in ns[k:k+8])) for o,ns in g.items() for k in range(0,len(ns),8)]
def fname(reg,s): return 'f_%05x'%s if reg=='root' else 'o%s_%04x'%(reg[2:],s)
def source(reg,s,e,opts=None):
    ctx=Ctx(R,R[reg]);n=fname(reg,s);D=bcdec.decompile(R[reg].data,s,e,ctx,n,opts);return D,text(D,ctx,n)
UNS={'strlen','fread','fwrite'}
INTR={'__int__':'void cdecl __int__(int);','__inportb__':'unsigned char cdecl __inportb__(unsigned);','__outportb__':'unsigned char cdecl __outportb__(unsigned, unsigned char);',
      '__inportw__':'unsigned cdecl __inportw__(unsigned);','__outportw__':'unsigned cdecl __outportw__(unsigned, unsigned);','__emit__':'void __emit__(unsigned char, ...);'}
def externs(r,ctx,name,local):
    o=[];stub=[];P={}
    for nm,n,at in r.need:
        c=ctx.cname(nm);q=P.setdefault(nm,[2,[]]);q[0]=max(q[0],n)
        if any(x=='c' for x in at) or 1:
            q[1].append(at)
    for t,n in sorted(r.X.items()):
        if isinstance(n,tuple):
            pos,w,sg=n;ty='int' if sg=='s' else 'unsigned';o.append('%s { %s%s b:%d; };'%(t,'unsigned x:%d; '%pos if pos else '',ty,w))
        else: o.append('%s { char c[%d]; };'%(t,n))
    for off,z in sorted(r.G.items()):
        if 0xd192<=off<0xd2e2: o.append('extern char far g_%04x[];'%off);r.farg=1;continue      # the port table, declared far
        if len(z)==1 and max(z)>0:
            n=max(z);t='char far *' if n==4 and ('g',off) in r.ptr else ('unsigned ' if ctx.gsign(off,n)=='u' else '')+r.CT[n]+' ';o.append('extern %sg_%04x;'%(t,off))
        else: o.append('extern char g_%04x[];'%off)
    for nm,(n,ats) in sorted(P.items()):
        if nm==name: continue
        if nm in INTR:
            o.insert(0,INTR[nm]);continue
        pr=''
        L=[a for a in ats if 'c' in a]
        if L: pr=', '.join({'c':'char','l':'char far *','i':'int'}[x] for x in L[0])
        t='long' if n==4 else 'unsigned' if c in UNS else 'int';dist='near' if nm in getattr(r,'nears',()) else 'far'
        if nm in bcdec.FAST: stub.append({'f_2c3c1':'void near _fastcall f_2c3c1(int p0, unsigned char p1) { }','f_2c3b0':'unsigned char near _fastcall f_2c3b0(int p0) { return 0; }'}[nm]);continue
        if nm in local: stub.append('%s %s %s(%s) { }'%(t,dist,ctx.cname(nm),', '.join('%s p%d'%({'c':'char','l':'char far *','i':'int'}[x],k) for k,x in enumerate(L[0])) if L else ''))
        else: o.append('extern %s %s %s(%s);'%(t,dist,ctx.cname(nm),pr))
    return o,stub
def text(D,ctx,name):
    r=D['r'];f=D['f'];loc=set();nears=set()
    for i in f.ins.values():
        if i.mnemonic=='call' and i.operands[0].type==2:
            nm=ctx.callname(i)
            if bytes(ctx.r.data[i.address-2:i.address])==b'\x90\x0e': continue      # far call shortened by TLINK
            loc.add(nm)
            if not any(q.op_str=='cs' and q.address+q.size==i.address for q in(f.ins.get(i.address-1),) if q is not None): nears.add(nm)
    r.nears=nears
    o,stub=externs(r,ctx,name,loc)
    if '__abs__' in ''.join(D['body']): o.insert(0,'int cdecl __abs__(int);')
    if 'MK_FP' in ''.join(D['body']): o.insert(0,'#define MK_FP(s,o) ((void _seg *)(s) + (void near *)(o))')
    hd=D['head']
    if name in {ctx.cname(q[0]) for q in r.need}:       # recursive: an old-style definition keeps the calls unchecked
        m=re.match(r'(.*?)\((.*)\)$',hd)
        if m and m[2]!='void':
            ps=m[2].split(', ');hd='%s(%s)\n%s'%(m[1],', '.join(re.search(r'\w+$',p)[0] for p in ps),'\n'.join('    %s;'%p for p in ps))
    return '\n'.join(o+['']+stub+['',hd,'{']+D['body']+['}',''])
def compare(obj,D,ctx,name):
    """0 = identical; else (reason)"""
    try: m,_=omf.parse(obj)
    except Exception as e: return 'obj %r'%e,None
    pub={n:o for n,s,o in m.pub if s==1}
    n=D['cn']
    if n not in pub: n=next((x for x in pub if x.lower().strip('_@')==n.lower().strip('_@')),n)
    if n not in pub: return 'no symbol',None
    sg=m.segs[1];lo=pub[n];hi=sg['len'] if D.get('asm') else min([sg['len']]+[o for o in pub.values() if o>lo]);c=bytearray(sg['data'][lo:hi])
    f=D['f'];d=ctx.r.data;s,e=f.start,f.end
    # code only runs to the last instruction, tables follow
    code=max(i.address+i.size for i in f.ins.values())
    end=max([code]+[t[4] for t in f.sw.values()])
    base=getattr(f,'base',ctx.codebase(s));o=bytearray(d[s:e]);o=o if any(o[end-s:]) else o[:end-s];bad=[]
    for (p,loc,mm,fr,tg,dp,sz) in sg['fix']:
        if p<lo: continue
        q=p-lo
        if q+sz>len(o) or q+sz>len(c): continue
        ex=m.ext[tg[1]] if tg[0]==2 else None
        if ex is not None:
            if ex=='_g_d192' and D.get('asm') and struct.unpack_from('<H',o,q)[0] in(0x3895,2): c[q:q+2]=o[q:q+2]      # the port table by its own segment, 3895:0002
            elif ex.startswith('_g_'):
                add=struct.unpack_from('<H',c,q)[0]
                if loc in(1,5): struct.pack_into('<H',c,q,(int(ex[3:],16)+dp+add)&0xffff)
                elif loc==2: struct.pack_into('<H',c,q,image.DG)
                else: struct.pack_into('<HH',c,q,(int(ex[3:],16)+dp+add)&0xffff,image.DG)
            elif loc==3 and q and c[q-1]==0x9a and bytes(o[q-1:q+2])==b'\x90\x0e\xe8' and s+q+2 not in ctx.r.rel:
                n_=ctx.local(s+q+4+struct.unpack_from('<h',o,q+2)[0])
                if ex in(n_,'_'+n_) or ex.upper()==n_.upper(): c[q-1:q+4]=o[q-1:q+4]
            elif loc==3:
                of,se=struct.unpack_from('<HH',o,q)
                if s+q+2 in ctx.r.rel and (ex in(ctx.name(se,of),'_'+ctx.name(se,of)) or ex in image.LIB.get(se*16+of,())): c[q:q+4]=o[q:q+4]
            elif loc in(1,2,5) :
                # function address split in two words
                c[q:q+2]=o[q:q+2] if (loc==2)==(s+q in ctx.r.rel) else c[q:q+2]
            elif mm==0 and D.get('asm') and ex[:3] in('_f_','_o%s'%name[1:2]):
                t=int(ex.split('_')[-1],16)-(s+q+sz)
                if loc==1: struct.pack_into('<H',c,q,t&0xffff)
                elif loc==0 and -128<=t<128: c[q]=t&255
            elif mm==0 and loc==1: pass
        elif loc==2 and not(ex is None and tg[0]==0 and m.segs[tg[1]]['cls']=='CODE'): struct.pack_into('<H',c,q,image.DG)
        elif tg[0]==0:   # segment target: own code (switch tables) or DGROUP
            nm=m.segs[tg[1]]['cls']
            if nm=='CODE' and loc==2 and D.get('asm') and s+q in ctx.r.rel and struct.unpack_from('<H',o,q)[0]==(base>>4 if ctx.r.sec==0 else ctx.r.seg): c[q:q+2]=o[q:q+2]
            if nm=='CODE' and loc in(1,5):
                v=(struct.unpack_from('<H',c,q)[0]+dp-lo+s-base)&0xffff;k=next((x for x,y in pub.items() if y!=lo and y==struct.unpack_from('<H',c,q)[0]+dp),None);v=(int(k.split('_')[-1],16)-base)&0xffff if k else v;struct.pack_into('<H',c,q,v)
        elif tg[0]==1 or loc==2: struct.pack_into('<H',c,q,image.DG)
    inv={v:k for k,v in pub.items()}
    for a,i in f.ins.items():
        if i.mnemonic=='call' and i.operands[0].type==2:
            q=a-s
            if q+3<=len(c) and c[q]==0xe8:
                t=(lo+q+3+struct.unpack_from('<h',c,q+1)[0])&0xffff
                if inv.get(t) in(ctx.callname(i),'_'+str(ctx.callname(i)),'@'+str(ctx.callname(i)).upper(),'@'+str(ctx.callname(i))): c[q+1:q+3]=o[q+1:q+3]
                elif any(p==lo+q+1 for (p,*_) in sg['fix']): c[q+1:q+3]=o[q+1:q+3]
    if ctx.r.name!='root' and e==len(d) and len(c)<len(o)<len(c)+16 and not any(o[len(c):]): o=o[:len(c)]      # paragraph padding
    if bytes(c)==bytes(o): return 0,c
    if len(c)==len(o): return 'bytes %d'%sum(x!=y for x,y in zip(c,o)),c
    return 'len %d/%d'%(len(c),len(o)),c
class Lin:
    """stand-in for a function the decompiler cannot read: instructions in a straight line"""
    def __init__(s,reg,a,e):
        s.d=R[reg].data;s.start=a;s.end=e;s.sw={};s.ins={};p=a
        while p<e:
            i=next(image.CSD.disasm(bytes(s.d[p:p+15]),p,1),None)
            if i is None: p+=1;continue
            s.ins[p]=i;p+=i.size
def reff(f):
    for x in(frozenset(),frozenset(('rt',)),frozenset(('XL',))):
        try: return source(*f[:3],{'x':x})[0]['f']
        except Exception: pass
    return Lin(*f[:3])
def cname(D): 
    return D['head'] 
def compile_all(jobs,workers=14,tag='b'):
    """jobs: list of (key,text). returns {key:(obj|None,log)}"""
    chunks=[jobs[k::workers] for k in range(workers) if jobs[k::workers]];res={}
    def one(z):
        k,ch=z;w=image.WORK+'/cc/%s%d_%d'%(tag,os.getpid()%1000,k);shutil.rmtree(w,ignore_errors=True);os.makedirs(w)
        names=[]
        for q,(key,tx) in enumerate(ch):
            n='T%d'%q;names.append(n);open(w+'/%s.C'%n,'w',newline='\r\n').write(tx)
        dos.run(w,cmds([(n,opt(*key)) for n,(key,_) in zip(names,ch)]),1200)
        lg=open(w+'/LOG.TXT',errors='replace').read() if os.path.exists(w+'/LOG.TXT') else ''
        L=collections.defaultdict(list)
        for l in lg.split('\n'):
            if l.startswith('Error') or l.startswith('Fatal'):
                p=l.split();L[p[1].split('.')[0].upper()].append(l.strip())
        for n,(key,_) in zip(names,ch):
            p=w+'/%s.OBJ'%n;res[key]=(open(p,'rb').read() if os.path.exists(p) else None,L.get(n,[]))
    with ThreadPoolExecutor(workers) as ex: list(ex.map(one,enumerate(chunks)))
    for k in range(len(chunks)): shutil.rmtree(image.WORK+'/cc/%s%d_%d'%(tag,os.getpid()%1000,k),ignore_errors=True)
    return res
def attempt(items,verbose=0):
    """items: (key,reg,s,e,opts)"""
    J=[];DD={};out={}
    for key,reg,s,e,opts in items:
        try:
            D,tx=source(reg,s,e,opts);n=fname(reg,s);D['cn']='_'+n if 'pascal' not in D['head'] else n.upper();J.append((key,tx));DD[key]=(D,tx,Ctx(R,R[reg]),n)
        except bcdec.Unsup as x: out[key]=('U '+str(x),None,None)
        except RecursionError: out[key]=('U recursion',None,None)
        except Exception as x:
            tb=traceback.extract_tb(x.__traceback__)[-1];out[key]=('X %r @%d'%(x,tb.lineno),None,None)
    C=compile_all(J)
    for key,(D,tx,ctx,n) in DD.items():
        ob,lg=C[key]
        if ob is None: out[key]=('E '+(' '.join(lg[0].split()[3:]) if lg else 'none'),tx,None);continue
        r,c=compare(ob,D,ctx,n);out[key]=('OK' if r==0 else 'D '+r,tx,c,D)
    return out
VARIANTS=[{},{'x':('rt',)},{'x':('XL',)},{'x':('XL','rt')}]
try: BESTX=__import__('json').load(open(image.WORK+'/best.json'))
except Exception: BESTX={}
def solve(sel,variants=VARIANTS):
    import score
    out={};todo=list(sel);best={}
    for v in [None]+list(variants):
        r=attempt([((f[0],f[1]),f[0],f[1],f[2],v if v is not None else {}) for f in todo]);nx=[]
        for f in todo:
            k=(f[0],f[1]);q=r[k]
            sc=0 if q[0]=='OK' else score.score(bytes(R[f[0]].data[f[1]:f[2]]),q[2]) if len(q)>2 and q[2] is not None else 99999
            if k not in out or sc<best[k]: out[k]=q+(None,)*(4-len(q))+(v,);best[k]=sc
            if q[0]!='OK': nx.append(f)
        todo=nx
    return out
OKDIR=image.WORK+'/ok_O1k'
def saveok(n,tx):
    """matched source is kept for good: later decompiler changes cannot lose it"""
    os.makedirs(OKDIR,exist_ok=True);p=OKDIR+'/%s.c'%n
    if not os.path.exists(p): open(p,'w').write(tx)
def isok(n): return os.path.exists(OKDIR+'/%s.c'%n) or os.path.exists(OKDIR+'/%s.asm'%n)
if __name__=='__main__':
    import score
    t=time.time();sel=[f for f in FUN if (len(sys.argv)<2 or sys.argv[1] in('all','full') or fname(f[0],f[1]) in sys.argv[1:])]
    old=pickle.load(open(image.WORK+'/res.pkl','rb')) if os.path.exists(image.WORK+'/res.pkl') else {}
    if sys.argv[1:]!=['full']: sel=[f for f in sel if not isok(fname(f[0],f[1]))]
    out=solve(sel);new=0;size={(f[0],f[1]):f[2]-f[1] for f in FUN}
    for k,v in out.items():
        if v[0]=='OK': new+=1;saveok(fname(*k),v[1])
    old.update({k:v[:3]+(v[-1],) for k,v in out.items()});pickle.dump(old,open(image.WORK+'/res.pkl','wb'))
    ok=[k for k in size if isok(fname(*k))];print('OK %d/%d functions, %d/%d bytes (%d new), %.0fs'%(len(ok),len(FUN),sum(size[k] for k in ok),sum(size.values()),new,time.time()-t))
    sc=0;c=collections.Counter();b=collections.Counter()
    for k,v in out.items():
        if v[0][0]=='D' and v[2] is not None: sc+=score.score(bytes(R[k[0]].data[k[1]:k[1]+size[k]]),v[2])
        q=v[0].split(' ');z=v[0] if q[0] in 'UXE' else q[0]+' '+q[1] if len(q)>1 else q[0];c[z[:60]]+=1;b[z[:60]]+=size[k]
    print('total distance %.0f'%sc)
    for z,n in c.most_common(45): print(n,b[z],z)
