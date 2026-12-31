"""The RIPTERM.EXE load image, its VROOMM overlays, symbols and call resolution."""
import struct,os,pickle,capstone
import omf
HERE=os.path.dirname(os.path.abspath(__file__));ROOT=os.path.dirname(os.path.dirname(HERE));WORK=os.path.join(ROOT,'work','rip')
REF=os.environ.get('RIPREF',ROOT+'/work/x/rip/RIPTERM.EXE')
DG=0x2b7c;LIBEND=0x6f07
LIBDIR=ROOT+'/toolchain/bc31/LIB/'
class Region: pass
def load():
    d=open(REF,'rb').read();h=struct.unpack_from('<14H',d);hs=h[4]*16;sz=h[2]*512-(512-h[1] if h[1] else 0)
    img=d[hs:sz];rel=[struct.unpack_from('<HH',d,h[12]+4*i)[::-1] for i in range(h[3])]          # (seg,off)
    _,osz,ot,on=struct.unpack_from('<4sIII',d,sz);T=[struct.unpack_from('<4H',d,ot+8*i) for i in range(on)]   # seg, end, flags, start
    R={};r=Region();r.name='root';r.sec=0;r.data=img;r.seg=0;r.rel=set(a*16+b for a,b in rel);r.lo=0;r.hi=0x28b60;r.src={};R['root']=r
    k=0;STUB={}
    for i,t in enumerate(T):
        if t[2]!=3: continue
        k+=1;fo,cs,fs,nj=struct.unpack_from('<IHHH',img,t[0]*16+4);r=Region();r.sec=k;r.seg=t[0];r.name='ov%02d'%k
        p=sz+16+fo;b=bytearray(d[p:p+cs]);fx=struct.unpack_from('<%dH'%(fs//2),d,p+cs);r.rawrel=list(fx);r.rel=set(fx);r.idx={}
        for x in fx:                                    # the file holds segment table offsets
            v=struct.unpack_from('<H',b,x)[0];r.idx[x]=v//8;struct.pack_into('<H',b,x,T[v//8][0])
        r.data=bytes(b);r.raw=d[p:p+cs];r.lo=0;r.hi=cs;r.fpos=p;R[r.name]=r
        ent=[]
        for j in range(nj):
            q=t[0]*16+32+5*j;of=struct.unpack_from('<H',img,q+2)[0]
            if img[q:q+2]==b'\xcd\x3f': STUB[(t[0],32+5*j)]=(k,of);ent.append(of)
        r.ent=ent
    return img,rel,R,T,STUB
def libsyms(img):
    """(address -> public names) of the library modules in the image"""
    cache=WORK+'/libsyms.pkl'
    if os.path.exists(cache): return pickle.load(open(cache,'rb'))
    S={};pl=[]
    for ln,lo,hi in (('CL.LIB',0,LIBEND),('CL.LIB',0x25e10,0x28b60),('GRAPHICS.LIB',0x6f00,0x28b60),('OVERLAY.LIB',0x6f00,0x28b60)):
        low=img[lo:hi]
        for m in omf.lib(open(LIBDIR+ln,'rb').read()):
            for k,sg in enumerate(m.segs):
                if sg and sg['cls'].upper()=='CODE' and sg['len']>=6:
                    r=omf.find(low,sg)
                    if len(r)!=1: continue
                    pl.append((lo+r[0],lo+r[0]+sg['len'],ln+':'+m.name))
                    for n,s,o in m.pub:
                        if s==k: S.setdefault(lo+r[0]+o,[]).append(n)
    pickle.dump((S,pl),open(cache,'wb'));return S,pl
class Ctx:
    dgroup=DG
    def __init__(s,R,region): s.R=R;s.r=region;s.proto=PROTO;s.segs=SEGS
    def reloc(s,a):
        i=next(CSD.disasm(s.r.data[a:a+15],a,1),None)
        return i is not None and any(a+k in s.r.rel for k in range(1,i.size-1))
    def callname(s,i):
        op=i.operands
        if i.mnemonic=='lcall':
            if len(op)==2: return s.name(op[0].imm&0xffff,op[1].imm&0xffff)
            return '*far'
        if op[0].type!=capstone.x86.X86_OP_IMM: return None
        return s.local(op[0].imm&0xffffffff)
    def local(s,a):
        if s.r.sec==0: return s.lib(a) if a in LIB or a<LIBEND else 'f_%05x'%a
        return 'o%02d_%04x'%(s.r.sec,a)
    def lib(s,a):
        n=LIB.get(a)
        if not n: return 'lib_%04x'%a
        return sorted(n,key=lambda q:(not q.startswith(('N_','F_')),q.startswith('__f'),q))[0]
    def name(s,seg,off):
        if (seg,off) in STUB: return 'o%02d_%04x'%STUB[seg,off]
        a=seg*16+off
        return s.lib(a) if a in LIB or a<LIBEND else 'f_%05x'%a
    def cname(s,n): return n[1:] if n.startswith('_') and n[:2]!='__' else n
    def rettype(s,n): return 2
    def gsign(s,off,n): return GSIGN.get((off,n))
    def nparams(s,n): return NPAR.get(n)
    def params(s,n): return PARAMS.get(n)
    def funcref(s,seg,off,r):
        n=s.name(seg,off);r.need.add((n,2,()));return s.cname(n)
    def codebase(s,start):
        if s.r.sec: return 0
        return [x for x in SEGS if x*16<=start][-1]*16
    def codebases(s,start):
        if s.r.sec: return [0]
        return [x*16 for x in SEGS if x*16<=start][::-1]
CSD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_16);CSD.detail=True
img,rel,R,T,STUB=load();LIB,LIBPL=libsyms(img);SEGS=sorted({t[0] for t in T if t[2]==1}|{0x39ce})
PROTO={};PARAMS={};NPAR={};GSIGN={}
if os.path.exists(WORK+'/gsign.pkl'): GSIGN=pickle.load(open(WORK+'/gsign.pkl','rb'))
if os.path.exists(WORK+'/npar.pkl'): NPAR=pickle.load(open(WORK+'/npar.pkl','rb'))
