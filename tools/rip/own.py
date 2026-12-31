"""own.py: which module owns which part of DGROUP's initialised data / BSS (modules follow each other in link order)"""
import os,image,io,contextlib,struct,collections,re
import objs,omf,link,join
from image import *
def refs():
    with contextlib.redirect_stdout(io.StringIO()): S=objs.main()
    W=[r for r in link.rows() if r[2]!='root' or r[4]>r[3]];X=collections.defaultdict(set)
    def mod(f):
        return next(k for k,r in enumerate(W) if r[2]==f[0] and r[3]<=f[1]<r[4])
    for n,(f,k,b) in S.items():
        m,_=omf.parse(b);mm=mod(f)
        for g in m.segs:
            if g:
                for x in g['fix']:
                    if x[4][0]&3==2 and m.ext[x[4][1]].startswith('_g_'): X[int(m.ext[x[4][1]][3:],16)].add(mm)
    return W,X
def part(W,X,lo,hi,mods,fixed={}):
    """dynamic programming: module boundaries that explain most references; an address used by one module only counts most"""
    A=sorted(a for a in X if lo<=a<hi);n=len(A);best=[0]*(n+1);bt=[];K=mods
    # state: number of addresses given away after module k
    cost=lambda a,k: (0 if k in X[a] else 1.0/len(X[a]) if len(X[a])>3 else 1.0)
    INF=1e9;D=[0]+[INF]*n;B=[]
    for k in K:
        E=[0]*(n+1);b=[0]*(n+1);P=[0]
        for a in A: P.append(P[-1]+cost(a,k)+(INF if a in fixed and fixed[a]!=k else 0))
        bv=INF*9;bi=0
        for j in range(n+1):
            v=D[j]-P[j]
            if v<bv: bv=v;bi=j
            E[j]=bv+P[j];b[j]=bi
        D=E;B.append(b)
    j=n;R=[]
    for k,b in zip(reversed(K),reversed(B)):
        i=b[j];R.append((k,A[i:j]));j=i
    return D[n],R[::-1]
DATAONLY={4:'m004',7:'m007',53:'m053',73:'m073',81:'m081',98:'m098'}
def layout():
    """[(module, segment, start, end)] for every module that owns data; data-only modules are the empty code rows of the segment table"""
    W,X0=refs();X={a:{W[k][1] for k in v} for a,v in X0.items()};L=pass_(W,X);dg=img[DG*16:]
    for s,o in rel:
        a=s*16+o-DG*16-2
        if a<0: continue
        f,g=struct.unpack_from('<HH',dg,a);w=next((l[0] for l in L if l[1]=='_DATA' and l[2]<=a<l[3]),None)
        if g==DG and w and (f not in X or X[f]&{'*'}): X.setdefault(f,{'*'}).add(w)
    return pass_(W,X)
def pass_(W,X):
    N=[(r[0],r[1],k) for k,r in enumerate(W)]+[(i,n,None) for i,n in DATAONLY.items()];L=[]
    app=sorted([x for x in N if x[1][0]=='m' and x[0]<56])+sorted(x for x in N if x[1][0]=='v');lib=sorted(x for x in N if x[1][0]=='m' and 58<x[0]<200)
    NO={'m003','m005','m006','m012','m013'}     # own no data: their far pointers would be relocated earlier than they are
    BAN={'m084':(0xc936,0xc95c),'m099':(0xc95e,0xc981)}
    for seg,lo,hi,K in (('_DATA',0x94,0xb396,[x for x in app if x[1] not in NO]),('_BSS',0xd31e,0xe340,[x for x in app if x[2] is not None or x[1]=='m007']+[x for x in lib if x[2] is not None]),('_DATA',0xba0a,0xc9b0,lib)):
        A=sorted({a for a in X if lo<=a<hi}|({0x78a} if lo==0x94 else {0xc7b4} if lo==0xba0a else set())|set(EXTRA(lo,hi)));n=len(A);INF=1e9;D=[0]+[INF]*n;B=[]
        def cost(a,k,nm):
            if nm in BAN and BAN[nm][0]<=a<=BAN[nm][1]: return 50
            if nm=='m093' and 0xc936<=a<=0xc95c or nm=='m098' and 0xc95e<=a<0xc982: return 0
            if 0xc5ca<=a<0xc904: return 0 if nm=='m081' else 50
            if nm=='m004' and a>=0x78a or nm=='m007' and a<0x78a or a==0xc53e and nm!='m074': return 50
            if 0x377e<=a<=0x3ef6: return 0 if nm=='m011' else 50
            if a not in X or a in X and nm not in X[a] and k is None and '*' not in X[a]: return 0.01 if a not in X else .6
            return 0 if nm in X[a] else 1
        for i,nm,k in K:
            P=[0]
            for a in A: P.append(P[-1]+cost(a,k,nm))
            E=[];b=[];bv=INF*9;bi=0
            for j in range(n+1):
                v=D[j]-P[j]
                if v<bv: bv=v;bi=j
                E.append(bv+P[j]);b.append(bi)
            D=E;B.append(b)
        j=n;Q=[]
        for x,b in zip(reversed(K),reversed(B)):
            if b[j]<j: Q.append((x,A[b[j]:j]))
            j=b[j]
        Q=Q[::-1];st=[lo]+[a[0]&~1 for x,a in Q[1:]]+[hi]
        for q,((i,nm,k),a) in enumerate(Q): L.append((nm,seg,st[q],st[q+1],len(a),sum(x in X and nm not in X[x] for x in a)))
    L.append(('m098','_CONST',0xd192,0xd2e2,1,0));return L
def EXTRA(lo,hi):      # places of far pointers and what they point to
    dg=img[DG*16:]
    for s,o in rel:
        a=s*16+o-DG*16
        if a>=2:
            if lo<=a-2<hi: yield a-2
            f,g=struct.unpack_from('<HH',dg,a-2)
            if g==DG and lo<=f<hi: yield f
if __name__=='__main__':
    import json
    L=layout();json.dump(L,open(image.WORK+'/rip/layout.json' if os.path.isdir(image.WORK+'/rip') else image.WORK+'/layout.json','w'))
    print(' '.join('%s%s:%x-%x(%d,%d)'%(n,'' if s=='_DATA' else s[1],a,b,c,f) for n,s,a,b,c,f in L))
