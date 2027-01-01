#!/bin/bash
# tools/ambulator_loca.sh - quo tempus quadri in locis ludi eat:
# ambulans, currens, volans, in oppido, nocte. Cursus occulti tempore
# VERO in insula nova; quisque commentarium suum relinquit.
#
# Usus: ./tools/ordo.sh -mensura ./tools/ambulator_loca.sh [-binarium VIA]
#           [-fructus DIR] [-secundae N] [LOCUS...] [-- OPTIONES]
#   LOCUS  ambulat currit volat oppidum nox oppidum-nox (ordinarie omnia)
#
# Exitus: 0 bene, 1 cursus fractus, 2 usus
set -u
export LC_ALL=C
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

BINARIUM=bin/ambulator
[ -x "$BINARIUM" ] || BINARIUM=bin/ambulator.exe
LECTOR=bin/commentarius
[ -x "$LECTOR" ] || LECTOR=bin/commentarius.exe
FRUCTUS=build/ambulator_loca
SECUNDAE=30
LOCA=()
while [ $# -gt 0 ]; do
    case "$1" in
        --) shift; break ;;
        -binarium) BINARIUM="$2"; shift 2 ;;
        -fructus)  FRUCTUS="$2"; shift 2 ;;
        -secundae) SECUNDAE="$2"; shift 2 ;;
        -*) sed -n 2,11p "$0" >&2; exit 2 ;;
        *) LOCA+=("$1"); shift ;;
    esac
done
[ ${#LOCA[@]} -gt 0 ] || LOCA=(ambulat currit volat oppidum nox oppidum-nox)

if [ -z "${RHUBARB_ASSETS:-}" ]; then
    PRIMA="$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")"
    for d in ../rhubarb-assets "$PRIMA/../rhubarb-assets" "$HOME/rhubarb-assets"; do
        [ -d "$d" ] && RHUBARB_ASSETS="$(cd "$d" && pwd)" && break
    done
fi
[ -d "${RHUBARB_ASSETS:-}" ] \
    || { echo "ambulator_loca: rhubarb-assets deest" >&2; exit 2; }
command -v cygpath > /dev/null 2>&1 \
    && RHUBARB_ASSETS="$(cygpath -m "$RHUBARB_ASSETS")"

# -insula 1 sola locum initii suum ponit: mundus idem hic explicitus
MUNDUS="-terrenum 1 -orbis 512 -insula 1 -calor 50 -vestita"
MUNDUS="$MUNDUS -oppidum 2 -oppidi-sedes 1"
INSULA="$MUNDUS -initium-x 174 -initium-z 1735 -gyrus 60"
OPPIDUM="$MUNDUS -initium-x 222 -initium-z 1461 -gyrus 291"
# baculus ($1) et bulla cursus ($2): huc et illuc leniter, saepe saliens,
# ne saxum parvum viam claudat
via () {
    local k s=""
    for k in 1 2 3 4 5 6 7 8; do
        s="${s}0 $1 0.03 0 $2 2;0 $1 0.03 0 ${2%0}1 0.3;"
        s="${s}0 $1 -0.03 0 $2 2;0 $1 -0.03 0 ${2%0}1 0.3;"
    done
    echo "${s}0 $1 0 0 $2 600"
}

FRACTA=0
for l in "${LOCA[@]}"; do
    case "$l" in
        ambulat)     O="-hora 11 $INSULA"; M="$(via 0.6 0)" ;;
        currit)      O="-hora 11 $INSULA"; M="$(via 1 80)" ;;
        volat)       O="-hora 11 -aliger 1 $INSULA"
                     M="0 0 0 0 1 20;0.6 0 0 0 1 4;0 0 0 0 1 600" ;;
        oppidum)     O="-hora 11 $OPPIDUM"; M="0 0.6 0.2 0 0 600" ;;
        nox)         O="-hora 22 $INSULA"; M="$(via 1 80)" ;;
        oppidum-nox) O="-hora 21 $OPPIDUM"; M="0 0.6 0.2 0 0 600" ;;
        *) echo "ambulator_loca: locus '$l' ignotus" >&2; exit 2 ;;
    esac
    d="$FRUCTUS/$l"
    rm -rf "$d"
    mkdir -p "$d" || exit 2
    "$BINARIUM" -machina -liber -electio 0 -dies 0 -aura 0 \
        -occulta 1920x1080 -sonus 0 -moderamen 0 -rogationes 0 \
        -editiones 0 -possessiones "$d/possessiones.volumen" \
        -res "$RHUBARB_ASSETS" -secundae "$SECUNDAE" $O -ficta "$M" \
        -commentarius "$d" -imago "$d/finis.png" "$@" \
        < /dev/null > "$d/effusio.txt" 2> "$d/errores.txt"
    rc=$?
    p="$(ls "$d"/commentarius-*.txt 2>/dev/null | tail -1)"
    echo "== $l (exitus $rc)"
    if [ $rc -ne 0 ] || [ -z "$p" ]; then
        tail -3 "$d/errores.txt"
        FRACTA=1
        continue
    fi
    grep -E 'quadrum medium|memoria' "$d/effusio.txt"
    "$LECTOR" index "$p" | tee "$d/causae.txt"
done
exit $FRACTA
