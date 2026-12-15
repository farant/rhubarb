"""fontes.py - imago fons pro fixis imago_photographica (T6)

Scribit fons.ppm, 400 x 300, deterministice, sola bibliotheca
Pythonis: gradientes leves (caelum, solum), strepitus semine fixo
(onus Huffman photographiae simile), et figurae asymmetricae (sol in
angulo, columna, linea obliqua) ut orientatio mala appareat.
generare.sh eam per cjpeg comprimit (baseline, 4:2:0).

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


def fons(lat=400, alt=300):
    sors = Sors(20261202)
    pix = []
    for y in range(alt):
        for x in range(lat):
            if y < alt * 3 // 5:
                c = (90 + y // 4, 140 + y // 5, 230 - y // 6)
            else:
                c = (70 + x // 8, 120 - (y - 180) // 3, 40 + x // 20)
            if (x - 330) ** 2 + (y - 50) ** 2 < 28 ** 2:
                c = (250, 220, 90)
            if 60 <= x < 85 and 70 <= y < 260:
                c = (120, 70, 40)
            if abs((y - 150) - (x - 200) // 3) <= 1 and 120 <= x < 380:
                c = (20, 20, 20)
            n = (sors.proximum() % 17) - 8
            pix.append(tuple(coercere(v + n) for v in c))
    return lat, alt, pix


def scribere(via, lat, alt, pix):
    with open(via, 'wb') as f:
        f.write(b'P6\n%d %d\n255\n' % (lat, alt))
        f.write(bytes(v for p in pix for v in p))


if __name__ == '__main__':
    lat, alt, pix = fons()
    scribere(sys.argv[1] + '/fons.ppm', lat, alt, pix)
