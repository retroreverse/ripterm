# libid.py LIB lo hi : modules of a library found in the image
import sys,image,omf
ln,lo,hi=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16); low=image.R['root'].data[lo:hi]; T=[]
for m in omf.lib(open(image.LIBDIR+ln,'rb').read()):
    for sg in m.segs:
        if sg and sg['cls'].upper()=='CODE' and sg['len']>=8:
            r=omf.find(low,sg)
            if len(r)==1: T.append((lo+r[0],sg['len'],m.name))
for t in sorted(T): print('%05x-%05x %s'%(t[0],t[0]+t[1],t[2]))
