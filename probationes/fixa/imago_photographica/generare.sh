#!/bin/bash

# generare.sh - fixa imago_photographica (T6)
#
# fons.jpg: 400 x 300, baseline 4:2:0, qualitas 85, ex fontes.py per
# cjpeg (libjpeg-turbo Homebrew). Probatio APP1 Exif (orientationes,
# dimensiones), APP2 ICC (P3, sRGB, malum) ipsa inserit: fixa signi
# tantum. Plana magna (24 MP, 48 MP) et PNG sine damno in probatione
# scribuntur. Fixum congelatum: probatio sine cjpeg currit.
#
# iphone_safari_6.jpg (T9): photographia VERA (IMG_2316, iPhone 15 Pro
# Max per Safari, 5712 x 4284, orientatio VI, Display P3), Franus
# 2026-12-03 permisit. Non generatur: originale (cum GPS) numquam in
# arbore. IFD GPS IN LOCO nullatum per gps_delere.py (longitudo et
# offset intacta, pixela eadem):
#   python3 -I gps_delere.py <originale.jpg> iphone_safari_6.jpg
# probatio_imago_photographica 'via vera' valores nullos ipsa probat.
#
# Usus: ./probationes/fixa/imago_photographica/generare.sh

set -eu
DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TEMP="$(mktemp -d)"
trap 'rm -rf "$TEMP"' EXIT
python3 -I "$DIR/fontes.py" "$TEMP"
cjpeg -quality 85 -sample 2x2 -outfile "$DIR/fons.jpg" "$TEMP/fons.ppm"
echo "scriptum: $DIR/fons.jpg ($(wc -c < "$DIR/fons.jpg") octeti)"
