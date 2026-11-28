import re, sys, json
txt=open(sys.argv[1]).read()
clauses=[tuple(int(x) for x in c.split()) for c in re.findall(r'\(([^)]*)\)',txt)]
k=max(abs(l) for c in clauses for l in c); m=len(clauses)
# vertex ids: clause j -> j (0..m-1); literal +v -> m+2(v-1), literal -v -> m+2(v-1)+1
def lit(l): return m+2*(abs(l)-1)+(0 if l>0 else 1)
E=set()
for j,c in enumerate(clauses):
    for l in c: E.add((min(j,lit(l)),max(j,lit(l))))
for v in range(1,k+1): E.add((lit(v),lit(-v)))
E=sorted(E); n=m+2*k
deg=[0]*n
for a,b in E: deg[a]+=1; deg[b]+=1
print("n =",n,"edges =",len(E),"degrees:",sorted(set(deg)), file=sys.stderr)
# connectivity
adj={i:set() for i in range(n)}
for a,b in E: adj[a].add(b); adj[b].add(a)
seen={0}; st=[0]
while st:
    x=st.pop()
    for y in adj[x]:
        if y not in seen: seen.add(y); st.append(y)
print("connected:",len(seen)==n, file=sys.stderr)
M=[(lit(v),lit(-v)) for v in range(1,k+1)]
json.dump({"n":n,"edges":E,"matching":M,"clause_vertices":list(range(m))},open(sys.argv[2],"w"))
print(n,len(E)," ".join(f"{a} {b}" for a,b in E))
