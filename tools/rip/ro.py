import lcmp,image,struct
from image import T
A=lcmp.rd(image.REF);B=lcmp.rd(image.WORK+'/lk/RIPTERM.EXE')
def st(X): return [struct.unpack_from('<HHIHHH',X[2],t[0]*16) for t in X[5] if t[2]==3]
def runs(r):
    o=[];c=[r[0]]
    for q in r[1:]:
        if q<c[-1]: c.append(q)
        else: o.append((hex(c[-1]),hex(c[0]),c[0]-c[-1]));c=[q]
    return o+[(hex(c[-1]),hex(c[0]),c[0]-c[-1])]
a,b=st(A),st(B)
for k in range(127):
    x,y=a[k],b[k];ra=A[0][A[6]+16+x[2]+x[3]:][:x[4]];rb=B[0][B[6]+16+y[2]+y[3]:][:y[4]]
    if ra!=rb:
        u=lambda r:[struct.unpack_from('<H',r,i)[0] for i in range(0,len(r),2)]
        print(k+1,[(p,q) for p,q in zip(runs(u(ra)),runs(u(rb))) if p!=q][:3])
def g(X):
    s={}
    for o,sg in X[3]:
        i=next((i for i,t in enumerate(T) if t[2]==1 and t[0]==sg and t[3]<=o<t[1]),sg)
        s.setdefault(i,[]).append(o)
    return s
ga,gb=g(A),g(B)
for i in ga:
    if i<57 and ga[i]!=gb.get(i): print('m',i,hex(T[i][3]),[(p,q) for p,q in zip(runs(ga[i]),runs(gb[i])) if p!=q][:3])
