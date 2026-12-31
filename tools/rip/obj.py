"""obj.py T<k> fn [from to]: listing of a compiled try"""
import match,image,hand,sbs,sys
from image import R,Ctx
n=sys.argv[2];f=hand.FE[n];r,c=match.compare(open(image.WORK+'/cc/nat/%s.OBJ'%sys.argv[1],'rb').read(),{'f':match.reff(f),'cn':'_'+n},Ctx(R,R[f[0]]),n)
a,b=(int(x,16) for x in sys.argv[3:5]) if len(sys.argv)>3 else (0,99999)
for x in sbs.lst(c):
    if a<=x[0]<=b: print('%03x %s'%x)
