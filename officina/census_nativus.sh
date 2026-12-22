#!/bin/bash

# officina/census_nativus.sh - censum dorsi nativi compilare et
# currere (officina M5b II.4; cursor.sh exemplar)
#
# Omnem functionem mundi cursoris per dorsum nativum compilare
# temptat: linea una per causam radicalem recusationis, deinde
#   === CENSUS NATIVUS: N compilatae | M recusatae / K (P%) ===
#
# Usage:
#   ./officina/census_nativus.sh                 # ex radice repositorii
#   ./officina/census_nativus.sh -tsv <via>      # linea per functionem:
#       modulus TAB functio TAB sententia TAB causa TAB radix
#   ./officina/census_nativus.sh -minimum <P>    # exitus 1 si pars
#       compilata infra P centesimas
#   ./officina/census_nativus.sh -fons <via>     # mundus ex plagula una
#
# Exitus: 0 bene | 1 infra minimum | 2 usus aut mundus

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
vexilla_radices "$RADIX_DIR/" || { echo "census: radices inclusae legi nequeunt" >&2; exit 2; }
declare -a INCLUDE_FLAGS=("${RADICES_C89[@]}")

# GENERATUM AB AEDILE - fontes derivati (regeneratio: vide snippet)
source "$OFF_DIR/census_nativus_fontes_generata.sh"

source "$RADIX_DIR/tools/caput_recens.sh"
caput_recens_directoria "$RADIX_DIR/include" "$OFF_DIR/fontes" "$OFF_DIR/instrumenta" "$RADIX_DIR/silva/amalgama"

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

for src in "$OFF_DIR"/fontes/*.c; do
    base="${src##*/}"; base="${base%.c}"
    obj="$BUILD_DIR/$base.o"
    if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || caput_recentius "$obj"; then
        echo "  [officina] $base.c" >&2
        clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
    fi
    obj_files="$obj_files $obj"
done

# bibliothecae (mundus totus per aedilem - M5 T0; olim lib/ totus)
src="$OFF_DIR/instrumenta/bibliothecae.c"
obj="$BUILD_DIR/bibliothecae.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || caput_recentius "$obj"; then
    echo "  [bibliothecae] bibliothecae.c" >&2
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"

CENSUS_SRC="$OFF_DIR/instrumenta/principalia/census_nativus.c"
CENSUS_BIN="$BUILD_DIR/census_nativus"
# nexus solum si stalum, atomice (tools/instrumentum_nectere.sh)
source "$RADIX_DIR/tools/instrumentum_nectere.sh"
instrumentum_nectere "$CENSUS_BIN" "$CENSUS_SRC" $obj_files \
    "$OFF_DIR"/instrumenta/*.h "$OFF_DIR"/instrumenta/principalia/*.h -- \
    "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "$CENSUS_SRC" $obj_files \
    $HOSPES_MATHEMATICA || exit 1

exec "$CENSUS_BIN" "$@"
