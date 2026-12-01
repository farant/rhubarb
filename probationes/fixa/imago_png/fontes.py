"""fontes.py - fixa PNG pro probatio_imago_png_lector (imago T4)

Scribit PNG manu (zlib + struct bibliothecae Pythonis), ut omne
genus coloris x profunditas x tRNS et omnis forma hostilis octetim
regatur. Oraculum NON hic est: generare.sh imagines per magick
decodificat (RGBA aureum) - scriptor et lector independentes.

Fons: 13 x 7 (latitudo impar: versus sub-octeti in medio octeti
desinunt), gradiens + strepitus LCG semine fixo. Exemplaria XVI
bitorum octetos humiles ex strepitu ferunt, ut regula 'octetus altus'
(spec III) a rotundatione discernatur.

Filtra: versus y filtrum y % 5 fert (0..4 omnia in quaque imagine).

Adam7 (T5): quodque fixum matricis geminum intertextum habet (*_i),
pixelis iisdem; generare.sh per magick probat aureum gemini idem esse.
Imagines minimae (a*) transitus vacuos habent.

Usus: python3 -I fontes.py <directorium>
"""
import struct
import sys
import zlib

LAT, ALT = 13, 7


class Sors:
    def __init__(self, semen):
        self.s = semen & 0xFFFFFFFF

    def proximum(self):
        self.s = (self.s * 1103515245 + 12345) & 0xFFFFFFFF
        return (self.s >> 16) & 0x7FFF


