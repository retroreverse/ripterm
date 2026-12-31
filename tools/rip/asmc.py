"""asmc.py [fn...]: assemble the symbolic source of functions that are not C (yet), compare, keep in work/rip/asmok when equal"""
import sys,os,shutil,collections,match,image,dos,toasm,pickle
from image import R,Ctx
from concurrent.futures import ThreadPoolExecutor
AD=image.WORK+'/asmok';os.makedirs(AD,exist_ok=True)
def main(L,show=0,W=10):
    T={}
    for n in L:
        try: T[n]=toasm.gen(n)
        except Exception as x: print('gen',n,repr(x))
    L=[n for n in L if n in T];res={}
    def run(z):
        q,ns=z
        if not ns: return
        w=image.WORK+'/cc/asm%d_%d'%(os.getpid()%1000,q);shutil.rmtree(w,ignore_errors=True);os.makedirs(w)
        for k,n in enumerate(ns): open(w+'/T%d.ASM'%k,'w',newline='\r\n').write(T[n])
        dos.run(w,['T:\\BIN\\TASM /ml /m9 T%d.ASM; >> LOG.TXT'%k for k in range(len(ns))],900);lg=open(w+'/LOG.TXT',errors='replace').read().split('\n')
        for k,n in enumerate(ns):
            p=w+'/T%d.OBJ'%k;f=toasm.FE[n];er=[l for l in lg if 'T%d.ASM('%k in l.upper() and 'rror' in l]
            if not os.path.exists(p) or er: res[n]=('E',er[:4] or [x for x in lg if '**' in x][-3:],None);continue
            r,c=match.compare(open(p,'rb').read(),{'f':match.Lin(*f[:3]),'cn':'_'+n,'asm':1},Ctx(R,R[f[0]]),n);res[n]=(r,None,c)
            if r==0: open(AD+'/%s.asm'%n,'w').write(T[n])
        shutil.rmtree(w,ignore_errors=True)
    with ThreadPoolExecutor(W) as ex: list(ex.map(run,enumerate(L[k::W] for k in range(W))))
    return res,T
if __name__=='__main__':
    L=sys.argv[1:] or [match.fname(f[0],f[1]) for f in match.FUN if not match.isok(match.fname(f[0],f[1]))]
    res,T=main(L);c=collections.Counter()
    for n in L:
        r=res.get(n);
        if r is None: continue
        c['ok' if r[0]==0 else str(r[0])[:1]]+=1
        if r[0]!=0:
            m=''
            if r[2] is not None:
                f=toasm.FE[n];o=bytes(R[f[0]].data[f[1]:f[2]]);k=next((k for k in range(min(len(o),len(r[2]))) if o[k]!=r[2][k]),min(len(o),len(r[2])));i=toasm.one(R[f[0]].data,max(f[1],f[1]+k-1));m='@%x %s | %s  %s'%(k,o[max(0,k-2):k+6].hex(),bytes(r[2][max(0,k-2):k+6]).hex(),i and i.mnemonic+' '+i.op_str)
            print(n,r[0],m,(r[1] or [''])[:2])
    print(c)
