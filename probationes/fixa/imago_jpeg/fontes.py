"""fontes.py - imagines fontes pro fixis JPEG (imago T6)

Scribit PPM (et PGM geminos) deterministice, sola bibliotheca Pythonis:
  gradus    96 x 64  gradientes leves + strepitus semine fixo: onus
                     Huffman photographiae simile
  margines  75 x 53  margines duri, lineae unius pixeli, quadra
                     litteris similia; mensura impar: impletio MCU in
                     utroque axe
  minima_1x1, minima_1x17, minima_17x1  (Review Focus 1)
generare.sh eas per cjpeg comprimit; aurea per djpeg -dct int.

Usus: python3 -I fontes.py <directorium>
"""
import sys


class Sors:
    def __init__(self, semen):
        self.s = semen & 0xFFFFFFFF

    def proximum(self):
        self.s = (self.s * 1103515245 + 12345) & 0xFFFFFFFF
        return (self.s >> 16) & 0x7FFF


def coercere(v):
    return max(0, min(255, v))


def gradus(lat=96, alt=64):
    sors = Sors(20261201)
    pix = []
    for y in range(alt):
        for x in range(lat):
            n = [(sors.proximum() % 41) - 20 for _ in range(3)]
            r = x * 255 // (lat - 1)
            g = y * 255 // (alt - 1)
            b = 128 + ((x - y) * 2)
            pix.append(tuple(coercere(c + d) for c, d in zip((r, g, b), n)))
    return lat, alt, pix


def margines(lat=75, alt=53):
    sors = Sors(7)
    pix = []
    for y in range(alt):
        for x in range(lat):
            c = (240, 236, 220)                 # charta
            if x < 25:
                c = (200, 30, 40) if (x // 5 + y // 5) % 2 else (20, 20, 90)
            if y == 10 or x == 40:              # lineae unius pixeli
                c = (0, 0, 0)
            if 45 <= x < 70 and 20 <= y < 45:   # 'litterae': quadra
                gx, gy = (x - 45) // 5, (y - 20) // 5
                if (sors.proximum() >> 3) % 3 == 0 or gx == gy:
                    c = (10, 10, 10)
            if (x * 7 + y * 3) % 23 == 0:
                c = (250, 250, 0)
            pix.append(c)
    return lat, alt, pix


def minima(lat, alt):
    pix = [((x * 50 + 30) % 256, (y * 13 + 200) % 256, 90 + x + y)
           for y in range(alt) for x in range(lat)]
    return lat, alt, pix


def scribere(d, titulus, lat, alt, pix):
    with open('%s/%s.ppm' % (d, titulus), 'wb') as f:
        f.write(b'P6\n%d %d\n255\n' % (lat, alt))
        f.write(bytes(c for p in pix for c in p))
    with open('%s/%s.pgm' % (d, titulus), 'wb') as f:
        f.write(b'P5\n%d %d\n255\n' % (lat, alt))
        f.write(bytes((r * 77 + g * 150 + b * 29) >> 8 for r, g, b in pix))


def principale(d):
    scribere(d, 'gradus', *gradus())
    scribere(d, 'margines', *margines())
    for lat, alt in ((1, 1), (1, 17), (17, 1)):
        scribere(d, 'minima_%dx%d' % (lat, alt), *minima(lat, alt))


if __name__ == '__main__':
    principale(sys.argv[1])
