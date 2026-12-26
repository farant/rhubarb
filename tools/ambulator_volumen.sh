#!/bin/bash
# tools/ambulator_volumen.sh - volumen mundi ambulatoris NOVUM: quod
# tools/mundus_volumen.sh ex repositorio struit, deinde statuae et loci
# bibliothecae rerum (index bibliotheca_rerum.stml).
#
# VOLUMEN QUOD IAM EXISTIT NUMQUAM TANGITUR: loca manu facta et
# historia in eo solo vivunt. Struitur iuxta destinationem sub nomine
# proprio; nomen verum post omnia sana accipit, et solum si id adhuc
# abest.
#
# Usus: ./tools/ambulator_volumen.sh VIA [-radix BIBLIOTHECA]
# Exitus: 0 structum | 1 fractum | 2 usus, aut VIA iam existit
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

V="${1:-}"
[ -n "$V" ] || { echo "usus: ambulator_volumen.sh VIA [-radix DIR]" >&2; exit 2; }
shift
if [ -e "$V" ]; then
    echo "ambulator_volumen: $V iam existit - non tangitur; da viam novam" >&2
    exit 2
fi
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) E=.exe ;;
    *)                    E= ;;
esac

# res omnes sanae esse debent antequam volumen incipiat
./tools/bibliotheca_rerum.sh probare "$@" || {
    echo "ambulator_volumen: bibliotheca non sana, nihil structum" >&2
    exit 1; }

T="$V.nascens.$$"
purgare () { rm -f "$T" "$T.index" "$T-wal" "$T-shm" "$T-journal"; }
trap purgare EXIT
mkdir -p "$(dirname "$V")"
./tools/mundus_volumen.sh "$T" || exit 1

addere () {
    # $1 = genus in indice; cetera = vexilla instrumenti statuae
    local genus="$1" titulus g via
    shift
    ./tools/bibliotheca_rerum.sh enumerare ${RADIX[@]+"${RADIX[@]}"} -genus "$genus" \
        | tr -d '\r' > "$T.index" || return 1
    [ -s "$T.index" ] || return 1
    while IFS=$'\t' read -r titulus g via; do
        "bin/statuae$E" addere "$via" -volumen "$T" -titulus "$titulus" \
            "$@" < /dev/null || return 1
    done < "$T.index"
}
RADIX=("$@")
addere persona && addere locus -locus
r=$?
rm -f "$T.index"
[ "$r" -eq 0 ] || { echo "ambulator_volumen: statuae non additae" >&2; exit 1; }
[ ! -e "$T-wal" ] && [ ! -e "$T-journal" ] || {
    echo "ambulator_volumen: volumen non clausum" >&2; exit 1; }

# ln: atomicum, et nomen iam captum recusat
ln "$T" "$V" 2>/dev/null || {
    [ ! -e "$V" ] || { echo "ambulator_volumen: $V interim natum est" >&2; exit 2; }
    mv -n "$T" "$V" && [ ! -e "$T" ] || exit 1; }
echo "VOLUMEN AMBULATORIS: $V"
