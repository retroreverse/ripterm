"""greedy search with structural rewrites: gotos replaced by a copy of what they lead to (BCC merges equal tails again),
compiler temporaries removed, plain pointer increments, register storage class.   natural.py [-m maxscore] [-r rounds] [fn ...]"""
import sys,os,re,pickle,random,multiprocessing as mp,cparse,mut,match,image
from permute import FE,PD,work
from mut import count,jumps,tmap,allst,used
def size(t): return 1+sum(size(x) for x in t if isinstance(x,tuple))
BL=('while','do','for','switch')
def has(t,k):
    """break/continue that leaves t"""
    if t[0]==k: return True
    if t[0] in('while','do','for') or t[0]=='switch' and k=='break': return False
    return any(isinstance(x,tuple) and x and (has(x,k) if isinstance(x[0],str) else any(has(y,k) for y in x if isinstance(y,tuple))) for x in t)
def final(x): return jumps(x) or x[0]=='if' and x[3] is not None and bool(x[2][1]) and bool(x[3][1]) and final(x[2][1][-1]) and final(x[3][1][-1])
def scan(body):
    """[(path of goto, ctx)], {label: (block path, index, ctx)}; ctx = (loop, breaker, k)"""
    G=[];L={}
    def bl(b,path,loop,brk,k):
        S=b[1]
        for i,x in enumerate(S):
            here=path+(1,i);nk=('seq',path,i+1,k,loop,brk)
            if x[0]=='goto': G.append((here,x[1],loop,brk))
            elif x[0]=='label': L[x[1]]=(path,i,loop,brk,k)
            for q,y in enumerate(x):
                if isinstance(y,tuple) and y and y[0]=='block':
                    if x[0] in('while','do','for'): bl(y,here+(q,),here,here,('cont',here))
                    elif x[0]=='switch': bl(y,here+(q,),loop,here,nk)
                    else: bl(y,here+(q,),loop,brk,nk)
    bl(body,(),None,None,('end',));return G,L
def at(t,p):
    for i in p: t=t[i]
    return t
def cont(body,lab,gl,gb,cap):
    """statements executed from a label on, valid where the loop is gl and the breaker gb; None if it cannot be written there"""
    path,i,loop,brk,k=lab;o=[];z=0;n=0
    st=('seq',path,i+1,k,loop,brk)
    while n<60:
        n+=1
        if st[0]=='end': o.append(('ret',None));return o
        if st[0]=='cont':
            if st[1]!=gl: return None
            o.append(('continue',));return o
        _,path,i,k,loop,brk=st;S=at(body,path)[1]
        # directly behind the statement that a break leaves
        if gb is not None and gb[:-2]==path and all(x[0]=='label' for x in S[gb[-1]+1:i]) and i>gb[-1]: o.append(('break',));return o
        if i>=len(S): st=k;continue
        x=S[i];st=('seq',path,i+1,k,loop,brk)
        if x[0]=='label': continue
        if x[0] in('case','default','decl'):
            if x[0]=='decl': return None
            continue
        if x[0]=='goto': o.append(x);return o
        if has(x,'break') and brk!=gb or has(x,'continue') and loop!=gl: return None
        if any(y[0]=='label' for y in (allst(x) if x[0]=='block' else [w for q in x if isinstance(q,tuple) and q and q[0]=='block' for w in allst(q)])): return None
        z+=size(x);o.append(x)
        if z>cap: return None
        if final(x): return o
    return None
def put(t,path,new):
    if len(path)==2: L=t[1];i=path[1];return ('block',L[:i]+tuple(new)+L[i+1:])
    i=path[0];return t[:i]+(put(t[i],path[1:],new),)+t[i+1:]
def tidy(body):
    for _ in range(4):
        U=used(body)
        def f(t):
            if t[0]!='block': return t
            o=[];dead=False
            for x in t[1]:
                if x[0]=='label' and x[1] not in U: continue
                if x[0] in('label','case','default'): dead=False
                if dead and not any(y[0] in('label','case') for y in (w for q in x if isinstance(q,tuple) and q and q[0]=='block' for w in allst(q))): continue
                o.append(x)
                if final(x): dead=True
            return ('block',tuple(o))
        b=tmap(body,f)
        if b==body: break
        body=b
    return body
def ngoto(b): return sum(x[0]=='goto' for x in allst(b))
INC=re.compile(r'')
def incs(body):
    def f(t):
        if t[0]=='post' and t[2][0]=='un' and t[2][1]=='*' and t[2][2][0]=='cast' and t[2][2][1]=='int *':
            e=t[2][2][2]
            if e[0]=='cast' and e[1]=='char *' and e[2][0]=='un' and e[2][1]=='&' and e[2][2][0]=='id': return ('post',t[1],e[2][2])
        return t
    return tmap(body,f)
def regs(body,on):
    L=[]
    for x in body[1]:
        if x[0]=='decl':
            d=x[1]
            if on and not d.startswith('register') and re.match(r'(unsigned |)(int |)r\d',d): d='register '+d
            if not on and d.startswith('register '): d=d[9:]
            x=('decl',d)
        L.append(x)
    return ('block',tuple(L))
