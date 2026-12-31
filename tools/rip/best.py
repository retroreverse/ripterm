"""gathers every candidate source of the open functions (last run, hand edits, permuter, extra pickles), recompiles them with the current
switches and keeps the best one of each in work/res.pkl:  best.py [more.pkl ...]"""
import sys,os,pickle,multiprocessing as mp,match,image,permute
FE=permute.FE;W=image.WORK
def cands(extra=()):
    P=[W+'/res.pkl',W+'/hand.pkl',*extra];P=[pickle.load(open(p,'rb')) for p in P if os.path.exists(p)];o={}
    for n,f in FE.items():
        if match.isok(n): continue
        C=[]
        for r in P:
            x=r.get(f[:2])
            if x and x[1]: C.append(x[1])
        for p in(W+'/perm/%s.c'%n,W+'/hand/%s.try.c'%n):
            if os.path.exists(p): C.append(open(p).read())
        o[n]=list(dict.fromkeys(C))
    return o
if __name__=='__main__':
    o=cands(sys.argv[1:]);res=pickle.load(open(W+'/res.pkl','rb'));J=[(n,k,t) for n,C in o.items() for k,t in enumerate(C)];B={}
    with mp.Pool(15) as p:
        for r in p.imap_unordered(permute.work,[J[i:i+48] for i in range(0,len(J),48)]):
            for n,k,s in r: B[n]=min(B.get(n,(9999,0)),(s,k))
    tot=0;h=[]
    for n,(s,k) in B.items():
        if s>9000: continue
        tot+=s;h.append(s);old=res.get(FE[n][:2]);res[FE[n][:2]]=(('D','best %.1f'%s),o[n][k],None,None) if not(old and old[1]==o[n][k]) else old
    pickle.dump(res,open(W+'/res.pkl','wb'));print(len(J),'sources, open functions',len(o),'with a source',len(h),'total %.0f'%tot,'<10:',sum(s<10 for s in h),'<30:',sum(s<30 for s in h))
    import json;json.dump({n:round(s,2) for n,(s,k) in B.items()},open(W+'/best.json','w'))
