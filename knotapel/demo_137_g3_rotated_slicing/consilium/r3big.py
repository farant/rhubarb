import random, statistics as st
exec(open('r3lam.py').read().split("rng=random.Random(4242)")[0])
rng=random.Random(99)
for n in [60,100,160]:
    L=[]
    for t in range(3):
        E=cubic(n,rng); r=quad(n,E,rng)
        L.append((r[0][0], max(x[4] for x in r), min(x[4] for x in r), max(r,key=lambda x:x[4])[1]))
    print(n, "rows cut", [x[0] for x in L], "λ max-orient", [x[1] for x in L], "λ min-orient", [x[2] for x in L], "cols(max)", [x[3] for x in L])
