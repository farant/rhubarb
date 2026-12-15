#!/bin/bash
# tools/imago_photographica_fumus.sh - fumus bin/imago_photographica
# (imago-photographica-plan T8, spec D14): fixum T6 (400 x 300) cum
# APP1 Exif inserto (orientatio VI, captio, GPS FICTUM) in area
# temporaria; recordum, exemplaria, -imago, recusationes. Coordinatae
# fictae numquam in exitu apparere debent (D6). Manu curritur post
# ./tools/imago_photographica_struere.sh.
#
# Usus: ./tools/imago_photographica_fumus.sh   Exitus: 0 bona, 1 fracta.
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
B=bin/imago_photographica
F=probationes/fixa/imago_photographica
T="$(mktemp -d "${TMPDIR:-/tmp}/imago_photographica_fumus.XXXXXX")"
trap 'rm -rf "$T"' EXIT
fracta=0
proba() {  # proba <descriptio> <exitus speratus> <mandatum...>
    local d="$1" sp="$2"; shift 2
    "$@" >"$T/out" 2>"$T/err"; local rc=$?
    # recordum pulchre scriptum (attributa per lineas): una linea
    tr '\n' ' ' < "$T/out" | tr -s ' ' > "$T/una"
    if [ "$rc" -ne "$sp" ]; then
        echo "FRACTA: $d (exitus $rc, speratus $sp)"; sed 's/^/    /' "$T/err"
        fracta=$((fracta + 1))
    fi
}
contine() {  # contine <descriptio> <plagula> <textus>
    grep -q -- "$3" "$2" || { echo "FRACTA: $1 ('$3' abest)"; fracta=$((fracta + 1)); }
}
[ -x "$B" ] || { echo "imago_photographica_fumus: $B abest (./tools/imago_photographica_struere.sh)"; exit 1; }

# fons.jpg + APP1 Exif (MM): Make, Model, Orientation VI, Exif IFD
# (DateTimeOriginal, SubSec, Offset), GPS IFD cum rationibus fictis
# 77/1 31/1 9173/100 N, 88/1 19/1 4637/100 W
python3 -I - "$F/fons.jpg" "$T/sexta.jpg" <<'PY'
import struct, sys
fons, exitus = sys.argv[1], sys.argv[2]
data = open(fons, 'rb').read()
assert data[:2] == b'\xff\xd8'
def asc(s): return s.encode() + b'\0'
def rat(*p): return b''.join(struct.pack('>II', a, b) for a, b in p)
def ifd(intr, basis):
    n = len(intr); magn = 2 + 12 * n + 4
    caput = struct.pack('>H', n); extra = b''
    for tag, typ, num, val in sorted(intr):
        if len(val) <= 4:
            caput += struct.pack('>HHI', tag, typ, num) + val.ljust(4, b'\0')
        else:
            caput += struct.pack('>HHII', tag, typ, num, basis + magn + len(extra))
            extra += val + (b'\0' if len(val) % 2 else b'')
    return caput + b'\0\0\0\0' + extra
def ifd0(exif_off, gps_off):
    return ifd([(0x010F, 2, 6, asc('Fumus')), (0x0110, 2, 9, asc('Specimen')),
                (0x0112, 3, 1, struct.pack('>H', 6)),
                (0x8769, 4, 1, struct.pack('>I', exif_off)),
                (0x8825, 4, 1, struct.pack('>I', gps_off))], 8)
l0 = len(ifd0(0, 0))
exif = ifd([(0x9003, 2, 20, asc('2026:12:02 01:33:32')),
            (0x9011, 2, 7, asc('-05:00')), (0x9291, 2, 4, asc('281'))], 8 + l0)
gps = ifd([(0x0001, 2, 2, asc('N')), (0x0002, 5, 3, rat((77, 1), (31, 1), (9173, 100))),
           (0x0003, 2, 2, asc('W')), (0x0004, 5, 3, rat((88, 1), (19, 1), (4637, 100)))],
          8 + l0 + len(exif))
tiff = b'MM\0\x2a' + struct.pack('>I', 8) + ifd0(8 + l0, 8 + l0 + len(exif)) + exif + gps
app1 = b'Exif\0\0' + tiff
open(exitus, 'wb').write(data[:2] + b'\xff\xe1' + struct.pack('>H', len(app1) + 2) + app1 + data[2:])
PY
[ -s "$T/sexta.jpg" ] || { echo "imago_photographica_fumus: fixum non factum"; exit 1; }

# coordinatae fictae ut textus: rationes, decimales, gradus
COORD='9173\|91\.73\|4637\|46\.37\|77\.5\|88\.3\|77/1\|88/1'
nulla_coordinata() {  # nulla_coordinata <descriptio> <plagula>
    ! grep -q -- "$COORD" "$2" || { echo "FRACTA: $1 coordinatam fert"; fracta=$((fracta + 1)); }
}
# PNG: latitudo x altitudo ex IHDR; nec Exif nec rationes GPS intus
png_inspicere() {  # png_inspicere <via> -> "L x A" aut "MALUM"
    python3 -I - "$1" <<'PY'
import struct, sys
d = open(sys.argv[1], 'rb').read()
if d[:8] != b'\x89PNG\r\n\x1a\n' or d[12:16] != b'IHDR':
    print('MALUM'); sys.exit()
if b'Exif' in d or b'eXIf' in d or struct.pack('>II', 9173, 100) in d:
    print('LOCUS'); sys.exit()
l, a = struct.unpack('>II', d[16:24]); print('%d x %d' % (l, a))
PY
}

