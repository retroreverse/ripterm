"""search over source mutations: permute.py [-r rounds] [-c candidates per round] [-m max score] [fn ...]
starts from the best source known (work/perm/fn.c, else the last run), scores by recompiling, saves equal functions to work/ok"""
import sys,os,pickle,random,time,shutil,multiprocessing as mp,re
import match,image,dos,score,cparse,mut
from image import R,Ctx
FE={match.fname(f[0],f[1]):f for f in match.FUN};PD=image.WORK+'/perm';os.makedirs(PD,exist_ok=True)
_D={}
def ref(n):
    if n not in _D:
        f=FE[n]
        _D[n]=match.reff(f)
    return _D[n]
def work(L):
    """[(n,key,text)] -> [(n,key,score)]"""
    w=image.WORK+'/cc/p%d'%os.getpid();shutil.rmtree(w,ignore_errors=True);os.makedirs(w);o=[]
    for k,(n,_,t) in enumerate(L): open(w+'/T%d.C'%k,'w',newline='\r\n').write(t)
    dos.run(w,match.cmds([('T%d'%k,match.opt(*FE[z[0]][:2])) for k,z in enumerate(L)]),1200)
    for k,(n,key,t) in enumerate(L):
        p=w+'/T%d.OBJ'%k;f=FE[n];sc=9999
        if os.path.exists(p):
            h=[l for l in t.split('\n') if re.search(r'\b%s\('%n,l) and not l.rstrip().endswith(';') and l[:1]!=' ']
            try:
                r,c=match.compare(open(p,'rb').read(),{'f':ref(n),'cn':n.upper() if h and 'pascal' in h[-1] else '_'+n},Ctx(R,R[f[0]]),n)
                if r==0: match.saveok(n,t);sc=0
                elif c is not None: sc=max(0.1,score.score(bytes(R[f[0]].data[f[1]:f[2]]),c)+0.001*abs(len(c)-f[2]+f[1]))
            except Exception: pass
        o.append((n,key,sc))
    shutil.rmtree(w,ignore_errors=True);return o
def main(names,rounds,cap,mx):
    res=pickle.load(open(image.WORK+'/res.pkl','rb'));T0=time.time();pool=mp.Pool(int(os.environ.get('PJ','15')));cur={}
    def ev(items,chunk=64):
        random.shuffle(items)
        for r in pool.imap_unordered(work,[items[k:k+chunk] for k in range(0,len(items),chunk)]): yield from r
    X={};J=[]
    for n in names or [n for n in FE if not match.isok(n)]:
        r=res.get(FE[n][:2]);C=[]
        if os.path.exists(PD+'/%s.c'%n): C.append(open(PD+'/%s.c'%n).read())
        if r and r[1] and r[0][0] in'DO': C.append(r[1])
        for q,t in enumerate(C):
            try:
                pre,b=cparse.parse(t,n);X[n,q]=(pre,b);J.append((n,q,cparse.show(pre,b)));b=mut.noread(b)
                if b: X[n,q+5]=(pre,b);J.append((n,q+5,cparse.show(pre,b)))
            except Exception as e: print('parse',n,e)
    for n,q,sc in ev(J):
        if n not in cur or sc<cur[n][0]: cur[n]=(sc,)+X[n,q]
    cur={n:c for n,c in cur.items() if 0<c[0]<mx};act=set(cur);tried={n:set() for n in cur};dry={n:0 for n in cur};ok=[]
    print('start: %d functions, total %.0f  %.0fs'%(len(cur),sum(c[0] for c in cur.values()),time.time()-T0),flush=True)
    for rd in range(rounds):
        J=[];M={}
        for n in act:
            sc,pre,b=cur[n];ms=mut.muts(b);random.shuffle(ms);k=0;S=[]
            for m in ms:
                if k>=cap: break
                try: b2=mut.apply(b,*m);t=cparse.show(pre,b2)
                except Exception: continue
                h=hash(t)
                if h in tried[n]: continue
                tried[n].add(h);M[n,k]=(b2,m);J.append((n,k,t));k+=1
            # second order when single steps are used up
            if k<cap//2:
                for _ in range(cap//2):
                    try:
                        m=random.choice(ms);b2=mut.apply(b,*m);m2=random.choice(mut.muts(b2));b2=mut.apply(b2,*m2);t=cparse.show(pre,b2)
                    except Exception: continue
                    h=hash(t)
                    if h in tried[n]: continue
                    tried[n].add(h);M[n,k]=(b2,None);J.append((n,k,t));k+=1
        G={}
        for n,k,sc in ev(J): G.setdefault(n,[]).append((sc,k))
        J2=[];M2={};imp=0
        for n,L in G.items():
            sc,pre,b=cur[n];L=sorted(L);good=[(s,k) for s,k in L if s<sc]
            if not good: dry[n]+=1;continue
            imp+=1;dry[n]=0;cur[n]=(good[0][0],pre,M[n,good[0][1]][0])
            # independent improvements together
            sel=[]
            for s,k in good:
                m=M[n,k][1]
                if m is None: continue
                p=m[0]
                if all(p[:len(q)]!=q[:len(p)] and not(m[1][0]=='s' and q[:len(p)-1]==p[:-1] or m0[1][0]=='s' and p[:len(q)-1]==q[:-1]) for q,m0 in sel): sel.append((p,m))
            if len(sel)>1 and good[0][0]>0:
                for z in range(2,min(len(sel),8)+1):
                    b2=b
                    try:
                        for p,m in sel[:z]: b2=mut.apply(b2,*m)
                    except Exception: continue
                    M2[n,z]=b2;J2.append((n,z,cparse.show(pre,b2)))
        for n,z,sc in ev(J2) if J2 else ():
            if sc<cur[n][0]: cur[n]=(sc,cur[n][1],M2[n,z])
        for n in list(act):
            if cur[n][0]==0: ok.append(n);act.discard(n)
            elif dry[n]>=3: act.discard(n)
            if 0<cur[n][0]<9000: open(PD+'/%s.c'%n,'w').write(cparse.show(*cur[n][1:]))
        print('round %d: %d tries, %d improved, equal %d (%d bytes), total %.0f, active %d  %.0fs'%(rd+1,len(J)+len(J2),imp,len(ok),sum(FE[n][2]-FE[n][1] for n in ok),sum(c[0] for c in cur.values()),len(act),time.time()-T0),flush=True)
        if not act: break
    pool.close();print('equal:',' '.join(sorted(ok)))
if __name__=='__main__':
    a=sys.argv[1:];o={'-r':8,'-c':80,'-m':60}
    while a and a[0] in o: o[a[0]]=float(a[1]);a=a[2:]
    main(a,int(o['-r']),int(o['-c']),o['-m'])
