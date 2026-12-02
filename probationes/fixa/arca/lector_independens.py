#!/usr/bin/env python3
"""Lector independens obiecti sigillati arcae (arca-spec II.3).

ChaCha20-Poly1305 Pythone puro ex RFC 8439 scriptum - nullum codicem
cum lib/aead.c aut lib/arca_forma.c communicat. Testis ALTER formae:

  python3 probationes/fixa/arca/lector_independens.py          (~1 s)
      vectores RFC 8439; obiectum_aureum.bin aperit et planum probat
  python3 probationes/fixa/arca/lector_independens.py -tria    (~1 min)
      obiectum trium frustorum ex integro construit et sigillum
      SHA-256 cum pinna in probatio_arca_forma.c (SIGILLUM_TRIUM)
      comparat

  python3 probationes/fixa/arca/lector_independens.py -anulus  (~1 s)
      anulus_aureus.bin (genus IV) aperit: caput, frustum unum sub
      clave pinnata, textus anuli. Argon2id Pythone puro NON reficitur:
      clavis ex pinna CLAVIS_AUREA in probatio_arca_phrasis.c sumitur
      (argon2id domus contra RFC 9106 probatur) - testis hic est
      COMPOSITIONIS (clavis directe, vector, aad), non derivationis.

Ex radice repositorii currendum. Claves hic octeti numerantes sunt
(eaedem ac in probatione), numquam verae. Non est porta: manu curritur
cum forma tangitur. Ultimum cursum: 2026-12-01, omnes tres boni.
"""
import struct, hmac, hashlib, sys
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
def aperire(key,nonce,aad,ct,tag):
    otk=block(key,0,nonce)[:32]
    mac=poly(otk,aad+pad(aad)+ct+pad(ct)+struct.pack('<QQ',len(aad),len(ct)))
    assert hmac.compare_digest(mac,tag),'signum non congruit'
    return chacha(key,1,nonce,ct)
# RFC 8439 2.8.2 self-check of this reader
f=dict(l.strip().split('=') for l in open('probationes/fixa/arca/rfc8439.txt') if '=' in l and not l.startswith('#'))
h=bytes.fromhex
assert aperire(h(f['a.clavis']),h(f['a.vector']),h(f['a.aad']),h(f['a.cifratum']),h(f['a.signum']))==h(f['a.planum'])
assert aperire(h(f['b.clavis']),h(f['b.vector']),h(f['b.aad']),h(f['b.cifratum']),h(f['b.signum']))==h(f['b.planum'])
# the golden object
o=open('probationes/fixa/arca/obiectum_aureum.bin','rb').read()
caput=o[:76]; assert caput[:4]==b'ARCA' and caput[4]==1 and caput[5]==3 and caput[6:8]==b'\0\0'
magistra=struct.unpack('>I',caput[8:12])[0]; assert magistra==1 and struct.unpack('>I',caput[12:16])[0]==1048576
m1=bytes((16+i)&255 for i in range(32))
inv=hmac.new(m1,b'arca/involucrum/1',hashlib.sha256).digest()
clavis=aperire(inv,caput[16:28],caput[:16]+b'a/massae/x',caput[28:60],caput[60:76])
assert clavis==bytes(0xC0+i for i in range(32))
planum=aperire(clavis,b'\0'*7+struct.pack('>I',0)+b'\x01',caput,o[76:-16],o[-16:])
assert planum==bytes((k*31+(k>>8))&255 for k in range(100)),planum
print('LECTOR INDEPENDENS: vectores RFC boni; obiectum aureum apertum, planum', len(planum), 'octeti congruit')

if '-tria' in sys.argv:
    def sigillare(key,nonce,aad,pt):
        otk=block(key,0,nonce)[:32]; ct=chacha(key,1,nonce,pt)
        return ct, poly(otk,aad+pad(aad)+ct+pad(ct)+struct.pack('<QQ',len(aad),len(ct)))
    F=1048576; n=2*F+F//2
    planum=bytes((k*31+(k>>8))&255 for k in range(n))
    fort=bytes((0xC0+k)&255 for k in range(44)); clavis=fort[:32]; vec=fort[32:]
    c0=b'ARCA'+bytes([1,3,0,0])+struct.pack('>II',1,F)
    w,t=sigillare(inv,vec,c0+b'a/massae/x',clavis); caput=c0+vec+w+t
    o=bytearray(caput)
    for i in range(3):
        ct,tag=sigillare(clavis,b'\0'*7+struct.pack('>I',i)+bytes([1 if i==2 else 0]),caput,planum[i*F:(i+1)*F]); o+=ct+tag
    pinna=[l for l in open('probationes/probatio_arca_forma.c') if l.strip().startswith('"') and len(l.strip())==66][0].strip().strip('"')
    assert hashlib.sha256(o).hexdigest()==pinna,(hashlib.sha256(o).hexdigest(),pinna)
    print('LECTOR INDEPENDENS: obiectum trium frustorum', len(o), 'octeti = pinna', pinna[:16]+'...')

if '-anulus' in sys.argv:
    import re
    fons=open('probationes/probatio_arca_phrasis.c').read()
    K=bytes.fromhex(re.search(r'#define CLAVIS_AUREA \\\n\s*"([0-9a-f]{64})"',fons).group(1))
    o=open('probationes/fixa/arca/anulus_aureus.bin','rb').read()
    c=o[:76]
    assert c[:4]==b'ARCA' and c[4]==1 and c[5]==4 and c[6:8]==b'\0\0' and c[8:12]==b'\0'*4
    assert struct.unpack('>I',c[12:16])[0]==1048576
    assert c[16:48]==bytes(0x32+i for i in range(32)), 'sal'
    assert struct.unpack('>III',c[48:60])==(65536,3,1)
    assert struct.unpack('>I',c[60:64])[0]==3 and c[64:76]==b'\0'*12, 'versio'
    t=aperire(K,b'\0'*7+struct.pack('>I',0)+b'\x01',c,o[76:-16],o[-16:]).decode()
    exp='arca-anulus 1\narca 01M7K0QRG4AW6EX0XFECK5RV6M\nnomina '+bytes(0xA0+i for i in range(32)).hex()+'\n'
    exp+=''.join('magistra %d %s\n'%(m,bytes(((m*16)+i)&255 for i in range(32)).hex()) for m in (1,2))
    assert t==exp,t
    print('LECTOR INDEPENDENS: anulus aureus (genus IV) apertus, textus', len(t), 'octeti congruit')
