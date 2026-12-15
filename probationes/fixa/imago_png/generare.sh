#!/bin/bash
# generare.sh - fixa PNG pro probatio_imago_png_lector (imago T4)
#
# (1) fontes.py PNG manu scribit (omne genus x profunditas x tRNS,
#     et formae hostiles h_*).
# (2) magick duo per libpng scribit ex fonte eodem (m_rgba8 PNG32,
#     m_p8 PNG8): encoder realis, filtra adaptiva, Huffman dynamicus.
# (3) ORACULUM: magick quamque imaginem decodificabilem decodificat;
#     aureum = octetus ALTUS decodificationis XVI bitorum (-depth 16
#     RGBA:). magick ad VIII bitos ROTUNDAT (mensuratum 2026-12-01:
#     0x01FF -> 2, 0xFE00 -> 253); regula spec III (octetus altus)
#     vincit. Pro fontibus VIII bitorum et infra octetus altus valorem
#     ipsum dat (v * 257). -endian MSB NECESSARIUM: RGBA: XVI bitorum
#     per defectum minimo-endianum est (octetus humilis primum).
#
# Fixa congelata sunt: probationes sine magick currunt. magick
# 7.1.1-38 Q16-HDRI; Python zlib (scriptor solus, non oraculum).
set -eu
DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"
rm -f ./*.png ./*.rgba
python3 -I fontes.py "$DIR"
magick -size 13x7 -depth 8 RGBA:_fons.rgba -strip \
    -define png:exclude-chunks=date,time PNG32:m_rgba8.png
magick -size 13x7 -depth 8 RGBA:_fons.rgba -strip -alpha off \
    -define png:exclude-chunks=date,time PNG8:m_p8.png
# Adam7 per libpng (T5)
magick -size 13x7 -depth 8 RGBA:_fons.rgba -strip -interlace PNG \
    -define png:exclude-chunks=date,time PNG32:m_rgba8_i.png
magick -size 13x7 -depth 8 RGBA:_fons.rgba -strip -alpha off \
    -interlace PNG -define png:exclude-chunks=date,time PNG8:m_p8_i.png
rm -f _fons.rgba
# aurea: fixa plana et minimae Adam7 (a*); gemini *_i aureum non
# habent - infra probatur magick eos ut geminum planum decodificare
for f in g*.png rgb*.png p*.png ga*.png m_*.png a*.png; do
    case "$f" in *_i.png) continue ;; esac
    magick "$f" -depth 16 -endian MSB RGBA:- | python3 -I -c '
import sys
d = sys.stdin.buffer.read()
sys.stdout.buffer.write(d[0::2])' > "${f%.png}.rgba"
done
for f in ./*_i.png; do
    magick "$f" -depth 16 -endian MSB RGBA:- | python3 -I -c '
import sys
d = sys.stdin.buffer.read()
sys.stdout.buffer.write(d[0::2])' | cmp -s - "${f%_i.png}.rgba" \
        || { echo "ORACULUM DISCREPAT: $f contra ${f%_i.png}.rgba"; exit 1; }
done
ls -l ./*.png ./*.rgba | awk '{s += $5} END {print "octeti fixorum:", s}'
