"""lcmp.py [file]: compare the linked RIPTERM.EXE with the original"""
import sys,struct,image,re
from image import *
def rd(p):
    d=open(p,'rb').read();h=struct.unpack_from('<14H',d);sz=h[2]*512-(512-h[1] if h[1] else 0);im=d[h[4]*16:sz]
    rl=[struct.unpack_from('<HH',d,h[12]+4*i) for i in range(h[3])];ov=struct.unpack_from('<4sIII',d,sz) if sz+16<=len(d) else None
    T=[struct.unpack_from('<4H',d,ov[2]+8*i) for i in range(ov[3])] if ov else []
    return d,h,im,rl,ov,T,sz
if __name__=='__main__':
    A=rd(REF);B=rd(sys.argv[1] if len(sys.argv)>1 else image.WORK+'/lk/RIPTERM.EXE')
    print('header',A[1]);print('      ',B[1]);print('fbov',A[4],B[4],'sizes',len(A[0]),len(B[0]),len(A[2]),len(B[2]))
    n=0
    for i,(a,b) in enumerate(zip(A[5],B[5])):
        if a!=b:
            n+=1
            if n<9: print('row',i,['%04x'%x for x in a],['%04x'%x for x in b],'%05x %05x len %x %x'%(a[0]*16+a[3],b[0]*16+b[3],a[1]-a[3],b[1]-b[3]))
    print(n,'segment rows differ of',len(A[5]),len(B[5]));print('same file:',A[0]==B[0])
    if len(A[2])==len(B[2]):
        D=[i for i in range(len(A[2])) if A[2][i]!=B[2][i]];print(len(D),'image bytes differ',['%05x'%x for x in D[:12]]);print('relocs same',A[3]==B[3],sorted(A[3])==sorted(B[3]))
        D=[i for i in range(A[6],min(len(A[0]),len(B[0]))) if A[0][i]!=B[0][i]];print(len(D),'overlay bytes differ',['%05x'%x for x in D[:12]])
