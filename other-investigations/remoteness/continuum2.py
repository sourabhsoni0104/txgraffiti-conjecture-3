# Continuum model: long segments + "dust" (many tiny pendant segments, g~0) placed at hubs.
# Objective F = max over pendant (len l at hub h) of l*(Lam-l) + W(h);  W(h)=sum_e len_e*dist(h, near end of e)
import itertools, random
def best_star(L,s):
    Lam=sum(L)+s; return max([l*(Lam-l) for l in L]+([Lam-1] if s>0 else []))
def _unused(L,s):
    Lam=sum(L)+s; return max(l*(Lam-l) for l in L)
def eval_shape(hubs_pend, internal, Lam):
    # hubs on a path H0 -I0- H1 -I1- H2 ... ; hubs_pend[i] = (list of long pendants, dust mass)
    k=len(hubs_pend); pos=[0.0]
    for I in internal: pos.append(pos[-1]+I)
    mass=[sum(p)+d for p,d in hubs_pend]
    F=0
    for h in range(k):
        W=0.0
        for e,I in enumerate(internal):   # internal segment between hub e and e+1
            near=min(abs(pos[h]-pos[e]),abs(pos[h]-pos[e+1])); W+=I*near
        for j in range(k):
            W+=mass[j]*abs(pos[h]-pos[j])
        P,d=hubs_pend[h]
        cand=[l*(Lam-l)+W for l in P]
        if d>0: cand.append(W+Lam-1)
        F=max(F,max(cand) if cand else 0)
    return F
def best_k_hubs(L,s,k,grid=24):
    # try all ways: choose k-1 of the long segments as internal (ordered), assign remaining long pendants to hubs,
    # dust split on a grid; each end hub must have >=2 pendants, middle hubs >=1 (dust counts as many pendants)
    Lam=sum(L)+s; best=None
    n=len(L)
    for internal in itertools.permutations(range(n),k-1):
        rest=[i for i in range(n) if i not in internal]
        for assign in itertools.product(range(k),repeat=len(rest)):
            for split in itertools.product(range(grid+1),repeat=k-1):
                if sum(split)>grid: continue
                fr=list(split)+[grid-sum(split)]
                hp=[]
                for h in range(k):
                    P=[L[rest[i]] for i in range(len(rest)) if assign[i]==h]
                    hp.append((P,s*fr[h]/grid))
                ok=all((len(P)+(1 if d>0 else 0))>= (2 if h in (0,k-1) else 1) or d>0 for h,(P,d) in enumerate(hp))
                if not ok: continue
                F=eval_shape(hp,[L[i] for i in internal],Lam)
                if best is None or F<best[0]: best=(F,[L[i] for i in internal],hp)
    return best
random.seed(1); wins=0
for trial in range(1500):
    L=sorted([random.uniform(1,100) for _ in range(random.choice([3,4]))],reverse=True); s=random.uniform(0,200)
    f1=best_star(L,s); f2=best_k_hubs(L,s,2)[0]; b3=best_k_hubs(L,s,3); f3=b3[0]
    if f3 < min(f1,f2)*(1-1e-3):
        wins+=1
        if wins<=8: print("Delta3 strictly better:",[round(x,1) for x in L],"dust",round(s,1),"F1",round(f1),"F2",round(f2),"F3",round(f3),"internal",[round(x,1) for x in b3[1]],[( [round(x,1) for x in P],round(d,1)) for P,d in b3[2]])
print("trials with strict (Delta,3) win in continuum:",wins)
