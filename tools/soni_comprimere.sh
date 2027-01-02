#!/bin/bash
# tools/soni_comprimere.sh - soni communes ludorum: FONS.qoa iuxta
# FONS.wav (include/sonus_plagula.h: ludi QOA legunt). Originalia WAV
# LEGUNTUR TANTUM.
#
# Ex quoque: pars quam sonus_ambiens legit (circulus XLV s, vox CXX s;
# SONUS_CIRCULI_MAXIMA, SONUS_VOCUM_MAXIMA), mono, 48000, apex 0.9
# (sonus_ambiens ipse aequat: vis in ludo eadem manet). EXCEPTIO
# nox_hiemis: tam tacita est ut amplificatio ludi limitem attingat; apice
# levata XV dB fortius sonaret. Vis igitur sua servatur.
#
# Usus: ./tools/soni_comprimere.sh [-omnes] [TITULUS ...]
#   sine -omnes solum quae absunt aut WAV vetustiores sunt.
# Post mutationem: mensura et sigillum impressa in bibliotheca_rerum.stml.
# Exitus: 0 bene | 1 conversio fracta | 2 apparatus deest
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

OMNES=0
[ "${1:-}" = "-omnes" ] && { OMNES=1; shift; }

if [ -z "${RHUBARB_ASSETS:-}" ]; then
    PRIMA="$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")"
    for d in ../rhubarb-assets "$PRIMA/../rhubarb-assets"; do
        [ -d "$d" ] && RHUBARB_ASSETS="$(cd "$d" && pwd)" && break
    done
fi
DIR="${RHUBARB_ASSETS:-}/assets__communia/soni"
[ -d "$DIR" ] || { echo "soni_comprimere: $DIR deest" >&2; exit 2; }
QOA=bin/qoa; [ -x bin/qoa.exe ] && QOA=bin/qoa.exe
[ -x "$QOA" ] || { echo "soni_comprimere: bin/qoa deest" >&2; exit 2; }

[ $# -gt 0 ] || set -- $(cd "$DIR" && ls *.wav | sed 's/\.wav$//')
FRACTA=0
for T in "$@"; do
    W="$DIR/$T.wav"; Q="$DIR/$T.qoa"
    [ -f "$W" ] || { echo "soni_comprimere: $W deest" >&2; FRACTA=1; continue; }
    [ "$OMNES" = 0 ] && [ -f "$Q" ] && [ ! "$W" -nt "$Q" ] && continue
    case "$T" in
        avis|bubo|bubo_magnus|corvus|ovis|turdus) S=120 ;;
        *) S=45 ;;
    esac
    APEX=(-apex 0.9); [ "$T" = nox_hiemis ] && APEX=()
    # prius iuxta, deinde mv: copia dimidia numquam legitur
    if "$QOA" "$W" "$Q.novum.qoa" -secundae "$S" -mono -frequentia 48000 \
            ${APEX[@]+"${APEX[@]}"} > /dev/null && mv -f "$Q.novum.qoa" "$Q"; then
        echo "$T.qoa mensura=$(wc -c < "$Q" | tr -d ' ') sigillum=$(shasum -a 256 "$Q" 2>/dev/null | cut -d' ' -f1)"
    else
        rm -f "$Q.novum.qoa"; echo "soni_comprimere: $T fracta" >&2; FRACTA=1
    fi
done
exit $FRACTA
