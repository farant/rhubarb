#!/bin/bash
# tools/runae_linea_generare.sh - lib/runae_linea_tabulae.c GENERATA ex
# probationes/fixa/unicode/15.1.0/LineBreakEx.txt
#
# Usus: ./tools/runae_linea_generare.sh            # scribit
#       ./tools/runae_linea_generare.sh -probare   # recens? 0/1
set -u
export LC_ALL=C
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
DATA="probationes/fixa/unicode/15.1.0/LineBreakEx.txt"
EXITUS="lib/runae_linea_tabulae.c"
source tools/vexilla.sh
mkdir -p build
vexilla_radices "" || exit 2
# extra arborem: fabrica vestigium non declaratum recusat
AREA="$(mktemp -d)" || exit 2
trap 'rm -rf "$AREA"' EXIT
clang "${VEXILLA_C89[@]}" "${RADICES_C89[@]}" tools/runae_linea_generare.c \
    -o "$AREA/generator" || exit 2
if [ "${1:-}" = "-probare" ]; then
    TMP="$AREA/tabula.c"
    "$AREA/generator" "$DATA" "$TMP" || exit 2
    cmp -s "$TMP" "$EXITUS" && { echo "$EXITUS recens"; exit 0; }
    echo "$EXITUS RANCIDA (./tools/runae_linea_generare.sh)"
    exit 1
fi
# FABRICA_SCRIPTURA (bin/fabrica -plenus)
if [ -n "${FABRICA_SCRIPTURA:-}" ]; then
    EXITUS="$FABRICA_SCRIPTURA/$EXITUS"
    mkdir -p "$(dirname "$EXITUS")" || exit 2
fi
"$AREA/generator" "$DATA" "$EXITUS" && echo "$EXITUS scripta"
