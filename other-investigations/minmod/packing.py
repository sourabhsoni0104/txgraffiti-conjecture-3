import itertools, sys, networkx as nx
n=int(sys.argv[1]); R=int(sys.argv[2])
V=[v for v in itertools.product(range(-R,R+1),repeat=n) if sum(v)==0]
def comp(x,y):
    d=[a-b for a,b in zip(x,y)]
    return min(d)>=-1 or max(d)<=1
G=nx.Graph(); G.add_nodes_from(range(len(V)))
for i in range(len(V)):
    for j in range(i+1,len(V)):
        if comp(V[i],V[j]): G.add_edge(i,j)
best=max(nx.find_cliques(G), key=len)
lg=max(k for k in range(10) if 2**k<=n)
print(f"n={n} box={R}: |V|={len(V)} max comparable set size = {len(best)}; conjectured N_min = {2**n-2**lg}")
print(sorted(V[i] for i in best))
