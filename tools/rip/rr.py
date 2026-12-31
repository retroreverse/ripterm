import lcmp,image
A=lcmp.rd(image.REF)[3];B=lcmp.rd(image.WORK+'/lk/RIPTERM.EXE')[3]
d=[i for i in range(len(A)) if A[i]!=B[i]];print(len(d))
def runs(v):
    o=[];c=[v[0]]
    for q in v[1:]:
        if q<c[-1]: c.append(q)
        else: o.append((hex(c[-1]),hex(c[0]),len(c)));c=[q]
    return o+[(hex(c[-1]),hex(c[0]),len(c))]
if d:
    k=0;g=[]
    for i in d:
        if g and i-g[-1][1]<4: g[-1][1]=i
        else: g.append([i,i])
    for a,b in g[:12]: print(a,b,['%04x'%s for s in sorted({x[1] for x in A[a:b+1]})]);print('  A',runs([x[0] for x in A[a:b+1]])[:9]);print('  B',runs([x[0] for x in B[a:b+1]])[:9])
