import sys,match
for n in sys.argv[1:]:
    f=[x for x in match.FUN if match.fname(x[0],x[1])==n][0]
    try: D,t=match.source(*f[:3])
    except Exception as e: print(n,repr(e));continue
    print('//',n);print('\n'.join(l for l in t.split('\n') if not l.startswith('extern') and l.strip()))
