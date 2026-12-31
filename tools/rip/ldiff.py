import lcmp,image,sys
A=lcmp.rd(image.REF);B=lcmp.rd(image.WORK+'/lk/RIPTERM.EXE')
print([('%04x:%04x'%(s,o)) for o,s in set(A[3])-set(B[3])],[('%04x:%04x'%(s,o)) for o,s in set(B[3])-set(A[3])]);print(A[3][:8],B[3][:8])
a,b=A[2],B[2];n=0
if len(a)==len(b):
    p=-9
    for i in [i for i in range(len(a)) if a[i]!=b[i]]:
        if i>p+8:
            n+=1
            if n<=int(sys.argv[1]): print('%05x: %s | %s'%(i,a[i-3:i+7].hex(' '),b[i-3:i+7].hex(' ')))
            p=i
print(n)
