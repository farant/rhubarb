# LineBreakEx.txt from ICU's ppucd.txt. Usage:
#   python3 -I tools/runae_linea_extrahere.py ppucd.txt LineBreakEx.txt
import sys
src,out=sys.argv[1:3]
D={};B=[];R=[]
base={}
props=[None]*0x110000
def parse(fs):
    d={}
    for f in fs:
        if '=' in f:
            k,v=f.split('=',1);d[k]=v
        elif f.startswith('-'):d[f[1:]]=False
        else:d[f]=True
    return d
defaults={};block={}
want=('lb','ea','gc','ExtPict')
import array
P={k:['']*0x110000 for k in want}
def rng(s):
    a=s.split('..');return int(a[0],16),int(a[-1],16)
for l in open(src,encoding='utf8'):
    l=l.rstrip('\n')
    if not l or l[0]=='#':continue
    f=l.split(';')
    if f[0]=='defaults':
        defaults=parse(f[2:]);defaults.setdefault('ExtPict',False)
        for k in want:P[k]=[defaults[k]]*0x110000
    elif f[0] in('block','cp','unassigned'):
        d=parse(f[2:]);a,b=rng(f[1])
        if f[0]=='block':
            block=dict(defaults);block.update({k:v for k,v in d.items() if k in want});src_=block;br=(a,b)
            for k in want:
                for c in range(a,b+1):P[k][c]=block[k]
        else:
            e=dict(defaults if f[0]=='unassigned' and not(br[0]<=a<=br[1]) else (block if br[0]<=a<=br[1] else defaults))
            if f[0]=='unassigned': e['gc']='Cn'
            e.update({k:v for k,v in d.items() if k in want})
            for k in want:
                for c in range(a,b+1):P[k][c]=e[k]
o=open(out,'w');s=0
row=lambda c:(P['lb'][c],P['ea'][c],P['gc'][c],bool(P['ExtPict'][c]))
p=row(0)
o.write('# LineBreak properties, Unicode 15.1.0, extracted from ICU ppucd.txt; see PROVENIENTIA_LINEAE.md\n# first..last;Line_Break;East_Asian_Width;General_Category;Extended_Pictographic\n')
for c in range(1,0x110001):
    q=row(c) if c<0x110000 else None
    if q!=p:
        o.write('%04X..%04X;%s;%s;%s;%s\n'%(s,c-1,p[0],p[1],p[2],'Y' if p[3] else 'N'));s=c;p=q
o.close()
