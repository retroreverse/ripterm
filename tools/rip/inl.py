"""tries the local-is-a-temporary rewrites (mut.inline, up to three deep) and #pragma inline / register variants on every open function"""
import sys,os,pickle,multiprocessing as mp,random,cparse,mut,match,permute
from permute import FE,PD,work
import image
def size(t): return 1+sum(size(x) for x in t if isinstance(x,tuple))
def gen(a):
    n,C=a;S=set();V=[]
    def add(tag,t):
        if t not in S: S.add(t);V.append((tag,t))
    for t in C:
        add('base',t);add('pragma','#pragma inline\n'+t)
        try: pre,b=cparse.parse(t,n)
        except Exception: continue
        L=[b];z=size(b)*1.3+60;seen=set()
        for d in range(3):
            M=[]
            for x in L:
                for f in(mut.inline,mut.props):
                    try: M+=list(f(x))
                    except Exception: pass
                y=mut.noread(x)
                if y: M.append(y)
            N=[]
            for x in M:
                h=hash(x)
                if h not in seen and size(x)<z: seen.add(h);N.append(x)
            L=N[:20]
            for x in L:
                try: add('inline%d'%(d+1),cparse.show(pre,x))
                except Exception: pass
    return n,V
def main():
    res=pickle.load(open(image.WORK+'/res.pkl','rb'));J=[];T={};B={}
    try: hand=pickle.load(open(image.WORK+'/hand.pkl','rb'))
    except Exception: hand={}
    names=sys.argv[1:] or [n for n in FE if not match.isok(n)];SRC=[]
    for n in names:
        C=[]
        if os.path.exists(PD+'/%s.c'%n): C.append(open(PD+'/%s.c'%n).read())
        for z in(res,hand):
            r=z.get(FE[n][:2])
            if r and r[1] and r[0][0] in'DO': C.append(r[1])
        SRC.append((n,C))
    with mp.Pool(12) as p:
        for n,V in p.imap_unordered(gen,SRC):
            for k,(g,t) in enumerate(V): T[n,k]=(g,t);J.append((n,k,t))
    print(len(J),'variants',flush=True);random.shuffle(J)
    with mp.Pool(int(os.environ.get('PJ','15'))) as p:
        for r in p.imap_unordered(work,[J[k:k+64] for k in range(0,len(J),64)]):
            for n,k,sc in r:
                b=B.setdefault(n,{});g=T[n,k][0];b[g]=min(b.get(g,(9999,0)),(sc,k))
    eq=[];im=0
    for n,b in B.items():
        s,k=min(b.values());base=b.get('base',(9999,0))[0]
        if s==0: eq.append(n);continue
        if s<base: im+=1;print(n,base,'->',s,[g for g in b if b[g]==(s,k)])
        if s<9000: open(PD+'/%s.c'%n,'w').write(T[n,k][1])
    print('equal',len(eq),sum(FE[n][2]-FE[n][1] for n in eq),' '.join(eq));print('improved',im)
if __name__=='__main__': main()
