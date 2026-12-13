import itertools, random
from fractions import Fraction as Fr
from math import comb
# per-bit pair vectors indexed by (first,second) -> 2*first+second
a=[1,0,0,1]; Z=[1,0,0,-1]; e01=[0,1,0,0]; e10=[0,0,1,0]
rows_basis=[a,Z,e01,e10]          # index 0 = special
sig=[0,1,-1,0]; X=[0,1,1,0]; e00=[1,0,0,0]; e11=[0,0,0,1]
cols_basis=[sig,e00,e11,X]        # index 0 = special
def ss(vec):  # (s x s) vec, s=[[0,1],[-1,0]] acting on each bit of the pair
    s=[[0,1],[-1,0]]; out=[0]*4
    for p in range(2):
        for q in range(2):
            out[2*p+q]=sum(s[p][i]*s[q][j]*vec[2*i+j] for i in range(2) for j in range(2))
    return out
def n2(v): return sum(x*x for x in v)
def mu_rows(lam,h,d): return sum((-1)**i*comb(lam-d,i-d)*2**(lam-i) for i in range(d,h+1))
def mu_cols(lam,h,d): return sum((-1)**i*comb(lam-d,i)*2**i for i in range(h+1,lam+1) if d<=lam-i)
def check(lam,h,rng):
    # random 2x2 gadget: four quadrant tensors each over its lam crossing legs, values random
    TL={k:rng.randrange(-5,6) for k in itertools.product((0,1),repeat=lam)}
    TR={k:rng.randrange(-5,6) for k in itertools.product((0,1),repeat=lam)}
    BL={k:rng.randrange(-5,6) for k in itertools.product((0,1),repeat=lam)}
    BR={k:rng.randrange(-5,6) for k in itertools.product((0,1),repeat=lam)}
    # truth: x=TL legs, u=TR legs, y=BL legs, v=BR legs; crossing [x=v][y=u]
    truth=sum(TL[x]*TR[u]*BL[u]*BR[x] for x in TL for u in TR)
    tot=Fr(0); nsl=0
    for ks in itertools.product(range(4),repeat=lam):
        d=sum(1 for k in ks if k)
        w=mu_rows(lam,h,d)
        if w:
            nsl+=1
            top=Fr(0); bot=Fr(0); nrm=1
            for k in ks: nrm*=n2(rows_basis[k])
            for x in TL:
                for u in TR:
                    c=1
                    for j,k in enumerate(ks): c*=ss(rows_basis[k])[2*x[j]+u[j]]
                    top+=TL[x]*TR[u]*c
            for y in BL:
                for v in BR:
                    c=1
                    for j,k in enumerate(ks): c*=rows_basis[k][2*y[j]+v[j]]
                    bot+=BL[y]*BR[v]*c
            tot+=Fr(w,nrm)*top*bot
        w=mu_cols(lam,h,d)
        if w:
            nsl+=1
            L=Fr(0); R=Fr(0); nrm=1
            for k in ks: nrm*=n2(cols_basis[k])
            for x in TL:
                for y in BL:
                    c=1
                    for j,k in enumerate(ks): c*=cols_basis[k][2*x[j]+y[j]]
                    L+=TL[x]*BL[y]*c
            for u in TR:
                for v in BR:
                    c=1
                    for j,k in enumerate(ks): c*=cols_basis[k][2*u[j]+v[j]]
                    R+=TR[u]*BR[v]*c
            tot+=Fr(w,nrm)*L*R
    return truth, tot, nsl
rng=random.Random(7)
for lam in (1,2,3):
    for h in range(-1,lam+1):
        t,v,n=check(lam,h,rng)
        print(lam,h,"OK" if t==v else f"MISMATCH {t} {v}", "slices",n)
