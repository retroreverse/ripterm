"""lmap.py: library modules in the linker map against what is known of the original"""
import re,libdata,image,omf
from image import *
D,C,P=libdata.scan()
L=open(image.WORK+'/lk/RIPTERM.MAP',errors='replace').read().split('\n')
mod={};det=[]
for l in L:
    m=re.match(r' ([0-9A-F]{4}):([0-9A-F]{4}) ([0-9A-F]{4}) C=(\S*)\s+S=(\S*)\s+G=(\S*)\s+M=(\S+)',l)
    if m: det.append((int(m[1],16)*16+int(m[2],16),int(m[3],16),m[5],m[7],int(m[2],16)))
T1=[x for x in det if x[2]=='_TEXT' and x[1]]
have={re.sub(r'\..*','',x[3]).upper() for x in T1};orig={v[0].upper().replace('.ASM','') for a,v in P.items() if a<0x6f07}
print('only in mine',sorted(have-orig));print('only in original',sorted(orig-have))
cov=sorted((a,a+v[1],v[0]) for a,v in P.items() if a<0x6f07);p=0
for a,b,n in cov:
    if a>p: print('hole %x-%x before %s'%(p,a,n),end='; ')
    p=max(p,b)
print()
print('_DATA:')
for x in det:
    if x[2] in('_DATA','_BSS','_INIT_','_EXIT_') and x[1] and not re.match(r'[MV]\d\d\d',x[3]): print('%s %04x+%x %s'%(x[2][1:3],x[4],x[1],x[3]),end='; ')
print();S={}
for l in L:
    m=re.match(r'\s([0-9A-F]{4}):([0-9A-F]{4})\s+(?:Abs|idle)?\s*(\S+)$',l)
    if m: S[m[3]]=(int(m[1],16),int(m[2],16))
dg=S['DATASEG@'][0] if 'DATASEG@' in S else None;print(dg)
for n,v in sorted(D.items(),key=lambda z:z[1]):
    if n in S and S[n][0]==dg and S[n][1]!=v: print(n,hex(v),hex(S[n][1]),end='; ')
print('_TEXT:')
T1.sort();d=0;PO={}
for a,v in P.items(): PO.setdefault(v[0].upper().replace('.ASM',''),a)
for x in T1:
    n=re.sub(r'\..*','',x[3]).upper();o=PO.get(n,PO.get('F'+n))
    if o is not None and o-x[4]!=d: print('%s mine %x orig %x (shift %x)'%(n,x[4],o,o-x[4]),end='; ');d=o-x[4]
print([ (x[3],hex(x[4]),hex(x[1])) for x in T1 if 0x295<=x[4]<0xa9c or 0x2e00<x[4]<0x3500])
