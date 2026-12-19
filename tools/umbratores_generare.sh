#!/bin/bash
# tools/umbratores_generare.sh - umbratores scaenae GENERATI
#
# include/statua_pictrix_umbratores.h et
# lib/statua_pictrix_umbratores.c ex lib/umbratores/*.umbrator per
# tools/umbrator.c (aedilis struit; project-specs/umbrator-spec.md
# VI): structurae C truncorum, nomina introituum, larvae rerum et
# textus HLSL sex umbratorum scaenae.
#
# Usus: ./tools/umbratores_generare.sh            # scribit
#       ./tools/umbratores_generare.sh -probare   # recens? 0/1 (2 fractum)
#
# -probare EXACTA (cmp): plagulae commissae = effusio generatoris
# octetim (GENERATUM in linea prima - uncus pre-commit eas non format).
set -u
export LC_ALL=C
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"

CAPUT="include/statua_pictrix_umbratores.h"
CORPUS="lib/statua_pictrix_umbratores.c"
FONTES="lib/umbratores"
PROBARE=0
for arg in "$@"; do
    case "$arg" in
        -probare) PROBARE=1 ;;
        *) echo "usus: umbratores_generare.sh [-probare]" >&2
           exit 2 ;;
    esac
done

# UMBRATOR_BIN: binarium iam structum (Windows: bin/umbrator.exe, ubi
# aedilis struere.sh non currit)
BIN="${UMBRATOR_BIN:-}"
if [ -z "$BIN" ]; then
    if [ ! -x bin/aedilis ]; then
        echo "umbratores_generare: bin/aedilis abest - strue: ./tools/aedilis_struere.sh" >&2
        exit 2
    fi
    bin/aedilis tools/umbrator.c >/dev/null \
        || { echo "umbratores_generare: aedilis fracta" >&2; exit 2; }
    ./tools/provenientia_scribere.sh umbrator bin/umbrator >/dev/null \
        || { echo "umbratores_generare: provenientia fracta" >&2; exit 2; }
    sh build/aedilis/umbrator/struere.sh >/dev/null \
        || { echo "umbratores_generare: structura fracta" >&2; exit 2; }
    BIN="build/aedilis/umbrator/umbrator"
fi

generare () {
    # $1 = caput, $2 = corpus
    "$BIN" generare -caput "$1" -corpus "$2" \
        planus="$FONTES/planus.umbrator" \
        umbrosus="$FONTES/umbrosus.umbrator" \
        lucidus="$FONTES/lucidus.umbrator" \
        caelum="$FONTES/caelum.umbrator" \
        nebula="$FONTES/nebula.umbrator" \
        tonus="$FONTES/tonus.umbrator" >/dev/null
}

if [ "$PROBARE" = 1 ]; then
    TMP="$(mktemp -d)"
    trap 'rm -rf "$TMP"' EXIT
    generare "$TMP/statua_pictrix_umbratores.h" \
        "$TMP/statua_pictrix_umbratores.c" || exit 2
    if cmp -s "$TMP/statua_pictrix_umbratores.h" "$CAPUT" \
        && cmp -s "$TMP/statua_pictrix_umbratores.c" "$CORPUS"; then
        echo "umbratores_generare: $CAPUT, $CORPUS recentes"
        exit 0
    fi
    echo "umbratores_generare: $CAPUT aut $CORPUS RANCIDA (regenera: ./tools/umbratores_generare.sh)"
    exit 1
fi
# FABRICA_SCRIPTURA (bin/fabrica -plenus)
if [ -n "${FABRICA_SCRIPTURA:-}" ]; then
    CAPUT="$FABRICA_SCRIPTURA/$CAPUT"
    CORPUS="$FABRICA_SCRIPTURA/$CORPUS"
    mkdir -p "$(dirname "$CAPUT")" "$(dirname "$CORPUS")" || exit 2
fi
generare "$CAPUT" "$CORPUS" || exit 2
