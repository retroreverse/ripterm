"""PKLITE 1.12, small model: decompressor and byte exact compressor.

pack() does what PKLITE 1.12 does to an MZ program under 64 KB: longest match with nearest offset and one step of
lazy evaluation, the relocation table regrouped by segment, the original header kept behind the PKLITE header."""
import struct,collections
def _b(v,n): return tuple((v>>(n-1-i))&1 for i in range(n))
LEN={3:_b(0,2),2:_b(2,3),10:_b(3,3),4:_b(4,3),5:_b(5,3),6:_b(12,4),7:_b(13,4),8:_b(14,4),9:_b(15,4)}   # 10 = escape
OFF={0:(1,)}
OFF.update({v:(0,)+_b(x,3) for v,x in ((1,0),(2,1))})
OFF.update({v:(0,)+_b(x,4) for v,x in ((3,4),(4,5),(5,6),(6,7))})
OFF.update({x-9:(0,)+_b(x,5) for x in range(16,23)})
OFF.update({x&~0x20:(0,)+_b(x,6) for x in range(46,64)})
ILEN={v:k for k,v in LEN.items()}; IOFF={v:k for k,v in OFF.items()}
class Bits:
    def __init__(s,d,p): s.d=d;s.p=p;s._w()
    def _w(s): s.w=struct.unpack_from('<H',s.d,s.p)[0];s.p+=2;s.n=16
    def bit(s):
        b=s.w&1;s.w>>=1;s.n-=1
        if s.n==0: s._w()
        return b
    def byte(s): s.p+=1;return s.d[s.p-1]
    def code(s,inv):
        c=()
        while c not in inv: c+=(s.bit(),)
        return inv[c]
def tokens(d,p):
    b=Bits(d,p); T=[]
    while 1:
        if not b.bit(): T.append(('l',b.byte())); continue
        ln=b.code(ILEN)
        if ln==10:
            x=b.byte()
            if x==0xff: T.append(('e',)); return T,b.p
            ln+=x
        hi=b.code(IOFF) if ln!=2 else 0
        T.append(('m',ln,hi<<8|b.byte()))
def expand(T):
    o=bytearray()
    for t in T:
        if t[0]=='l': o.append(t[1])
        elif t[0]=='m':
            for _ in range(t[1]): o.append(o[-t[2]])
    return bytes(o)
def trailer(d,p):
    """relocations [(segment,[offsets])] then ss,sp,cs,ip"""
    G=[]
    while d[p]:
        n=d[p]; s=struct.unpack_from('<H',d,p+1)[0]; G.append((s,list(struct.unpack_from('<%dH'%n,d,p+3)))); p+=3+2*n
    return G,struct.unpack_from('<4H',d,p+1),p+9
DATA=0x270; STUB=0xa0
def unpack(d):
    """-> image, relocation groups, (ss,sp,cs,ip), original header, tail, tokens"""
    T,p=tokens(d,DATA); G,ent,p=trailer(d,p); return expand(T),G,ent,d[0x52+0:STUB],d[p:],T
WINDOW=8191; MAXLEN=262
def parse(img,window=WINDOW,maxlen=MAXLEN):
    """the token stream PKLITE produces: longest match, nearest offset, one step of lazy evaluation"""
    import bisect
    N=len(img); H={}; T=[]; done=0; pos=0
    def best(p):
        nonlocal done
        for q in range(done,p): H.setdefault(img[q:q+2],[]).append(q)
        done=max(done,p); L=H.get(img[p:p+2])
        if not L or p+1>=N: return 0,0
        bl=bo=0; mx=min(maxlen,N-p)
        for a in L[bisect.bisect_left(L,p-window):]:
            if bl and img[a:a+bl]!=img[p:p+bl]: continue
            n=2
            while n<mx and img[a+n]==img[p+n]: n+=1
            if n>=bl: bl,bo=n,p-a
        return (0,0) if bl==2 and bo>255 else (bl,bo)
    cur=best(0)
    while pos<N:
        l,o=cur; nx=best(pos+1) if l else None
        if l and nx[0]>l+(1 if o<=128 else 0): l=0
        if l: T.append(('m',l,o)); pos+=l; cur=best(pos)
        else: T.append(('l',img[pos])); pos+=1; cur=nx or best(pos)
    return T+[('e',)]
def encode(T):
    """tokens -> bit stream; a new flag word is reserved as soon as the last bit of the old one is used"""
    o=bytearray(2); wp=w=0; n=16
    def bit(b):
        nonlocal w,n,wp
        w|=b<<(16-n); n-=1
        if n==0: o[wp:wp+2]=struct.pack('<H',w); w=0; n=16; wp=len(o); o.extend(b'\0\0')
    for t in T:
        if t[0]=='l': bit(0); o.append(t[1]); continue
        bit(1); l=t[1] if t[0]=='m' else 10+255
        for b in LEN[min(l,10)]: bit(b)
        if l>=10: o.append(l-10)
        if t[0]=='e': break
        if l!=2:
            for b in OFF[t[2]>>8]: bit(b)
        o.append(t[2]&255)
    o[wp:wp+2]=struct.pack('<H',w); return bytes(o)
def group(rel):
    """relocations [(offset,segment)] in link order -> [(segment,[offsets])], a new group at each change of segment"""
    G=[]
    for o,s in rel:
        if not G or G[-1][0]!=s or len(G[-1][1])==255: G.append((s,[]))
        G[-1][1].append(o)
    return G
HDRTEXT=b'\x0c\x01PKLITE Copr. 1990-91 PKWARE Inc. All Rights Reserved\x07\0\0\0'
def pack(exe,assemble):
    """MZ program -> packed program.  assemble(TOTALP,PACKEDP) returns the start-up code."""
    h=struct.unpack_from('<14H',exe); size=h[2]*512-(512-h[1] if h[1] else 0); img=exe[h[4]*16:size]
    rel=[struct.unpack_from('<HH',exe,h[12]+4*i) for i in range(h[3])]
    tab=b''.join(struct.pack('<BH%dH'%len(l),len(l),s,*l) for s,l in group(rel))+b'\0'+struct.pack('<4H',h[7],h[8],h[11],h[10])
    body=encode(parse(img))+tab; packed=(len(body)+DATA-STUB+15)//16; total=0x10+0x120+(len(img)+len(tab))//16
    n=DATA+len(body)
    m=struct.pack('<14H',0x5a4d,n%512,(n+511)//512,1,10,total-packed,0xffff,packed+10,0x200,0,0x100,0xfff0,0x52,0)+HDRTEXT
    m=(m+exe[2:0x22]).ljust(STUB,b'\0'); s=assemble(total,packed)
    if len(m)!=STUB or len(s)!=DATA-STUB: raise ValueError('stub size')
    return m+s+body
