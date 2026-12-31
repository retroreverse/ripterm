import sys,struct
b=open(sys.argv[1],'rb').read();p=0
while p<len(b):
    t=b[p];l=struct.unpack_from('<H',b,p+1)[0]
    if t!=0xa0: print(hex(t),b[p+3:p+3+min(l-1,40)].hex(' '))
    p+=3+l
