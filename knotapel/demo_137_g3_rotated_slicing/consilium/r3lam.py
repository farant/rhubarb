import random, itertools, statistics as st
def cubic(n,rng):
    while True:
        pts=[v for v in range(n) for _ in range(3)]; rng.shuffle(pts)
        E=set(); ok=True
        for i in range(0,len(pts),2):
            a,b=pts[i],pts[i+1]
            if a==b or (min(a,b),max(a,b)) in E: ok=False;break
            E.add((min(a,b),max(a,b)))
        if ok: return sorted(E)
def kl(nodes,E,rng,passes=20):
    nodes=list(nodes); rng.shuffle(nodes); h=len(nodes)//2
    side={v:(0 if i<h else 1) for i,v in enumerate(nodes)}
    S=set(nodes); adj={v:[] for v in nodes}
    for a,b in E:
        if a in S and b in S: adj[a].append(b); adj[b].append(a)
    def D(v): return sum(1 if side[u]!=side[v] else -1 for u in adj[v])
    for _ in range(passes):
        locked=set(); gains=[]; swaps=[]
        sd=dict(side)
        for _ in range(h):
            best=None
            A=[v for v in nodes if side[v]==0 and v not in locked]
            B=[v for v in nodes if side[v]==1 and v not in locked]
            if not A or not B: break
            for a in A:
                for b in B:
                    g=D(a)+D(b)-2*(b in adj[a])
                    if best is None or g>best[0]: best=(g,a,b)
            g,a,b=best; side[a],side[b]=1,0; locked|={a,b}; gains.append(g); swaps.append((a,b))
        cum=list(itertools.accumulate(gains)); k=max(range(len(cum)),key=lambda i:cum[i])
        if cum[k]<=0: side=sd; break
        side=sd
        for a,b in swaps[:k+1]: side[a],side[b]=1,0
    return side
def quad(n,E,rng):
    s=kl(range(n),E,rng)
    top=[v for v in range(n) if s[v]==0]; bot=[v for v in range(n) if s[v]==1]
    st_=kl(top,E,rng); sb=kl(bot,E,rng)
    res=[]
    for flip in (0,1):
        q={}
        for v in top: q[v]=('T','L' if st_[v]==0 else 'R')
        for v in bot: q[v]=('B','L' if (sb[v]==0)^flip else 'R')
        c={}
        for a,b in E:
            k=frozenset([q[a][0]+q[a][1],q[b][0]+q[b][1]])
            c[k]=c.get(k,0)+1
        g=lambda x,y:c.get(frozenset([x,y]),0)
        rows=g('TL','BL')+g('TR','BR')+g('TL','BR')+g('TR','BL')
        cols=g('TL','TR')+g('BL','BR')+g('TL','BR')+g('TR','BL')
        d1,d2=g('TL','BR'),g('TR','BL')
        res.append((rows,cols,d1,d2,min(d1,d2),abs(d1-d2)))
    return res
rng=random.Random(4242)
print("n   rows  cols(minλ-orient)  λ(minorient)  λ(maxorient)  cols(maxorient)  unpaired(max)")
for n in [16,20,24,30,36,40]:
    R=[];
    for t in range(15):
        E=cubic(n,rng); r=quad(n,E,rng)
        lo=min(r,key=lambda x:x[4]); hi=max(r,key=lambda x:x[4]); R.append((lo,hi))
    f=lambda i,j: st.mean(x[i][j] for x in R)
    mx=lambda i,j: max(x[i][j] for x in R)
    print(f"{n:3d} {f(0,0):5.1f}  {f(0,1):6.1f}  {f(0,4):6.2f}(max {mx(0,4)})  {f(1,4):6.2f}(max {mx(1,4)})  {f(1,1):6.1f}  {f(1,5):5.2f}")