def fons(lat=LAT, alt=ALT):
    """RGBA XVI bitorum per pixelum: (r, g, b, a) in 0..65535"""
    sors = Sors(20261201)
    pix = []
    for y in range(alt):
        versus = []
        for x in range(lat):
            r = (x * 255 // max(1, lat - 1)) << 8
            g = (y * 255 // max(1, alt - 1)) << 8
            b = ((x + y) * 255 // max(1, lat + alt - 2)) << 8
            a = (255 - x * 10) << 8
            n = [sors.proximum() for _ in range(4)]
            versus.append(tuple(
                max(0, min(65535, v + (k % 4096) - 2048))
                for v, k in zip((r, g, b, a), n)))
        pix.append(versus)
    return pix


def fragmentum(genus, onus, crc_falsum=False):
    crc = zlib.crc32(genus + onus) & 0xFFFFFFFF
    if crc_falsum:
        crc ^= 1
    return struct.pack('>I', len(onus)) + genus + onus + \
        struct.pack('>I', crc)


def caput(lat, alt, prof, genus, intertextura=0):
    return fragmentum(b'IHDR', struct.pack('>IIBBBBB', lat, alt, prof,
                                           genus, 0, 0, intertextura))


SIGNUM = b'\x89PNG\r\n\x1a\n'
FINIS = fragmentum(b'IEND', b'')


def paeth(a, b, c):
    p = a + b - c
    pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
    if pa <= pb and pa <= pc:
        return a
    if pb <= pc:
        return b
    return c


def filtrare(versus, bpp, filtrum_vis=None):
    """versus = lista octetorum crudorum; reddit octetos filtratos cum
    octeto filtri ante quemque"""
    ex = b''
    priores = bytes(len(versus[0]))
    for y, v in enumerate(versus):
        f = (y % 5) if filtrum_vis is None else filtrum_vis(y)
        o = bytearray()
        for i, val in enumerate(v):
            a = v[i - bpp] if i >= bpp else 0
            b = priores[i]
            c = priores[i - bpp] if i >= bpp else 0
            praed = (0, a, b, (a + b) // 2, paeth(a, b, c))[f % 5]
            o.append((val - praed) & 0xFF)
        ex += bytes([f]) + bytes(o)
        priores = v
    return ex


def stipare(valores, prof):
    """valores (0 .. 2^prof - 1) in octetos, bits altiores primum"""
    if prof >= 8:
        o = bytearray()
        for v in valores:
            o += struct.pack('>H', v) if prof == 16 else bytes([v])
        return bytes(o)
    o = bytearray()
    acc, n = 0, 0
    for v in valores:
        acc = (acc << prof) | v
        n += prof
        if n == 8:
            o.append(acc)
            acc, n = 0, 0
    if n:
        o.append(acc << (8 - n))
    return bytes(o)


def griseus(p):
    r, g, b, _ = p
    return (r * 3 + g * 6 + b) // 10


def crudum(pix, genus, prof, tabula_index=None):
    """versus crudi (sine filtro) et bpp"""
    canales = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[genus]
    versus = []
    for y in range(len(pix)):
        valores = []
        for x in range(len(pix[0])):
            p = pix[y][x]
            if genus == 0:
                valores.append(griseus(p) >> (16 - prof))
            elif genus == 2:
                valores += [c >> (16 - prof) for c in p[:3]]
            elif genus == 3:
                valores.append(tabula_index[y][x])
            elif genus == 4:
                valores += [griseus(p) >> (16 - prof), p[3] >> (16 - prof)]
            else:
                valores += [c >> (16 - prof) for c in p]
        versus.append(stipare(valores, prof))
    bpp = max(1, canales * prof // 8)
    return versus, bpp


ADAM7 = ((0, 0, 8, 8), (4, 0, 8, 8), (0, 4, 4, 8), (2, 0, 4, 4),
         (0, 2, 2, 4), (1, 0, 2, 2), (0, 1, 1, 2))


def data_filtrata(pix, genus, prof, index, intertextura, filtrum_vis):
    """data cruda filtrata; Adam7: transitus deinceps, vacui (latitudo
    aut altitudo nulla) NULLOS octetos ferunt, ne octetum filtri
    quidem"""
    if not intertextura:
        versus, bpp = crudum(pix, genus, prof, index)
        return filtrare(versus, bpp, filtrum_vis)
    lat, alt = len(pix[0]), len(pix)
    ex = b''
    for (x0, y0, dx, dy) in ADAM7:
        xs, ys = range(x0, lat, dx), range(y0, alt, dy)
        if not xs or not ys:
            continue
        sub = [[pix[y][x] for x in xs] for y in ys]
        subi = [[index[y][x] for x in xs] for y in ys] if index else None
        versus, bpp = crudum(sub, genus, prof, subi)
        ex += filtrare(versus, bpp, filtrum_vis)
    return ex


def imago(genus, prof, pix, ante=b'', post_caput=b'', tabula=None,
          index=None, idat_mutare=None, filtrum_vis=None, intertextura=0):
    data = data_filtrata(pix, genus, prof, index, intertextura,
                         filtrum_vis)
    if idat_mutare:
        data = idat_mutare(data)
    corpus = SIGNUM + caput(len(pix[0]), len(pix), prof, genus,
                            intertextura) + post_caput
    if tabula is not None:
        corpus += fragmentum(b'PLTE', b''.join(bytes(c) for c in tabula))
    corpus += ante + fragmentum(b'IDAT', zlib.compress(data, 9)) + FINIS
    return corpus


def tabula_et_index(n, semen):
    sors = Sors(semen)
    tabula = [((i * 97) % 256, (i * 57 + 30) % 256, (255 - i * 13) % 256)
              for i in range(n)]
    index = [[sors.proximum() % n for _ in range(LAT)] for _ in range(ALT)]
    return tabula, index


def aequare(pix, genus, prof):
    """pixela quaedam pixelo (0,0) aequare, ut tRNS plura tegat"""
    pix = [list(v) for v in pix]
    for (x, y) in ((5, 2), (12, 6), (0, 4)):
        pix[y][x] = pix[0][0]
    return pix


def scribere(d, titulus, octeti):
    with open('%s/%s.png' % (d, titulus), 'wb') as f:
        f.write(octeti)


def principale(d):
    pix = fons()
    matrix(d, pix, imago_plana=imago)

    # gemini Adam7: pixela eadem, intertextura I
    def imago_intertexta(*a, **k):
        return imago(*a, intertextura=1, **k)

    def scribere_i(d2, titulus, octeti):
        scribere(d2, titulus + '_i', octeti)
    matrix(d, pix, imago_plana=imago_intertexta, scriptor=scribere_i)

    # minimae Adam7 (Review Focus 1): transitus sine pixelis
    for lat, alt in ((1, 1), (3, 2), (1, 9)):
        scribere(d, 'a%dx%d' % (lat, alt),
                 imago(6, 8, fons(lat, alt), intertextura=1))
    scribere(d, 'a3x2_g1', imago(0, 1, fons(3, 2), intertextura=1))

    hostiles(d, pix)

    # fons VIII bitorum crudus pro magick (generare.sh PNG32/PNG8 ex eo
    # scribit - encoder libpng realis, filtra adaptiva; deinde delet)
    with open('%s/_fons.rgba' % d, 'wb') as f:
        for versus in pix:
            for p in versus:
                f.write(bytes(c >> 8 for c in p))


def matrix(d, pix, imago_plana, scriptor=scribere):
    imago = imago_plana
    scribere = scriptor

    # genus 0 (griseus): 1, 2, 4, 8, 16; tRNS ad 2, 8, 16
    for prof in (1, 2, 4, 8, 16):
        scribere(d, 'g%d' % prof, imago(0, prof, pix))
    for prof in (2, 8, 16):
        pq = aequare(pix, 0, prof)
        g0 = griseus(pq[0][0]) >> (16 - prof)
        scribere(d, 'g%d_trns' % prof, imago(
            0, prof, pq, ante=fragmentum(b'tRNS', struct.pack('>H', g0))))

    # genus 2 (RGB): 8, 16; tRNS ad utrumque
    for prof in (8, 16):
        scribere(d, 'rgb%d' % prof, imago(2, prof, pix))
        pq = aequare(pix, 2, prof)
        r, g, b = (c >> (16 - prof) for c in pq[0][0][:3])
        scribere(d, 'rgb%d_trns' % prof, imago(
            2, prof, pq, ante=fragmentum(b'tRNS',
                                         struct.pack('>HHH', r, g, b))))

    # genus 3 (tabula): 1, 2, 4, 8; tRNS (brevior tabula) ad 2, 8
    for prof, n in ((1, 2), (2, 3), (4, 13), (8, 200)):
        tabula, index = tabula_et_index(n, 7 + prof)
        scribere(d, 'p%d' % prof, imago(3, prof, pix, tabula=tabula,
                                         index=index))
        if prof in (2, 8):
            alpha = bytes((i * 61 + 20) % 256 for i in range(n - 1))
            scribere(d, 'p%d_trns' % prof, imago(
                3, prof, pix, tabula=tabula, index=index,
                ante=fragmentum(b'tRNS', alpha)))

    # genus 4 (griseus + alpha), 6 (RGBA): 8, 16
    for prof in (8, 16):
        scribere(d, 'ga%d' % prof, imago(4, prof, pix))
        scribere(d, 'rgba%d' % prof, imago(6, prof, pix))


def hostiles(d, pix):
    rgb8 = lambda **k: imago(2, 8, pix, **k)

    # index >= longitudo tabulae (V colores, pixelum unum IX)
    tabula, index = tabula_et_index(5, 3)
    index[3][6] = 9
    scribere(d, 'h_index', imago(3, 4, pix, tabula=tabula, index=index))
    # tRNS longior tabula
    tabula, index = tabula_et_index(4, 5)
    scribere(d, 'h_trns_longa', imago(
        3, 8, pix, tabula=tabula, index=index,
        ante=fragmentum(b'tRNS', bytes(6))))
    # PLTE in genere 2: suggestio, neglegitur (== rgb8)
    scribere(d, 'h_plte_rgb', rgb8(tabula=[(1, 2, 3), (4, 5, 6)]))
    # fragmenta ignota: criticum ABCD, accessorium abCD
    scribere(d, 'h_criticum', rgb8(ante=fragmentum(b'ABCD', b'xyz')))
    scribere(d, 'h_accessorium', rgb8(ante=fragmentum(b'abCD', b'xyz')))
    # capita mala
    scribere(d, 'h_p16', SIGNUM + caput(LAT, ALT, 16, 3) +
             fragmentum(b'PLTE', bytes(6)) +
             fragmentum(b'IDAT', zlib.compress(bytes(ALT))) + FINIS)
    scribere(d, 'h_genus5', SIGNUM + caput(LAT, ALT, 8, 5) +
             fragmentum(b'IDAT', zlib.compress(bytes(ALT))) + FINIS)
    scribere(d, 'h_lat0', SIGNUM + caput(0, ALT, 8, 2) +
             fragmentum(b'IDAT', zlib.compress(bytes(ALT))) + FINIS)
    integra = rgb8()
    idat = integra.index(b'IDAT') - 4
    scribere(d, 'h_idat_primum', SIGNUM + integra[idat:-12] +
             caput(LAT, ALT, 8, 2) + FINIS)
    # filtrum V in versu III
    scribere(d, 'h_filtrum5', rgb8(
        filtrum_vis=lambda y: 5 if y == 3 else y % 5))
    # inflatio: octetus unus ultra / citra mensuram IHDR
    scribere(d, 'h_nimis', rgb8(idat_mutare=lambda b: b + b'\x00'))
    scribere(d, 'h_brevis', rgb8(idat_mutare=lambda b: b[:-1]))
    # segmenta ante IDAT (positus non ex zlib pendent); longitudines
    # in probatione: iCCP 20, eXIf 10, gAMA 4, sRGB 1, cICP 4, tEXt 11,
    # iTXt 18 (onera fixa; profilum fictum, non interpretatur)
    seg = (fragmentum(b'iCCP', b'profilum\x00\x00' + bytes(range(10))) +
           fragmentum(b'eXIf', b'MM\x00\x2a\x00\x00\x00\x08\x00\x00') +
           fragmentum(b'gAMA', struct.pack('>I', 45455)) +
           fragmentum(b'sRGB', b'\x00') +
           fragmentum(b'cICP', b'\x01\x0d\x00\x01') +
           fragmentum(b'tEXt', b'Titulus\x00Ave') +
           fragmentum(b'iTXt', b'Titulus\x00\x00\x00la\x00\x00Ave!'))
    scribere(d, 'h_segmenta', rgb8(post_caput=seg))


if __name__ == '__main__':
    principale(sys.argv[1])
