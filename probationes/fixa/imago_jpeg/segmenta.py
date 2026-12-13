"""segmenta.py - index segmentorum APPn/COM JPEG repositorii (oraculum
independens a codice nostro) -> segmenta.tsv

Ambulat signa usque ad EOI, data entropiae transiliens (FF 00 et RSTn
intra scansionem). Columnae: via, genus (octetus secundus signi,
decimalis), positus (onus post campum longitudinis), longitudo onus.

Usus: python3 -I segmenta.py <radix repositorii> <via.jpg>... > tsv
"""
import struct
import sys


def segmenta(d):
    ex = []
    i = 2
    while i + 1 < len(d):
        if d[i] != 0xFF:
            i += 1                      # octeti errantes
            continue
        while i + 1 < len(d) and d[i + 1] == 0xFF:
            i += 1                      # impletio
        m = d[i + 1]
        if m == 0xD9:
            break
        if 0xD0 <= m <= 0xD7 or m in (0xD8, 0x01):
            i += 2
            continue
        longitudo = struct.unpack('>H', d[i + 2:i + 4])[0]
        if 0xE0 <= m <= 0xEF or m == 0xFE:
            ex.append((m, i + 4, longitudo - 2))
        i += 2 + longitudo
        if m == 0xDA:                   # data entropiae
            while i + 1 < len(d):
                if d[i] == 0xFF and d[i + 1] not in (0x00, 0xFF) and \
                        not 0xD0 <= d[i + 1] <= 0xD7:
                    break
                i += 1
    return ex


radix = sys.argv[1]
for via in sys.argv[2:]:
    d = open('%s/%s' % (radix, via), 'rb').read()
    for m, positus, longitudo in segmenta(d):
        print('%s\t%d\t%d\t%d' % (via, m, positus, longitudo))
