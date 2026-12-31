import lcmp,image,struct,sys
A=lcmp.rd(image.REF);B=lcmp.rd(image.WORK+'/lk/RIPTERM.EXE')
def st(X): return [struct.unpack_from('<HHIHHH',X[2],t[0]*16) for t in X[5] if t[2]==3]
a,b=st(A),st(B)
def g(l): return [l[k+1][2]-l[k][2]-l[k][3]-l[k][4] for k in range(len(l)-1)]
ga,gb=g(a),g(b);from image import R
for k in range(len(ga)):
    c=bytes(R['ov%02d'%(k+1)].data);n=c.count(b'\x90\x0e\xe8');ex=ga[k]-gb[k]
    if ex or n: print(k+1,'extra',ex,'nopcalls',n,'code',a[k][3],'rel',a[k][4],'gap',ga[k],gb[k],'raw %x'%((a[k][3]+a[k][4])&15))
x=a[8];o=A[6]+16+x[2];print(A[0][o+x[3]+x[4]:o+x[3]+x[4]+20].hex())
x=a[29];o=A[6]+16+x[2];print(A[0][o+x[3]+x[4]:o+x[3]+x[4]+135].hex())
