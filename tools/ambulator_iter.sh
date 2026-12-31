#!/bin/bash
# tools/ambulator_iter.sh - ITER PER LUDUM: ambulator verus, occultus et
# mutus, luditur ut ab homine; index brevis BENE / FRACTA et imagines.
# Curratur antequam structura ludenda homini datur.
#
# Usus: ./tools/ambulator_iter.sh [-binarium VIA] [-fructus DIR]
#                                 [ITER...] [-- OPTIO...]
#         ./tools/ambulator_iter.sh -scaenae [-binarium VIA] [-fructus DIR]
#                                 [TITULUS...] [-- OPTIO...]
#   ITER       insula (cum reditu post initium novum), oppidum.
#              Sine ITER: omnia
#   -scaenae   scaenae certae ex tools/itineraria/scaenae.txt passu fixo
#              (sine titulo: omnes); actus eosdem quoque cursu reddunt
#   -binarium  ambulator probandus (ordinarius bin/ambulator)
#   -fructus   quo imagines, effusiones, servata eant (ordinarium
#              build/ambulator_iter/TEMPUS; iam exsistens recusatur)
#   -- OPTIO   ambulatori additae, post ordinarias (e.g. -- -lumen 0)
#
# ITER NOVUM: plagula tools/itineraria/NOMEN.iter (lingua: caput
# include/itinerarium.h) et linea in 'optiones_dare' infra. Statio nova
# in iter quod iam est: solum lineae in plagula eius.
#
# Servata hominis numquam tanguntur: servatum novum in -fructus. Mundus
# ex rhubarb-assets legitur ($RHUBARB_ASSETS, aut iuxta arborem).
#
# Dux Anglicus: docs/robot-tour.md
#
# Exitus: 0 omnia bene | 1 statio fracta | 2 usus aut ambulator non
#         currit
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

usum_imprimere () {
    sed -n '/^# Usus:/,/^# Exitus:/p' tools/ambulator_iter.sh \
        | sed '$d; s/^# \{0,1\}//' >&2
    exit 2
}

E=
case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) E=.exe ;; esac
BINARIUM="bin/ambulator$E"
FRUCTUS="build/ambulator_iter/$(date +%m%d-%H%M%S)"
ITINERA=()
ADDITAE=()
SCAENAE=0
while [ $# -gt 0 ]; do
    case "$1" in
        -scaenae)  SCAENAE=1; shift ;;
        -binarium) BINARIUM="${2:?}"; shift 2 ;;
        -fructus)  FRUCTUS="${2:?}"; shift 2 ;;
        --)        shift; ADDITAE=("$@"); break ;;
        -*)        usum_imprimere ;;
        *)         ITINERA+=("$1"); shift ;;
    esac
done
[ ${#ITINERA[@]} -gt 0 ] || [ "$SCAENAE" -eq 1 ] || ITINERA=(insula oppidum)
[ -x "$BINARIUM" ] || { echo "ambulator_iter: $BINARIUM deest" >&2; exit 2; }
[ -e "$FRUCTUS" ] && { echo "ambulator_iter: $FRUCTUS iam est" >&2; exit 2; }

# bibliotheca rerum: ambitus, iuxta hanc arborem, iuxta arborem primam
if [ -z "${RHUBARB_ASSETS:-}" ]; then
    PRIMA="$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")"
    for d in ../rhubarb-assets "$PRIMA/../rhubarb-assets"; do
        [ -d "$d" ] && RHUBARB_ASSETS="$(cd "$d" && pwd)" && break
    done
fi
[ -d "${RHUBARB_ASSETS:-}" ] \
    || { echo "ambulator_iter: rhubarb-assets deest (RHUBARB_ASSETS)" >&2; exit 2; }
command -v cygpath > /dev/null 2>&1 && RHUBARB_ASSETS="$(cygpath -m "$RHUBARB_ASSETS")"

mkdir -p "$FRUCTUS" || exit 2

# $1 = iter; optiones propriae in OPTIONES, tempus summum in SECUNDAE
optiones_dare () {
    case "$1" in
        insula)  OPTIONES=(-electio 1 -mappa 1
                     -possessiones "$FRUCTUS/servata/possessiones.volumen")
                 SECUNDAE=420 ;;
        reditus) OPTIONES=(-electio 1 -mappa 1
                     -possessiones "$FRUCTUS/servata/possessiones.volumen")
                 SECUNDAE=200 ;;
        oppidum) OPTIONES=(-terrenum 7 -vestita -tofus 100 -oppidum 1
                     -hora 10 -initium-x -61 -initium-z -131 -gyrus 108)
                 SECUNDAE=240 ;;
        *) return 1 ;;
    esac
}

