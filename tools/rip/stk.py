import image,match,collections
c=collections.Counter()
for f in match.FUN:
    b=bytes(image.R[f[0]].data[f[1]:f[2]]); k='N' if b.find(bytes.fromhex('392696ce7705'))in range(0,20) else '-'; k+='bp' if b[:3]==b'\x55\x8b\xec' or b[:1]==b'\xc8' else 'nobp'
    s=f[0][:2] if f[0]!='root' else '%05x'%([x for x in image.SEGS if x*16<=f[1]][-1]*16)
    c[s,k]+=1
for k,v in sorted(c.items()):
    if k[1]!='-bp': print(k,v,end=' ')