proba "sine argumentis usus" 2 "$B"
proba "vexillum ignotum usus" 2 "$B" "$T/sexta.jpg" -saltare
proba "duae viae usus" 2 "$B" "$T/sexta.jpg" "$T/sexta.jpg"
proba "-latera vacua usus" 2 "$B" "$T/sexta.jpg" -latera ""
proba "-latera non numerus usus" 2 "$B" "$T/sexta.jpg" -latera abc
proba "-latera V usus" 2 "$B" "$T/sexta.jpg" -latera 1,2,3,4,5
proba "-latera cauda usus" 2 "$B" "$T/sexta.jpg" -latera 256,
proba "-exire sine valore usus" 2 "$B" "$T/sexta.jpg" -exire
proba "plagula absens" 1 "$B" "$T/nulla.jpg"
contine "absens nominatur" "$T/err" "nulla.jpg"

printf 'non imago' > "$T/textus.jpg"
proba "non imago" 1 "$B" "$T/textus.jpg"
contine "nuntius non imaginis" "$T/err" "not a photo that can be read"
printf '\0\0\0\x18ftypheic\0\0\0\0mif1heic' > "$T/x.heic"
proba "HEIF nominatur" 1 "$B" "$T/x.heic"
contine "nuntius HEIF" "$T/err" "HEIF photos are not supported yet"
contine "recordum HEIF tamen" "$T/una" '<photographia friatio="'
python3 -I -c 'import sys; open(sys.argv[1], "wb").truncate(64 * 1048576 + 1)' "$T/magna.jpg"
proba "nimis octetorum" 1 "$B" "$T/magna.jpg"
contine "nuntius magnitudinis" "$T/err" "too large to accept"
contine "limes ante lectionem" "$T/err" "limes 67108864"

# via plena: recordum, exemplaria per friationem, -imago
mkdir "$T/ex"
proba "orientatio VI" 0 "$B" "$T/sexta.jpg" -latera 256,1600 -exire "$T/ex" -imago "$T/erecta.png"
cp "$T/una" "$T/recordum"; cp "$T/out" "$T/cruda"; cp "$T/err" "$T/err_prima"
contine "recordum" "$T/recordum" '<photographia friatio="'
contine "orientatio" "$T/recordum" '<orientatio valor="6" absens="non" mala="non"/>'
contine "captio" "$T/recordum" 'dies="2026-12-02" hora="01:33:32" millesimae="281" offset="-05:00" fons="exif"'
contine "instrumentum" "$T/recordum" 'fabricator="Fumus" exemplar="Specimen"'
contine "gps praesens" "$T/recordum" '<gps praesens="ita"/>'
contine "identitas" "$T/recordum" 'captionis="Fumus|Specimen|2026:12:02 01:33:32|281|-05:00"'
contine "exemplar 256 erectum" "$T/recordum" 'latus="256" latitudo="192" altitudo="256" forma="PNG"'
contine "exemplar 1600 erectum, non auctum" "$T/recordum" 'latus="1600" latitudo="300" altitudo="400" forma="PNG"'
nulla_coordinata "recordum" "$T/cruda"
nulla_coordinata "stderr" "$T/err_prima"
[ "$(png_inspicere "$T/erecta.png")" = "300 x 400" ] \
    || { echo "FRACTA: -imago non 300 x 400 erecta sine loco ($(png_inspicere "$T/erecta.png"))"; fracta=$((fracta + 1)); }
[ "$(ls "$T/ex" | wc -l | tr -d ' ')" = 2 ] || { echo "FRACTA: -exire non II exemplaria"; fracta=$((fracta + 1)); }
for p in "$T/ex"/*; do
    h="$(shasum -a 256 "$p" | cut -d' ' -f1)"
    [ "$(basename "$p")" = "$h.png" ] || { echo "FRACTA: $(basename "$p") non per friationem nominatum"; fracta=$((fracta + 1)); }
    contine "friatio exemplaris in recordo" "$T/recordum" "friatio=\"$h\"/>"
    case "$(png_inspicere "$p")" in
        "192 x 256"|"300 x 400") ;;
        *) echo "FRACTA: exemplar $(basename "$p"): $(png_inspicere "$p")"; fracta=$((fracta + 1)) ;;
    esac
done
cmp -s "$T/erecta.png" "$(grep -o 'latus="1600"[^>]*friatio="[0-9a-f]*"' "$T/recordum" | sed 's/.*friatio="\([0-9a-f]*\)"/\1/' | sed "s|^|$T/ex/|;s|$|.png|")" \
    || { echo "FRACTA: -imago non exemplar 1600"; fracta=$((fracta + 1)); }

# regeneratio octetim eadem (D9); sine -latera praefinita 256,1600
proba "iterum, praefinita" 0 "$B" "$T/sexta.jpg"
cmp -s "$T/out" "$T/cruda" || { echo "FRACTA: recordum iteratum differt"; fracta=$((fracta + 1)); }
proba "-latera 1600 exemplar unum" 0 "$B" "$T/sexta.jpg" -latera 1600
[ "$(grep -o '<exemplar ' "$T/una" | wc -l | tr -d ' ')" = 1 ] || { echo "FRACTA: -latera 1600 non exemplar unum"; fracta=$((fracta + 1)); }
proba "-exire directorium absens" 1 "$B" "$T/sexta.jpg" -exire "$T/nullum/ex"

if [ "$fracta" -eq 0 ]; then
    echo "imago_photographica_fumus: OMNIA BONA"
    exit 0
fi
echo "imago_photographica_fumus: $fracta FRACTA"
exit 1
