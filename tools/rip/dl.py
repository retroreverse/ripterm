import sys,asmc,toasm,match,capstone
from image import *
n=sys.argv[1];res,T=asmc.main([n]);c=res[n][2];f=toasm.FE[n];o=bytes(R[f[0]].data[f[1]:f[2]])
C=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_16);C.skipdata=True
a=[(i.address,i.size,i.mnemonic,i.op_str) for i in C.disasm(o,0)];b=[(i.address,i.size,i.mnemonic,i.op_str) for i in C.disasm(bytes(c),0)]
for x,y in zip(a,b):
    if x[1:3]!=y[1:3]: print(x,y);break
