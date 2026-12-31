#!/bin/bash
# oppidum_domus_probare.sh - domus oppidi in ludo VERO pinguntur?
#
# Usus: tools/oppidum_domus_probare.sh [AMBULATOR [IMAGINES]]
#
# Tempore vero currit (-secundae, non -passus): ibi lapides scripti,
# castra, aves et filii vivunt quos cursus fixus exstinguit. Fenestra
# occulta, sine sono, possessiones propriae: novae, dein servatae.
# Fallit si ullum quadrum in conspectu oppidi domos non pingit.
#
# RHUBARB_ASSETS aut MUNDUS (via voluminis) requiritur.
set -u
EXE="${1:-./bin/ambulator}"
DIR="${2:-build/domus_probatio}"
MUNDUS="${MUNDUS:-$RHUBARB_ASSETS/assets__ambulator/volumina/mundus.volumen}"
SECUNDAE="${SECUNDAE:-8}"
mkdir -p "$DIR"
# possessiones huius cursus propriae: nihil prius legitur
POSS="${DIR:?}/possessiones_$$.volumen"
vitia=0
cursus=0
currere() { # titulus semen x z gyrus
    local n=$1 log="$DIR/$1.txt" linea rc
    cursus=$((cursus + 1))
    : > "$DIR/$n.png"
    cp "$MUNDUS" "$DIR/m.volumen" || exit 1
    "$EXE" -volumen "$DIR/m.volumen" -possessiones "$POSS" \
        -occulta 1280x720 -terrenum 7 -vestita -tofus 100 -oppidum "$2" \
        -sonus 0 -moderamen 0 -hora 10 -initium-x "$3" -initium-z "$4" \
        -gyrus "$5" -secundae "$SECUNDAE" -imago "$DIR/$n.png" \
        > "$log" 2>&1
    rc=$?
    linea=$(grep -a "domus: trianguli picti" "$log" | tail -1)
    if [ $rc -eq 0 ] && [ -s "$DIR/$n.png" ] && printf '%s' "$linea" \
        | grep -Eq 'picti [1-9][0-9]* in .*sine domibus 0 ex [1-9]'
    then
        echo "BENE   $n: ${linea#ambulator: }"
    else
        echo "FRACTA $n: rc=$rc ${linea:-nulla linea domorum}"
        vitia=$((vitia + 1))
    fi
}
currere novus 1 -61 -131 108
currere servatus 1 -61 -131 108
currere in_via 1 -24 -136 285
currere longe 1 12 14 0
currere oppidum_iii 3 -61 -131 108
echo "oppidum_domus: $cursus cursus, $vitia vitia"
[ $vitia -eq 0 ]
