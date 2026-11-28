import sys, itertools
sys.path.insert(0,'.')
from remote import analyze
found=0; tested=0
for m in range(2,8):            # number of unit segments
  for L1 in range(2,26):
    for L2 in range(1,L1+1):
      for L3 in range(1,L2+1):
        D=tuple(sorted((L1,L2,L3)+(1,)*m,reverse=True))
        a,b,arg=analyze(D); tested+=1
        if a<b:
            found+=1; print("COUNTEREXAMPLE",D,"overall",a,"<=2-branch",b,"minimizer branch vertices",arg[0],arg[2],arg[3]); sys.stdout.flush()
  print("done m=",m,"tested so far",tested,"found",found); sys.stdout.flush()
