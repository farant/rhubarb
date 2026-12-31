#!/bin/bash
# tools/ambulatio_conferre.sh - iter idem in duobus ambulatoribus:
# haesitationes comparantur, non medium (commentarius.h)
#
# Machina volans super insulam eandem it (semen, hora, aura fixa: terra
# nova semper advenit, et nihil viam obstruit, ut ambulanti rupes), tempore
# VERO, sine fenestra visa, sine sono, sine moderamine. Cursus alternant
# (prior, nova, prior, nova ...), ne onus machinae uni soli noceat.
#
# Usus: ./tools/ambulatio_conferre.sh PRIOR NOVA [optiones] [-- optiones
#           ambulatoris additae]
#   PRIOR, NOVA    binaria ambulatoris
#   -paria N       quot paria (ordinarie II)
#   -secundae N    longitudo cuiusque cursus (ordinarie XL)
#   -semen N       terra (ordinarie VII)
#   -limes P       exitus I si haesitationes supra XXV ms per minutum
#                  plus quam P centesimis (et saltem III) creverunt
#
# Tempora metitur: per ./tools/ordo.sh vocandum, ne alii simul currant.
#
# Exitus: 0 bene, 1 nova peior quam limes, 2 usus aut cursus fractus
set -u
export LC_ALL=C
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

usus () {
    echo "usus: ambulatio_conferre.sh PRIOR NOVA [-paria N]" \
        "[-secundae N] [-semen N] [-limes P] [-- OPTIONES]" >&2
    exit 2
}

[ $# -ge 2 ] || usus
PRIOR="$1"
NOVA="$2"
shift 2
PARIA=2
SECUNDAE=40
SEMEN=7
LIMES=""
while [ $# -gt 0 ]; do
    case "$1" in
        --) shift; break ;;
        -paria|-secundae|-semen|-limes)
            [ $# -ge 2 ] || usus
            case "$2" in ''|*[!0-9]*) usus ;; esac
            case "$1" in
                -paria) PARIA="$2" ;;
                -secundae) SECUNDAE="$2" ;;
                -semen) SEMEN="$2" ;;
                -limes) LIMES="$2" ;;
            esac
            shift 2 ;;
        *) usus ;;
    esac
done
[ "$PARIA" -ge 1 ] && [ "$SECUNDAE" -ge 5 ] || usus
LECTOR="bin/commentarius"
[ -x "$LECTOR" ] || LECTOR="bin/commentarius.exe"
for b in "$PRIOR" "$NOVA" "$LECTOR"; do
    [ -x "$b" ] || { echo "ambulatio_conferre: $b deest" >&2; exit 2; }
done

SEDES="build/ambulatio_conferre"
mkdir -p "$SEDES" || exit 2
SEDES="$(mktemp -d "$SEDES/cursus-XXXXXX")" || exit 2

# recta volat, semel vertitur, iterum recta
ITER="0 0 0 0 1 20;0.6 0 0 0 1 4;0 0 0 0 1 600"

currere () {
    # $1 = binarium, $2 = directorium
    mkdir -p "$SEDES/$2" || return 1
    "$1" -terrenum "$SEMEN" -orbis 256 -vestita -liber -aliger 1 \
        -initium-x 0 -initium-z 0 -aura 0 -hora 11 -dies 0 \
        -occulta 1920x1080 -secundae "$SECUNDAE" -ficta "$ITER" \
        -moderamen 0 -sonus 0 -rogationes 0 \
        -commentarius "$SEDES/$2" "${@:3}" > "$SEDES/$2.acta" 2>&1
    local rc=$?
    PLAGULA="$(ls "$SEDES/$2"/commentarius-*.txt 2>/dev/null | tail -1)"
    if [ $rc -ne 0 ] || [ -z "$PLAGULA" ]; then
        echo "ambulatio_conferre: cursus $2 fractus (rc=$rc):" \
            "$SEDES/$2.acta" >&2
        return 1
    fi
}

PLAGULAE=()
for n in $(seq 1 "$PARIA"); do
    currere "$PRIOR" "prior-$n" "$@" || exit 2
    PLAGULAE+=("$PLAGULA")
    currere "$NOVA" "nova-$n" "$@" || exit 2
    PLAGULAE+=("$PLAGULA")
    echo "par $n ex $PARIA factum" >&2
done
"$LECTOR" conferre "${PLAGULAE[@]}" ${LIMES:+-limes "$LIMES"}
RC=$?
[ "$RC" = 1 ] && RC=2
[ "$RC" = 3 ] && RC=1
echo
echo "plagulae: $SEDES"
exit $RC
