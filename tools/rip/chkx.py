import io,contextlib,objs,omf,link,join,collections,re,image,struct
from image import *
with contextlib.redirect_stdout(io.StringIO()): S=objs.main()
ext=collections.Counter();dif=[]
for n,(f,k,b) in S.items():
    m,_=omf.parse(b)
    for x in m.ext[1:]:
        if x and not x.startswith('_g_') and not join.canon(x): ext[x]+=1
    cs,lo=next((g,a) for q,g,a in m.pub if join.canon(q)==n);sg=m.segs[cs];hi=sg['len'] if k=='asm' else min([sg['len']]+[a for q,g,a in m.pub if g==cs and join.canon(q) and a>lo])
    if hi-lo!=f[2]-f[1]: dif.append((n,k,hi-lo,f[2]-f[1]))
print(len(ext),sorted(ext.items(),key=lambda q:-q[1])[:150]);print(len(dif),dif[:30])
used=collections.Counter()
for n,(f,k,b) in S.items():
    for x in omf.parse(b)[0].ext[1:]:
        if x in('_g_007f','_g_cae3','_g_cc18'): used[x,k]+=1
print(used)
