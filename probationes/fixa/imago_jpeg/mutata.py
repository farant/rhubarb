"""mutata.py - fixa JPEG ex fixis cjpeg segmentis mutatis (recensio imago)

cjpeg haec non scribit; aurea tamen djpeg -dct int dat (generare.sh):
  gradus_1x1_prog_dqt   DQT tabulae 0 redefinita ante scansionem
                        secundam: libjpeg tabulam in scansione prima
                        componentis ligat (latch_quant_tables), ergo
                        pixela eadem ac gradus_1x1_prog
  gradus_sa_iterata     refinitio DC lucis (0: 0-0, 1, 0) bis missa:
                        libjpeg monet (Ah != Al prior) et decodificat;
                        refinitio DC idempotens est
  gradus_gray_prog_ah   scansio prima refinitio DC (Ah II, Al I) sine
                        scansione DC prima: libjpeg monet et
                        decodificat

Usus: python3 -I mutata.py <directorium>
"""
import struct
import sys


def segmenta(b):
    """(signum, initium, finis) omnium segmentorum; finis scansionis
    includit data entropiae usque ad signum proximum"""
    i = 2
    ex = []
    while i < len(b):
        if b[i] != 0xFF:
            i += 1
            continue
        m = b[i + 1]
        if m == 0xFF:
            i += 1
            continue
        if m == 0xD9:
            ex.append((m, i, i + 2))
            break
        n = struct.unpack(">H", b[i + 2:i + 4])[0]
        finis = i + 2 + n
        if m == 0xDA:
            while finis + 1 < len(b) and not (
                    b[finis] == 0xFF and b[finis + 1] != 0x00
                    and not 0xD0 <= b[finis + 1] <= 0xD7):
                finis += 1
        ex.append((m, i, finis))
        i = finis
    return ex


def scansiones(b):
    return [s for s in segmenta(b) if s[0] == 0xDA]


def dqt_redefinita(b):
    sos = scansiones(b)[1]
    tabula = bytes([0x00]) + bytes(range(1, 65))
    dqt = bytes([0xFF, 0xDB]) + struct.pack(">H", len(tabula) + 2) + tabula
    return b[:sos[1]] + dqt + b[sos[1]:]


def refinitio_iterata(b):
    # scansio quarta: 0: 0-0, 1, 0 (caput 01 01 00 00 00 10)
    sos = scansiones(b)[3]
    assert b[sos[1] + 4:sos[1] + 10] == bytes([1, 1, 0, 0, 0, 0x10])
    return b[:sos[2]] + b[sos[1]:sos[2]] + b[sos[2]:]


def refinitio_prima(b):
    sos = scansiones(b)[0]
    n = struct.unpack(">H", b[sos[1] + 2:sos[1] + 4])[0]
    caput = bytearray(b[sos[1]:sos[1] + 2 + n])
    # Ss 0, Se 0, Ah 0, Al I (DC primum)
    assert caput[-3:] == bytes([0, 0, 1])
    caput[-1] = 0x21
    return b[:sos[1]] + bytes(caput) + b[sos[1] + 2 + n:]


def principale(radix):
    def legere(t):
        with open("%s/%s.jpg" % (radix, t), "rb") as f:
            return f.read()

    def scribere(t, d):
        with open("%s/%s.jpg" % (radix, t), "wb") as f:
            f.write(d)

    scribere("gradus_1x1_prog_dqt", dqt_redefinita(legere("gradus_1x1_prog")))
    scribere("gradus_sa_iterata", refinitio_iterata(legere("gradus_sa")))
    scribere("gradus_gray_prog_ah", refinitio_prima(legere("gradus_gray_prog")))


if __name__ == "__main__":
    principale(sys.argv[1])
