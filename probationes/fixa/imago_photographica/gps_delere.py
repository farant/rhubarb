"""gps_delere.py - locum ex JPEG telephoni delere IN LOCO (T9, D6)

Omnem segmentum APP1 "Exif\\0\\0" in plagula quaerit (etiam imaginum
secundarum per MPF inclusarum: iPhone tabulam lucis HDR cum Exif suo
infigit), IFD GPS (0x8825) cuiusque invenit, et OCTETOS VALORUM eius
omnes nullat: valores in introitu (IV octeti) et extra (offset, numerus
x magnitudo generis). Tag, genus, numerus, IFD ipsum, longitudo
plagulae et ceteri offset intacti manent: lector GPS praesentem videt,
valores nulli sunt. Nihil aliud mutatur (comparatio octetim in fine).

Numquam valores imprimit - solum numeros introituum et octetorum.

Usus: python3 -I gps_delere.py <fons.jpg> <exitus.jpg>
Exitus: 0 bene; 1 nullum IFD GPS aut structura mala.
"""
import struct
import sys

MAGNITUDO = {1: 1, 2: 1, 3: 2, 4: 4, 5: 8, 6: 1, 7: 1, 8: 2, 9: 4,
             10: 8, 11: 4, 12: 8}


def tiff_gps_delere(d, basis, finis):
    """d bytearray; TIFF in [basis, finis). Redde (introitus, octeti)
    nullati, aut None si IFD GPS abest."""
    ordo = bytes(d[basis:basis + 2])
    if ordo == b'MM':
        e = '>'
    elif ordo == b'II':
        e = '<'
    else:
        raise ValueError('TIFF ordo malus')

    def lege(fmt, off):
        if off < 0 or basis + off + struct.calcsize(fmt) > finis:
            raise ValueError('offset extra TIFF')
        return struct.unpack_from(e + fmt, d, basis + off)[0]

    def nulla(off, n):
        if off < 0 or basis + off + n > finis:
            raise ValueError('valor extra TIFF')
        d[basis + off:basis + off + n] = bytes(n)

    ifd0 = lege('I', 4)
    gps = None
    for k in range(lege('H', ifd0)):
        intr = ifd0 + 2 + 12 * k
        if lege('H', intr) == 0x8825:
            gps = lege('I', intr + 8)
    if gps is None:
        return None
    introitus = 0
    octeti = 0
    for k in range(lege('H', gps)):
        intr = gps + 2 + 12 * k
        genus = lege('H', intr + 2)
        numerus = lege('I', intr + 4)
        n = MAGNITUDO.get(genus, 1) * numerus
        if n <= 4:
            nulla(intr + 8, 4)
        else:
            nulla(lege('I', intr + 8), n)
        introitus += 1
        octeti += max(n, 4)
    return introitus, octeti


def main():
    fons, exitus = sys.argv[1], sys.argv[2]
    vetus = open(fons, 'rb').read()
    d = bytearray(vetus)
    blocos = 0
    summa_i = 0
    summa_o = 0
    p = 0
    while True:
        p = d.find(b'\xff\xe1', p)
        if p < 0:
            break
        if p + 10 <= len(d) and d[p + 4:p + 10] == b'Exif\x00\x00':
            longitudo = struct.unpack_from('>H', d, p + 2)[0]
            r = tiff_gps_delere(d, p + 10, min(p + 2 + longitudo, len(d)))
            if r is not None:
                blocos += 1
                summa_i += r[0]
                summa_o += r[1]
        p += 2
    if blocos == 0:
        sys.stderr.write('gps_delere: nullum IFD GPS\n')
        return 1
    mutati = sum(1 for a, b in zip(vetus, d) if a != b)
    assert len(d) == len(vetus)
    open(exitus, 'wb').write(bytes(d))
    print('gps_delere: %d IFD GPS, %d introitus, %d octeti valorum '
          'nullati (%d mutati), longitudo %d intacta'
          % (blocos, summa_i, summa_o, mutati, len(d)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
