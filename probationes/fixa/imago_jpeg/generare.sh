#!/bin/bash
# generare.sh - fixa JPEG pro probatio_imago_jpeg (imago T6..T9)
#
# fontes.py imagines fontes scribit (PPM/PGM); cjpeg eas per matricem
# spec V.1 comprimit; ORACULUM = djpeg -dct int (islow + upsampling
# 'fancy', praefinitum djpeg - mensuratum T1), scalis 1, 1/2, 1/4, 1/8.
# Recusationes: -arithmetic, -precision 12, CMYK per magick.
# Fontes PPM post usum delentur (fontes.py eos reddit).
#
# Fixa congelata: probationes sine cjpeg/djpeg currunt. libjpeg-turbo
# 3.0.3 (Homebrew), magick 7.1.1-38.
set -eu
DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"
rm -f ./*.jpg ./*.pnm ./*.ppm ./*.pgm
python3 -I fontes.py "$DIR"

c () { # c <exitus> <fons> [optiones cjpeg...]
    local ex="$1" fons="$2"; shift 2
    cjpeg "$@" -outfile "$ex.jpg" "$fons"
}

for f in gradus margines; do
    for s in 1x1 2x1 2x2 1x2; do
        for q in 50 95; do
            c "${f}_${s}_q${q}" "$f.ppm" -quality $q -sample $s
            c "${f}_${s}_q${q}_r1" "$f.ppm" -quality $q -sample $s \
                -restart 1
        done
        c "${f}_${s}_prog" "$f.ppm" -quality 75 -sample $s -progressive
    done
    # progressivus cum restitutione (T8): cursus EOB ad fines intervalli
    for s in 1x1 2x2; do
        c "${f}_${s}_prog_r1" "$f.ppm" -quality 75 -sample $s \
            -progressive -restart 1
    done
    c "${f}_gray_prog_r1" "$f.pgm" -quality 75 -progressive -restart 1
    for q in 50 95; do
        c "${f}_gray_q${q}" "$f.pgm" -quality $q
        c "${f}_gray_q${q}_r1" "$f.pgm" -quality $q -restart 1
    done
    c "${f}_gray_prog" "$f.pgm" -quality 75 -progressive
    c "${f}_1x1_opt" "$f.ppm" -quality 75 -sample 1x1 -optimize
    c "${f}_2x2_opt" "$f.ppm" -quality 75 -sample 2x2 -optimize
    c "${f}_sa" "$f.ppm" -quality 75 -sample 2x2 \
        -scans progressivus_sa.txt
    c "${f}_separatus" "$f.ppm" -quality 75 -sample 2x2 \
        -scans sequentialis_separatus.txt
    c "${f}_separatus_r7b" "$f.ppm" -quality 75 -sample 2x2 \
        -scans sequentialis_separatus.txt -restart 7B
done
# RGB sine YCbCr: Adobe APP14 transformatio 0, sine JFIF (T7)
c gradus_rgb gradus.ppm -quality 75 -rgb
for m in minima_1x1 minima_1x17 minima_17x1; do
    for s in 1x1 2x1 2x2 1x2; do
        c "${m}_${s}" "$m.ppm" -quality 75 -sample $s
    done
    c "${m}_gray" "$m.pgm" -quality 75
done
# factores subsampulationis III et IV, rationes I aut II (recensio
# imago): decodificator eos accipit, hic pinnati. cjpeg scansionem
# intertextam plus X quadrorum per MCU recusat (4x2,2x1,2x1).
for s in 2x1,2x1,2x1 4x1,2x1,2x1 2x2,1x1,2x2 1x2,1x2,1x2 3x1,3x1,3x1; do
    c "margines_f${s//,/_}" margines.ppm -quality 75 -sample "$s"
done
# segmenta mutata quae cjpeg non scribit (DQT redefinita, progressio
# inconstans): aurea tamen djpeg dat
python3 -I mutata.py "$DIR"

# recusationes (aureum nullum)
c recusatio_arithmeticus gradus.ppm -quality 75 -arithmetic
c recusatio_praecisio gradus.ppm -quality 75 -precision 12
magick gradus.ppm -colorspace CMYK -quality 75 recusatio_cmyk.jpg

# aurea: djpeg -dct int, scalae 1, 1/2, 1/4, 1/8 (PGM pro griseis)
for j in ./*.jpg; do
    n="${j%.jpg}"
    case "$n" in ./recusatio_*) continue ;; esac
    djpeg -dct int -pnm -outfile "$n.pnm" "$j"
    for k in 2 4 8; do
        djpeg -dct int -pnm -scale 1/$k -outfile "${n}_s$k.pnm" "$j"
    done
done
rm -f ./*.ppm ./*.pgm

# index segmentorum JPEG repositorii (oraculum Python)
python3 -I segmenta.py "$DIR/../../.." exaltation-of-the-cross.jpg \
    probationes/fixa/quadrans/assumptio.jpg \
    probationes/fixa/quadrans/christus_sculptus.jpg \
    vindex-screenshot.jpg > segmenta.tsv

# JPEG repositorii: SHA-256 octetorum pixelorum djpeg (RGB, sine capite
# PPM) - PPM ipsa ~27 MB essent (T7)
radix="$DIR/../../.."
for via in exaltation-of-the-cross.jpg probationes/fixa/quadrans/assumptio.jpg \
        probationes/fixa/quadrans/christus_sculptus.jpg \
        vindex-screenshot.jpg; do
    djpeg -dct int -ppm "$radix/$via" | python3 -I -c '
import hashlib, sys
d = sys.stdin.buffer.read()
# caput P6: quattuor signa (P6, latitudo, altitudo, 255) spatiis separata
i, n = 0, 0
while n < 4:
    while d[i] in b" \t\r\n": i += 1
    while d[i] not in b" \t\r\n": i += 1
    n += 1
w, h = (int(x) for x in d[:i].split()[1:3])
print("%s\t%d\t%d\t%s" % (sys.argv[1], w, h, hashlib.sha256(d[i + 1:]).hexdigest()))' "$via"
done > reposita.tsv
ls -l ./*.jpg ./*.pnm | awk '{s += $5} END {print "octeti fixorum:", s}'
