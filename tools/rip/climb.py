"""search over the decompiler's choice points, scored by recompiling"""
import sys,os,json,pickle,random,time,shutil,collections,multiprocessing as mp,hashlib
import match,image,dos,score,bcdec
from image import R,Ctx
FE={match.fname(f[0],f[1]):f for f in match.FUN}
BEST=image.WORK+'/best.json'
def load(): return json.load(open(BEST)) if os.path.exists(BEST) else {}
def work(a):
    """a: (tag,[(name,x)]) -> [(name,x,score,points)]"""
    tag,L=a;w=image.WORK+'/cc/k%d'%os.getpid();shutil.rmtree(w,ignore_errors=True);os.makedirs(w);J=[];out=[];seen={}
    for n,x in L:
        f=FE[n]
        try: D,tx=match.source(*f[:3],{'x':frozenset(x)})
        except Exception as e: out.append((n,x,99999,None,'U '+str(e)[:60]));continue
        D['cn']='_'+n if 'pascal' not in D['head'] else n.upper()
        h=(n,tx);pts=sorted(D['f'].points)
        if h in seen: seen[h][3].append((x,pts));continue
        z=(len(J),n,D,[(x,pts)]);seen[h]=z;J.append(z);open(w+'/T%d.C'%z[0],'w',newline='\r\n').write(tx)
    if J:
        ids=[z[0] for z in J]
        dos.run(w,match.cmds([('T%d'%z[0],match.opt(*FE[z[1]][:2])) for z in J]),1200)
    for q,n,D,xs in J:
        f=FE[n];p=w+'/T%d.OBJ'%q
        if not os.path.exists(p): sc=9999
        else:
            r,c=match.compare(open(p,'rb').read(),D,Ctx(R,R[f[0]]),n)
            if r==0: match.saveok(n,open(w+'/T%d.C'%q,newline='').read().replace('\r\n','\n'))
            sc=0 if r==0 else 9998 if c is None else max(0.1,score.score(bytes(R[f[0]].data[f[1]:f[2]]),c))
        for x,pts in xs: out.append((n,x,sc,pts,''))
    shutil.rmtree(w,ignore_errors=True)
    return out
def runall(pool,items,chunk=96):
    random.shuffle(items);C=[(k,items[k:k+chunk]) for k in range(0,len(items),chunk)]
    for r in pool.imap_unordered(work,C): yield from r
def main(rounds=6,cap=60,only=None,maxsize=99999):
    B=load();t0=time.time();pool=mp.Pool(15);cur={}
    names=[n for n in FE if not match.isok(n) and (not only or n in only) and FE[n][2]-FE[n][1]<=maxsize]
    items=[(n,()) for n in names]+[(n,tuple(B[n])) for n in names if B.get(n)]
    for n,x,sc,pts,m in runall(pool,items):
        if n not in cur or sc<cur[n][0]: cur[n]=(sc,x,pts,m)
    def rep(tag):
        ok=[n for n in names if cur[n][0]==0];print('%s: new OK %d/%d functions %d bytes; total score %.0f  %.0fs'%(tag,len(ok),len(names),sum(FE[n][2]-FE[n][1] for n in ok),sum(c[0] for c in cur.values() if c[0]<9000),time.time()-t0),flush=True)
        B.update({n:list(cur[n][1]) for n in names if cur[n][1] or n in B});json.dump(B,open(BEST,'w'),indent=0,sort_keys=True)
    rep('start');act={n for n in names if 0<cur[n][0]<99999};tried=collections.defaultdict(set)
    for rd in range(rounds):
        items=[]
        for n in act:
            sc,x,pts,_=cur[n]
            c=[tuple(sorted(set(x)^{p})) for p in pts or ()];c=[y for y in c if y not in tried[n]];random.shuffle(c)
            if len(c)<cap//3 and rd and pts:
                for _ in range(cap//3): 
                    y=tuple(sorted(set(x)^set(random.sample(pts,min(len(pts),2)))))
                    if y not in tried[n]: c.append(y)
            c=c[:cap];tried[n]|=set(c);items+=[(n,y) for y in c]
        imp=set()
        for n,x,sc,pts,m in runall(pool,items):
            if sc<cur[n][0]: cur[n]=(sc,x,pts,m);imp.add(n)
        rep('round %d (%d tries, %d improved)'%(rd+1,len(items),len(imp)));act={n for n in act if cur[n][0]>0 and (n in imp or rd<1 or len(tried[n])<cap*2)}
        if not act: break
    pool.close();return cur
if __name__=='__main__':
    a=sys.argv[1:];main(int(a[0]) if a else 6,int(a[1]) if len(a)>1 else 60)
