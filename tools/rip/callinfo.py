"""Pre-pass over every call site: argument words pushed and whether the result is used."""
import pickle,collections,image,match,capstone
from image import R,Ctx
N=collections.defaultdict(collections.Counter)
for reg,s,e,_,_ in match.FUN:
    r=R[reg];ctx=Ctx(R,r);ins=list(image.CSD.disasm(r.data[s:e],s))
    for k,i in enumerate(ins):
        if i.mnemonic not in('call','lcall'): continue
        nm=ctx.callname(i)
        if not nm or nm[0]=='*': continue
        n=0;q=k+1
        while q<len(ins) and ins[q].mnemonic=='pop' and ins[q].op_str=='cx': n+=1;q+=1
        if n==0 and q<len(ins) and ins[q].mnemonic=='add' and ins[q].op_str.startswith('sp, '): n=ins[q].operands[1].imm//2
        N[nm][n]+=1
P={k:v.most_common(1)[0][0] for k,v in N.items()}
pickle.dump(P,open(image.WORK+'/npar.pkl','wb'))
print(len(P),[ (k,dict(v)) for k,v in N.items() if len(v)>1][:40])

# signedness of byte globals: mov al,[x]; mov ah,0 against mov al,[x]; cbw
G=collections.defaultdict(collections.Counter)
for reg,s,e,_,_ in match.FUN:
    r=R[reg];ins=list(image.CSD.disasm(r.data[s:e],s))
    for a,b in zip(ins,ins[1:]):
        if a.mnemonic=='mov' and a.op_str.startswith('al, byte ptr [0x'):
            o=a.operands[1].mem.disp&0xffff
            if b.mnemonic=='mov' and b.op_str=='ah, 0': G[(o,1)]['u']+=1
            if b.mnemonic in('cbw','cwde'): G[(o,1)]['s']+=1
pickle.dump({k:v.most_common(1)[0][0] for k,v in G.items()},open(image.WORK+'/gsign.pkl','wb'))
