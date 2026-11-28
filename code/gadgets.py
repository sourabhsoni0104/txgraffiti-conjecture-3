import sys, itertools
def gadget(off):
    p,a,b,a1,a2,b1,b2=[off+i for i in range(7)]
    E=[(p,a),(p,b),(a,a1),(a,a2),(b,b1),(b,b2),(a1,b1),(a1,b2),(a2,b1),(a2,b2)]
    return p,E
def emit(n,E): print(n,len(E)," ".join(f"{u} {v}" for u,v in E))
# 14#400: two gadgets joined at ports
p1,E1=gadget(0); p2,E2=gadget(7); emit(14,E1+E2+[(p1,p2)])
# star of 3 gadgets around a center c
E=[];ports=[]
for g in range(3):
    p,Eg=gadget(7*g); E+=Eg; ports.append(p)
c=21; E+=[(c,p) for p in ports]; emit(22,E)
# two adjacent centers each with 2 gadgets
E=[];ports=[]
for g in range(4):
    p,Eg=gadget(7*g); E+=Eg; ports.append(p)
c1,c2=28,29; E+=[(c1,ports[0]),(c1,ports[1]),(c2,ports[2]),(c2,ports[3]),(c1,c2)]; emit(30,E)
# triangle of centers each with one gadget
E=[];ports=[]
for g in range(3):
    p,Eg=gadget(7*g); E+=Eg; ports.append(p)
cs=[21,22,23]; E+=[(cs[i],ports[i]) for i in range(3)]+[(21,22),(22,23),(21,23)]; emit(24,E)
# cycle C_t of centers each with one gadget (t=4,5,6)
for t in (4,5,6):
    E=[];ports=[]
    for g in range(t):
        p,Eg=gadget(7*g); E+=Eg; ports.append(p)
    cs=[7*t+i for i in range(t)]; E+=[(cs[i],ports[i]) for i in range(t)]+[(cs[i],cs[(i+1)%t]) for i in range(t)]; emit(8*t,E)
