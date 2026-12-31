import sys,image,capstone
C=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_16);C.skipdata=True
r,a,b=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16); d=bytes(image.R[r].data[a:b])
for i in C.disasm(d,a): print('%05x %-14s %s %s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str))
