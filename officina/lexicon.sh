#!/bin/bash

# officina/lexicon.sh - lexicon systematis POSIX quod officina in
# hospite adhibet, in stdout (officina M6 I.4)
#
# Textus communis silva/fontes/systema_posix.h cum supplemento
# hospitis compositus - idem quem cursor, fusor et interpretare
# onerant. officina/auspex_posix.sh eum in Linux certificat.
#
# Usage:
#   ./officina/lexicon.sh                  # ex radice repositorii
#   ./officina/lexicon.sh -hospes linux    # lexicon hospitis alterius
#
# Exitus: 0 bene | 2 usus, plagula absens aut compositio recusata

set -u

OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
BUILD_DIR="$OFF_DIR/build"

mkdir -p "$BUILD_DIR"

# vexilla: tools/vexilla.sh (una sedes; LVII copiae olim, 2026-09-02)
source "$RADIX_DIR/tools/vexilla.sh"
# hospes: HOSPES_MATHEMATICA (-lm extra macOS; machinula sin, sqrt,
# pow... vocat - in Linux libm seorsum stat; in macOS vacuum)
source "$RADIX_DIR/tools/hospes.sh"
declare -a GCC_FLAGS=("${VEXILLA_C89[@]}")
# radices inclusae ex aedile (vexilla_radices; numquam manu - ratchet
# tools/radices_manu.tsv, vexilla_fumus VI)
vexilla_radices "$RADIX_DIR/" || { echo "lexicon: radices inclusae legi nequeunt" >&2; exit 2; }
declare -a INCLUDE_FLAGS=("${RADICES_C89[@]}")

# GENERATUM AB AEDILE - fontes derivati (regeneratio: vide snippet)
source "$OFF_DIR/lexicon_fontes_generata.sh"

source "$RADIX_DIR/tools/caput_recens.sh"
caput_recens_directoria "$RADIX_DIR/include" "$RADIX_DIR/silva/amalgama"

obj_files=""
for f in "${RADIX_FONTES[@]}"; do
    src="$RADIX_DIR/lib/$f.c"
    obj="$BUILD_DIR/$f.o"
    if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || caput_recentius "$obj"; then
        echo "  [dep] $f.c" >&2
        clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
    fi
    obj_files="$obj_files $obj"
done

src="$RADIX_DIR/silva/amalgama/silva.c"
obj="$BUILD_DIR/amalgama_silva.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ]; then
    echo "  [amalgama] silva.c" >&2
    clang "${GCC_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"

LEXICON_SRC="$OFF_DIR/instrumenta/principalia/lexicon.c"
LEXICON_BIN="$BUILD_DIR/lexicon"
# nexus solum si stalum, atomice (tools/instrumentum_nectere.sh)
source "$RADIX_DIR/tools/instrumentum_nectere.sh"
instrumentum_nectere "$LEXICON_BIN" "$LEXICON_SRC" $obj_files -- \
    "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "$LEXICON_SRC" $obj_files \
    $HOSPES_MATHEMATICA || exit 1

cd "$RADIX_DIR" && exec "$LEXICON_BIN" "$@"
