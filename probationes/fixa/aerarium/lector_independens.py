#!/usr/bin/env python3
"""Testis independens formae aerarii (aerarium.h).

ChaCha20-Poly1305 Pythone puro ex RFC 8439 scriptum - nullum codicem
cum lib/aead.c aut lib/aerarium.c communicat.

  python3 probationes/fixa/aerarium/lector_independens.py
      vectores RFC 8439 (probationes/fixa/arca/rfc8439.txt); deinde
      CLAUSTRUM ex integro construit (caput + clavis aerarii sigillata)
      et cum CLAUSTRUM_AUREUM in probationes/probatio_aerarium.c
      comparat; item SECRETUM ("abcde" sub titulo "alpha", clavis
      per HMAC-SHA256 Pythonis) cum SECRETUM_AUREUM.

Argon2id Pythone puro NON reficitur: clavis ex pinna CLAVIS_PHRASIS in
probatione sumitur (argon2id domus contra RFC 9106 probatur, et
probatio pinnam per argon2id_computare confirmat) - testis hic est
COMPOSITIONIS (caput, clavis directe, vector nullus, aad = caput).

Ex radice repositorii currendum. Claves hic octeti numerantes sunt
(eaedem ac in probatione), numquam verae. Non est porta: manu curritur
cum forma tangitur. Ultimum cursum: 2026-12-08, bonum.
"""
import struct, hmac, re, sys
def rotl(v,c): return ((v<<c)&0xffffffff)|(v>>(32-c))
def qr(s,a,b,c,d):
    s[a]=(s[a]+s[b])&0xffffffff; s[d]=rotl(s[d]^s[a],16)
    s[c]=(s[c]+s[d])&0xffffffff; s[b]=rotl(s[b]^s[c],12)
    s[a]=(s[a]+s[b])&0xffffffff; s[d]=rotl(s[d]^s[a],8)
    s[c]=(s[c]+s[d])&0xffffffff; s[b]=rotl(s[b]^s[c],7)
def block(key,ctr,nonce):
    st=list(struct.unpack('<4I',b'expand 32-byte k'))+list(struct.unpack('<8I',key))+[ctr]+list(struct.unpack('<3I',nonce))
    w=st[:]
    for _ in range(10):
        qr(w,0,4,8,12);qr(w,1,5,9,13);qr(w,2,6,10,14);qr(w,3,7,11,15)
        qr(w,0,5,10,15);qr(w,1,6,11,12);qr(w,2,7,8,13);qr(w,3,4,9,14)
    return struct.pack('<16I',*[(w[i]+st[i])&0xffffffff for i in range(16)])
def chacha(key,ctr,nonce,data):
    out=bytearray()
    for i in range(0,len(data),64):
        ks=block(key,ctr+i//64,nonce); out+=bytes(a^b for a,b in zip(data[i:i+64],ks))
    return bytes(out)
def poly(key,msg):
    r=int.from_bytes(key[:16],'little')&0x0ffffffc0ffffffc0ffffffc0fffffff; s=int.from_bytes(key[16:],'little'); a=0; p=(1<<130)-5
    for i in range(0,len(msg),16):
        n=int.from_bytes(msg[i:i+16]+b'\x01','little'); a=((a+n)*r)%p
    return ((a+s)&((1<<128)-1)).to_bytes(16,'little')
def pad(x): return b'\x00'*((16-len(x)%16)%16)
def signum(key,nonce,aad,ct):
    otk=block(key,0,nonce)[:32]
    return poly(otk,aad+pad(aad)+ct+pad(ct)+struct.pack('<QQ',len(aad),len(ct)))
def sigillare(key,nonce,aad,planum):
    ct=chacha(key,1,nonce,planum)
    return ct,signum(key,nonce,aad,ct)
def aperire(key,nonce,aad,ct,tag):
    assert hmac.compare_digest(signum(key,nonce,aad,ct),tag),'signum non congruit'
    return chacha(key,1,nonce,ct)
h=bytes.fromhex
# RFC 8439 2.8.2: hic lector se ipsum probat
f=dict(l.strip().split('=') for l in open('probationes/fixa/arca/rfc8439.txt') if '=' in l and not l.startswith('#'))
for v in 'ab':
    assert aperire(h(f[v+'.clavis']),h(f[v+'.vector']),h(f[v+'.aad']),h(f[v+'.cifratum']),h(f[v+'.signum']))==h(f[v+'.planum'])
    assert sigillare(h(f[v+'.clavis']),h(f[v+'.vector']),h(f[v+'.aad']),h(f[v+'.planum']))==(h(f[v+'.cifratum']),h(f[v+'.signum']))

fons=open('probationes/probatio_aerarium.c').read()
def pinna(titulus):
    m=re.search(r'#define '+titulus+r' \\\n((?:\s+"[0-9a-f]*"(?: \\)?\n)+)',fons)
    assert m,titulus
    return h(''.join(re.findall(r'"([0-9a-f]*)"',m.group(1))))

# CLAUSTRUM: caput XCVI, clavis aerarii sigillata XXXII, signum XVI
clavis_phrasis=pinna('CLAVIS_PHRASIS'); assert len(clavis_phrasis)==32
clavis_aerarii=bytes(range(32))
sal=bytes(0x40+k for k in range(32))
caput=b'AERARIUM'+struct.pack('>II',1,1)+sal+struct.pack('>III',8192,1,1)+b'\x00'*36
assert len(caput)==96
ct,tag=sigillare(clavis_phrasis,b'\x00'*12,caput,clavis_aerarii)
claustrum=caput+ct+tag
assert len(claustrum)==144
# SECRETUM: caput CXLIV, secretum sigillatum, signum XVI. Clavis per
# HMAC-SHA256 bibliothecae Pythonis (nihil cum lib/sigillum.c commune).
import hashlib
titulus=b'alpha'; secretum=b'abcde'
clavis_secreti=hmac.new(clavis_aerarii,b'aerarium/secretum/1:'+sal,hashlib.sha256).digest()
caput2=(b'AERARIUM'+struct.pack('>II',1,2)+sal+struct.pack('>II',len(secretum),len(titulus))
        +titulus+b'\x00'*(64-len(titulus))+b'\x00'*24)
assert len(caput2)==144
ct2,tag2=sigillare(clavis_secreti,b'\x00'*12,caput2,secretum)
plagula=caput2+ct2+tag2
assert len(plagula)==165
assert aperire(clavis_secreti,b'\x00'*12,caput2,ct2,tag2)==secretum

def scribere(x):
    x=x.hex()
    print('\n'.join('    "%s"%s'%(x[i:i+64],' \\' if i+64<len(x) else '') for i in range(0,len(x),64)))
if '-scribere' in sys.argv:
    scribere(claustrum); print(); scribere(plagula)
    sys.exit(0)
assert pinna('CLAUSTRUM_AUREUM')==claustrum,'CLAUSTRUM_AUREUM differt'
print('lector independens: claustrum bonum')
assert pinna('SECRETUM_AUREUM')==plagula,'SECRETUM_AUREUM differt'
print('lector independens: secretum bonum')
