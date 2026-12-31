import match,sys
print(*[match.fname(f[0],f[1]) for f in match.FUN if f[0]==sys.argv[1] and int(sys.argv[2],16)<=f[1]<int(sys.argv[3],16)])
