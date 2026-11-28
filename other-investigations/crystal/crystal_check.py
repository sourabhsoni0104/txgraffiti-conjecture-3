# 1) brute-force definition check vs Vieta-chain description; 2) collision search
import math, sys
def is_crystal_pair(a,b):
    return a>1 and b>1 and a%2==1 and b%2==1 and ((a+b)**2+(a*b+1)**2) % (2*(a+1)*(b+1))==0
# brute force all odd a<=b with a*b <= LIM
LIM=int(sys.argv[1]) if len(sys.argv)>1 else 2*10**6
brute={}
a=3
while a*a<=LIM:
    for b in range(a, LIM//a+1, 2):
        if is_crystal_pair(a,b): brute.setdefault(a*b,set()).add((a,b))
    a+=2
# chain description
chain={}
k=3
while True:
    u_prev,u=1,k   # (u1,u2)
    first=(2*u_prev-1)*(2*u-1)
    seq=[0,1,k]
    while True:
        nxt=(k-2)*seq[-1]+2-seq[-2]
        if nxt<=0: break
        seq.append(nxt)
        al,be=seq[-2],seq[-1]
        if al>=2 and be>=2:
            n=(2*al-1)*(2*be-1)
            if n>LIM: break
            chain.setdefault(n,set()).add(tuple(sorted((2*al-1,2*be-1))))
        if len(seq)>200: break
    if (2*k-1)*(2*(k-1)**2-1)>LIM and k>4: break
    k+=1
print("brute-force crystals <=",LIM,":",len(brute)," chain-description crystals:",len(chain))
print("identical sets:", set(brute)==set(chain) and all(brute[n]==chain[n] for n in brute))
print("first crystals:",sorted(brute)[:15])
print("any n with two different component pairs (brute):",[ (n,brute[n]) for n in brute if len(brute[n])>1][:5])
