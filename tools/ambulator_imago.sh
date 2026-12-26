#!/bin/bash
# tools/ambulator_imago.sh - IMAGO UNA ambulatoris, CERTA et SINE
# FENESTRA: ambulator passu fixo (-passus) in fenestra occulta
# (-occulta) currit et quadrum unum in PNG scribit. Mandatum idem
# iterum actum imaginem eandem ad bytum dat (in eadem machina), et
# nihil in schirmo apparet.
#
# Usus:
#   ./tools/ambulator_imago.sh VIA.png [-magnitudo LxA] [-quadrum N]
#                              [-binarium VIA] [-volumen VIA]
#                              [OPTIONES AMBULATORIS...]
#
#   VIA.png      quo imago scribitur (directorium iam adsit; imago
#                iam exsistens superscribitur)
#   -magnitudo   pixela vera (ordinarie 1920x1080; LXIV .. 8192)
#   -quadrum N   quadrum captum (ordinarie CLXXX = fere III secundae
#                ludi passu XVI: terra structa, transitus longinquae
#                peractus)
#   -binarium    ambulator (ordinarius bin/ambulator)
#   -volumen     fons statuarum (ordinarie build/terrenum/mundus.volumen
#                si adest, alioquin build/mundus.volumen)
#   cetera       ambulatori traduntur ut scripta sunt: -terrenum 7
#                -initium-x 750 -initium-z -202 -gyrus 200 -hora 11
#                -aura 0 ... (linea 'visus' rogationis 'mandatum' hic
#                poni potest). -passus MS passum ordinarium XVI mutat.
#
# Exemplum:
#   ./tools/ambulator_imago.sh build/ambulator/castellum.png \
#       -terrenum 7 -vestita -initium-x 750 -initium-z -202 -hora 15
#
# Exitus: 0 imago scripta | 1 ambulator fractus aut imago deest |
#         2 usus
#
# Acta ambulatoris iuxta imaginem in VIA.png.acta.txt manent.
set -u
cd_radix="$(dirname "${BASH_SOURCE[0]}")/.."

usum_imprimere () {
    sed -n '/^# Usus:/,/^# Exitus:/p' "$cd_radix/tools/ambulator_imago.sh" \
        | sed '$d; s/^# \{0,1\}//' >&2
    exit 2
}

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) E=.exe ;;
    *)                    E= ;;
esac

[ $# -ge 1 ] || usum_imprimere
case "$1" in
    *.png) ;;
    *)     usum_imprimere ;;
esac
# via imaginis absoluta fit ANTE cd, ut ex quovis directorio valeat
case "$1" in
    /*|[A-Za-z]:*) IMAGO="$1" ;;
    *)             IMAGO="$(pwd)/$1" ;;
esac
shift
cd "$cd_radix" || exit 2

MAGNITUDO=1920x1080
QUADRUM=180
BINARIUM="bin/ambulator$E"
VOLUMEN=
CETERA=()
while [ $# -gt 0 ]; do
    case "$1" in
    -magnitudo) MAGNITUDO="${2:?}"; shift 2 ;;
    -quadrum)   QUADRUM="${2:?}"; shift 2 ;;
    -binarium)  BINARIUM="${2:?}"; shift 2 ;;
    -volumen)   VOLUMEN="${2:?}"; shift 2 ;;
    *)          CETERA+=("$1"); shift ;;
    esac
done
[ "$QUADRUM" -ge 1 ] 2> /dev/null || usum_imprimere
if [ -z "$VOLUMEN" ]; then
    VOLUMEN=build/mundus.volumen
    [ -f build/terrenum/mundus.volumen ] \
        && VOLUMEN=build/terrenum/mundus.volumen
fi
[ -x "$BINARIUM" ] || {
    echo "ambulator_imago: $BINARIUM deest" >&2; exit 1; }
[ -f "$VOLUMEN" ] || {
    echo "ambulator_imago: $VOLUMEN deest" >&2; exit 1; }
[ -d "$(dirname "$IMAGO")" ] || {
    echo "ambulator_imago: directorium imaginis deest" >&2; exit 1; }

BASIS="${IMAGO%.png}"
CAPTA="$(printf '%s_%06d.png' "$BASIS" "$QUADRUM")"
rm -f "$CAPTA"
# -passus ordinarius prior: optiones datae suum postea ponere possunt
"$BINARIUM" -passus 16 -volumen "$VOLUMEN" ${CETERA[@]+"${CETERA[@]}"} \
    -occulta "$MAGNITUDO" -capturae "$QUADRUM" -capturae-via "$BASIS" \
    > "$IMAGO.acta.txt" 2>&1
EXITUS=$?
if [ $EXITUS -ne 0 ] || [ ! -s "$CAPTA" ]; then
    echo "ambulator_imago: FRACTA (exitus $EXITUS; $IMAGO.acta.txt)" >&2
    tail -3 "$IMAGO.acta.txt" >&2
    exit 1
fi
mv -f "$CAPTA" "$IMAGO" || exit 1
echo "imago: $IMAGO ($MAGNITUDO, quadrum $QUADRUM)"
