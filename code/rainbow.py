import re, sys
def parse(txt): return [tuple(int(x) for x in c.split()) for c in re.findall(r'\(([^)]*)\)',txt)]
def clash_edges(clauses):
    k=max(abs(l) for c in clauses for l in c); E=[]
    for v in range(1,k+1):
        P=[j for j,c in enumerate(clauses) if v in c]; N=[j for j,c in enumerate(clauses) if -v in c]
        for a in P:
            for b in N: E.append((a,b,v))
    return E
def find_rainbow_cycle(clauses, maxlen=None):
    E=clash_edges(clauses); m=len(clauses)
    adj={j:[] for j in range(m)}
    for a,b,v in E: adj[a].append((b,v)); adj[b].append((a,v))
    best=None
    # DFS from each start vertex s, only visiting vertices > s (canonical), distinct colors
    for s in range(m):
        stack=[(s,[s],[])]
        while stack:
            x,path,cols=stack.pop()
            for y,v in adj[x]:
                if v in cols: continue
                if y==s and len(path)>=2:
                    if len(path)==2 and False: pass
                    cyc=(path,cols+[v])
                    if best is None or len(cyc[0])<len(best[0]): best=cyc
                    if len(path)==2: return best
                elif y>s and y not in path and (maxlen is None or len(path)<maxlen):
                    stack.append((y,path+[y],cols+[v]))
    return best
if __name__=="__main__":
    cl=parse(open(sys.argv[1]).read())
    r=find_rainbow_cycle(cl, maxlen=int(sys.argv[2]) if len(sys.argv)>2 else None)
    print("shortest rainbow cycle found:", r)