def selfs(body):
    """x = x at the end of blocks: keeps BCC from merging the tail"""
    v=next(iter(mut.scalars(body)),None)
    if v is None: return
    s=('expr',('asg','=',('id',v),('id',v)))
    def go(b,path):
        for i,x in enumerate(b[1]):
            if x[0] in('goto','break','continue') or x[0]=='ret' and i: yield put(body,path+(1,i),(s,x))
            for q,y in enumerate(x):
                if isinstance(y,tuple) and y and y[0]=='block':
                    if x[0]!='switch' and y[1] and not jumps(y[1][-1]) and not(y[1][-1]==s): yield put(body,path+(1,i,q,1,len(y[1])-1),(y[1][-1],s))
                    yield from go(y,path+(1,i,q))
    yield from go(body,())
def nbs(body):
    o=[]
    def add(tag,f):
        try:
            b=f()
            if b and b!=body: o.append((tag,b))
        except Exception: pass
    G,L=scan(body)
    for cap in(60,250,700):
        for p,l,gl,gb in G:
            def one(p=p,l=l,gl=gl,gb=gb):
                c=cont(body,L[l],gl,gb,cap);return tidy(put(body,p,c)) if c else None
            add('goto',one)
        def alls(only=None):
            b=body;ch=0
            for _ in range(80):
                g,l2=scan(b);done=True
                for p,l,gl,gb in g:
                    if only and l!=only: continue
                    c=cont(b,l2[l],gl,gb,cap)
                    if c and c!=[('goto',l)]: b=tidy(put(b,p,c));done=False;ch+=1;break
                if done or size(b)>6*size(body): break
            return b if ch else None
        add('gotos',alls)
        for l in set(x[1] for x in G): add('label',lambda:alls(l))
    add('inc',lambda:incs(body));add('reg',lambda:regs(body,1));add('noreg',lambda:regs(body,0));add('noread',lambda:mut.noread(body))
    for f in(mut.inline,mut.props):
        try:
            for b in f(body): o.append((f.__name__,b))
        except Exception: pass
    try:
        for b in selfs(body): o.append(('self',b))
    except Exception: pass
    return o
def main(names,rounds,mx):
    res=pickle.load(open(image.WORK+'/res.pkl','rb'));pool=mp.Pool(int(os.environ.get('PJ','15')));cur={};J=[];X={}
    for n in names or [n for n in FE if not match.isok(n)]:
        r=res.get(FE[n][:2]);C=[]
        if os.path.exists(PD+'/%s.c'%n): C.append(open(PD+'/%s.c'%n).read())
        if r and r[1]: C.append(r[1])
        if os.path.exists(image.WORK+'/hand/%s.try.c'%n): C.append(open(image.WORK+'/hand/%s.try.c'%n).read())
        for q,t in enumerate(C):
            try: pre,b=cparse.parse(t,n);X[n,q]=(pre,b);J.append((n,q,cparse.show(pre,b)))
            except Exception as e: print('parse',n,str(e)[:80])
    def ev(J):
        random.shuffle(J)
        for r in pool.imap_unordered(work,[J[k:k+48] for k in range(0,len(J),48)]): yield from r
    for n,q,sc in ev(J):
        if n not in cur or sc<cur[n][0]: cur[n]=(sc,)+X[n,q]
    cur={n:c for n,c in cur.items() if 0<c[0]<mx};act=set(cur);seen={n:set() for n in cur};base={n:c[0] for n,c in cur.items()};ok=[]
    print('start',len(cur),'total %.0f'%sum(base.values()),flush=True)
    for rd in range(rounds):
        J=[];M={}
        for n in act:
            sc,pre,b=cur[n]
            for k,(tag,b2) in enumerate(nbs(b)):
                h=hash(b2)
                if h in seen[n]: continue
                seen[n].add(h)
                try: t=cparse.show(pre,b2)
                except Exception: continue
                M[n,k]=(b2,tag);J.append((n,k,t))
        G={}
        for n,k,sc in ev(J): G.setdefault(n,[]).append((sc,k))
        nx=set();tags={}
        for n,L in G.items():
            sc,pre,b=cur[n];s,k=min(L,key=lambda z:(z[0],ngoto(M[n,z[1]][0]),size(M[n,z[1]][0])));b2,tag=M[n,k]
            if s<sc or s==sc and ngoto(b2)<ngoto(b): cur[n]=(s,pre,b2);nx.add(n);tags[tag]=tags.get(tag,0)+1
            if cur[n][0]==0: ok.append(n);nx.discard(n)
            elif cur[n][0]<9000: open(PD+'/%s.c'%n,'w').write(cparse.show(*cur[n][1:]))
        act=nx;print('round %d: %d tries, active %d, total %.0f, equal %d (%d bytes) %s'%(rd+1,len(J),len(act),sum(c[0] for c in cur.values()),len(ok),sum(FE[n][2]-FE[n][1] for n in ok),tags),flush=True)
        if not act: break
    print('equal',*ok)
    for n in sorted(cur,key=lambda n:cur[n][0]):
        if cur[n][0]<base[n]: print(n,'%g -> %g'%(base[n],cur[n][0]),end='; ')
    print()
if __name__=='__main__':
    a=sys.argv[1:];o={'-r':12,'-m':400}
    while a and a[0] in o: o[a[0]]=float(a[1]);a=a[2:]
    main(a,int(o['-r']),o['-m'])