FRACTAE=0
# $1 = iter, $2 = plagula
iter_currere () {
    mkdir -p "$FRUCTUS/$1" "$FRUCTUS/servata"
    optiones_dare "$1" || { echo "ambulator_iter: iter '$1' ignotum" >&2; exit 2; }
    ludere "$1" "$2"
}

# $1 = titulus, $2 = plagula; optiones propriae in OPTIONES
ludere () {
    local d="$FRUCTUS/$1" exitus
    mkdir -p "$d"
    nice -n 10 "$BINARIUM" -occulta 1280x720 -sonus 0 -moderamen 0 \
        -editiones 0 -rogationes 0 -res "$RHUBARB_ASSETS" -acta "$d" \
        -secundae "$SECUNDAE" -ficta "@$2" "${OPTIONES[@]}" \
        ${ADDITAE[@]+"${ADDITAE[@]}"} \
        < /dev/null > "$d/effusio.txt" 2> "$d/errores.txt"
    exitus=$?
    grep -E '^itinerarium: (BENE|FRACTA|FINIS)' "$d/effusio.txt" \
        | tr -d '\r' | sed 's/^itinerarium: /  /'
    if ! grep -q '^itinerarium: FINIS' "$d/effusio.txt"; then
        echo "  FRACTA $1: ambulator ad finem non pervenit (exitus $exitus)"
        tail -3 "$d/errores.txt" | sed 's/^/      /'
        FRACTAE=1
    elif [ "$exitus" -ne 0 ]; then
        grep -q "^itinerarium: FRACTA" "$d/effusio.txt" || {
            echo "  FRACTA $1: stationes bonae, sed exitus $exitus:"
            grep "^ambulator: " "$d/errores.txt" | tail -2 | sed "s/^/      /"
        }
        FRACTAE=1
    fi
}

INITIUM=$SECONDS
if [ "$SCAENAE" -eq 1 ]; then
    SECUNDAE=240
    while IFS='|' read -r titulus optiones plagula quadra; do
        titulus="${titulus%% *}"
        case "$titulus" in ''|\#*) continue ;; esac
        if [ ${#ITINERA[@]} -gt 0 ]; then
            case " ${ITINERA[*]} " in *" $titulus "*) ;; *) continue ;; esac
        fi
        echo "$titulus:"
        read -r -a OPTIONES <<< "$optiones"
        read -r plagula <<< "$plagula"
        quadra="${quadra// /}"
        d="$FRUCTUS/$titulus"
        # finis: iter ipsum; -quadra tantum ne captura ultima finiat
        OPTIONES=(-passus 16 -machina -liber "${OPTIONES[@]}"
            -capturae "$quadra" -capturae-via "$d/quadrum"
            -quadra 30000 -signatura "$d/signatura.txt")
        ludere "$titulus" "tools/itineraria/$plagula"
    done < <(tr -d '\r' < tools/itineraria/scaenae.txt)
    ITINERA=()
fi
for i in ${ITINERA[@]+"${ITINERA[@]}"}; do
    [ -f "tools/itineraria/$i.iter" ] \
        || { echo "ambulator_iter: tools/itineraria/$i.iter deest" >&2; exit 2; }
    echo "$i:"
    iter_currere "$i" "tools/itineraria/$i.iter"
    [ "$i" = insula ] || continue
    # ludus iterum: valores notati in plagulam reditus
    echo "reditus:"
    MUTATIO="$(tr -d '\r' < "$FRUCTUS/insula/effusio.txt" \
        | sed -n 's/^itinerarium: VALOR  \([a-z_]*\) \(.*\)$/s|\\$\1$|\2|/p')"
    sed "$MUTATIO" tools/itineraria/reditus.iter > "$FRUCTUS/reditus.iter"
    iter_currere reditus "$FRUCTUS/reditus.iter"
done

echo "imagines: $FRUCTUS  ($((SECONDS - INITIUM)) s)"
if [ "$FRACTAE" -eq 0 ]; then echo "ITER BENE"; else echo "ITER FRACTUM"; fi
exit "$FRACTAE"
