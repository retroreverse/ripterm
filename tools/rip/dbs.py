import objs,re,collections
S=objs.sources();c=collections.Counter();ex={};n=collections.Counter();by=0;tot=0;fs=set();dat=collections.Counter()
for f,(x,k,t) in S.items():
    n[k]+=1;n[k,'b']+=x[2]-x[1]
    if k!='asm': continue
    for l in t.split('\n'):
        m=re.match(r'\tdb\t([^;]*)(; (\S+) ?(.*))?',l)
        if m and m[2]: c[m[3]]+=1;ex.setdefault(m[3],[]).append((f,m[1].strip(),m[4]));by+=len(m[1].split(','));fs.add(f)
        elif m: dat[f]+=1
print(n);print(sum(c.values()),by,len(fs),c.most_common(40))
for k,_ in c.most_common(14): print(k,ex[k][:3])
print('data db',len(dat),dat.most_common(20))
