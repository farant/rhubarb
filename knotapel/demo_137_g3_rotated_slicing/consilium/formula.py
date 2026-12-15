from math import comb, log2
def mu_rows(lam,h,d):
    # summed rows eigenvalue of group sum_{i<=h} A_i on a basis tensor with d a-perp positions
    return sum((-1)**i*comb(lam-d,i-d)*2**(lam-i) for i in range(d,h+1))
def mu_cols(lam,h,d):
    # columns group = sum_{i>h} A_i ; eigenvalue (-1)^i C(lam-d,i) 2^i, 0 if d>lam-i
    return sum((-1)**i*comb(lam-d,i)*2**i for i in range(h+1,lam+1) if d<=lam-i)
def surv(lam,h,alpha=1.0):
    # weighted slice count: positions at special dir = join (cost alpha); perp: 1 join(alpha)+2 fixings(1)
    r=sum(comb(lam,d)*alpha**(lam-d)*(alpha+2)**d for d in range(lam+1) if mu_rows(lam,h,d)!=0)
    c=sum(comb(lam,d)*alpha**(lam-d)*(alpha+2)**d for d in range(lam+1) if mu_cols(lam,h,d)!=0)
    return r,c
def best(lam,alpha=1.0):
    return min((sum(surv(lam,h,alpha)),h) for h in range(-1,lam+1))
print("check lam=3,h=2 rows survivors:", surv(3,2)[0], "(spec says 28)")
print("lam  maxsave_bits(alpha=1,with cancel)  best_h  F-formula save   alpha*")
for lam in [1,2,3,4,6,8,10,12,16,20,24,32,40]:
    t,h=best(lam)
    Fs=lambda k: sum(comb(lam,d)*3**d for d in range(0,k+1)) if k>=0 else 0
    nf=min(Fs(h2)+Fs(lam-h2-1) for h2 in range(-1,lam+1))
    # alpha* : largest alpha with best < 4^lam
    lo,hi=1.0,2.0
    for _ in range(40):
        mid=(lo+hi)/2
        if best(lam,mid)[0] < 4**lam: lo=mid
        else: hi=mid
    print(f"{lam:3d}  {2*lam-log2(t):8.2f}  h={h:3d}   {2*lam-log2(nf):8.2f}   {lo:.4f}")
