"""objs.py: compile / assemble every matched function source, keep the objects in work/rip/objs.pkl (by source hash)"""
import os,sys,pickle,hashlib,match,image,dos,shutil
from concurrent.futures import ThreadPoolExecutor
PK=image.WORK+'/objs.pkl'
def sources():
    S={}
    for f in match.FUN:
        n=match.fname(f[0],f[1])
        for p,k in ((match.OKDIR+'/%s.c'%n,'c'),(image.WORK+'/asmok/%s.asm'%n,'asm')):
            if os.path.exists(p): S[n]=(f,k,open(p).read());break
        else: S[n]=(f,None,None)
    return S
def main():
    S=sources();O=pickle.load(open(PK,'rb')) if os.path.exists(PK) else {}
    miss=[n for n,x in S.items() if x[1] is None]
    H={n:hashlib.sha1((x[2]+match.opt(x[0][0],x[0][1])+'|'+x[1]).encode()).hexdigest() for n,x in S.items() if x[1]}
    C=[n for n,h in H.items() if S[n][1]=='c' and h not in O];A=[n for n,h in H.items() if S[n][1]=='asm' and h not in O]
    if C:
        r=match.compile_all([((S[n][0][0],S[n][0][1]),S[n][2]) for n in C],tag='o')
        for n in C:
            o=r[S[n][0][0],S[n][0][1]][0]
            if o: O[H[n]]=o
            else: print('no object',n)
    if A:
        def run(z):
            q,ns=z
            if not ns: return
            w=image.WORK+'/cc/oa%d'%q;shutil.rmtree(w,ignore_errors=True);os.makedirs(w)
            for k,n in enumerate(ns): open(w+'/T%d.ASM'%k,'w',newline='\r\n').write(S[n][2])
            dos.run(w,['T:\\BIN\\TASM /ml /m9 T%d.ASM; >> LOG.TXT'%k for k in range(len(ns))],900)
            for k,n in enumerate(ns): O[H[n]]=open(w+'/T%d.OBJ'%k,'rb').read()
        with ThreadPoolExecutor(8) as ex: list(ex.map(run,enumerate(A[k::8] for k in range(8))))
    pickle.dump(O,open(PK,'wb'));print(len(H),'sources,',len(C),'compiled,',len(A),'assembled; missing',miss)
    return {n:(S[n][0],S[n][1],O[H[n]]) for n in H if H[n] in O}
if __name__=='__main__': main()
