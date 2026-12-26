#!/bin/bash

# officina/interpretare.sh - functionem corporis in machinula currere
# (instrumenta prima #5; cursor.sh exemplar)
#
# Usage:
#   ./officina/cursor.sh            # ex radice repositorii
#   ./officina/cursor.sh -celer ... # variante VELOCI (-O2 + LTO,
#       ~3.6x mensuratum; obiecta in build/celer/ - numquam mixta
#       cum -O0!) - pro cursibus benedictionis lapifex-classis.
#       Aedificatio -O0 norma manet (celeritas compilandi +
#       debugabilitas).

set -u

OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
BUILD_DIR="$OFF_DIR/build"

# WINDOWS (officina M6 II.7a): sub MSVC aedificatur
# (windows_struere.sh; semel - recentiam non iudicat) et currit
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        cd "$RADIX_DIR" || exit 2
        [ -x officina/build/windows/interpretare.exe ] \
            || ./officina/windows_struere.sh interpretare >&2 || exit 2
        exec officina/build/windows/interpretare.exe "$@" ;;
esac

CELER=0
if [ "${1:-}" = "-celer" ]; then
    CELER=1
    shift
    BUILD_DIR="$OFF_DIR/build/celer"
fi
mkdir -p "$BUILD_DIR"

# sine -plagulae: mundus ex build/nexus.tsv + aedile (interpretare.c,
# officina-bibliothecae T4; olim -derivare hic in crusta)

# vexilla: tools/vexilla.sh (una sedes; LVII copiae olim, 2026-09-02)
source "$RADIX_DIR/tools/vexilla.sh"
# hospes: HOSPES_MATHEMATICA (-lm extra macOS; machinula sin, sqrt,
# pow... vocat - in Linux libm seorsum stat; in macOS vacuum)
source "$RADIX_DIR/tools/hospes.sh"
declare -a GCC_FLAGS=("${VEXILLA_C89[@]}")
if [ $CELER -eq 1 ]; then
    GCC_FLAGS+=("-O2" "-flto")
fi
declare -a INCLUDE_FLAGS=(
    "-I$RADIX_DIR/include"
    "-I$RADIX_DIR/silva/amalgama"
    "-I$OFF_DIR/fontes"
    "-I$OFF_DIR/instrumenta"
)

# GENERATUM AB AEDILE - fontes derivati (regeneratio: vide snippet)
source "$OFF_DIR/interpretare_fontes_generata.sh"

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

# bibliothecae (domus functionis + clausura per aedilem - T4)
src="$OFF_DIR/instrumenta/bibliothecae.c"
obj="$BUILD_DIR/bibliothecae.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || caput_recentius "$obj"; then
    echo "  [bibliothecae] bibliothecae.c" >&2
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"

# proles custodita (-cursus: programma ut proles, terminus parentis -
# M6 II.7a)
src="$OFF_DIR/instrumenta/proles_custodita.c"
obj="$BUILD_DIR/proles_custodita.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || caput_recentius "$obj"; then
    echo "  [proles_custodita] proles_custodita.c" >&2
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"

INTERPRETARE_SRC="$OFF_DIR/instrumenta/principalia/interpretare.c"
INTERPRETARE_BIN="$BUILD_DIR/interpretare"
# nexus solum si stalum, atomice (tools/instrumentum_nectere.sh,
# …WB6Q3H): fontes, obiecta, capita instrumentorum = ingressus -
# binarium vetustum mutationem celare non potest
source "$RADIX_DIR/tools/instrumentum_nectere.sh"
instrumentum_nectere "$INTERPRETARE_BIN" "$INTERPRETARE_SRC" $obj_files \
    "$OFF_DIR"/instrumenta/*.h "$OFF_DIR"/instrumenta/principalia/*.h -- \
    "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "$INTERPRETARE_SRC" $obj_files \
    $HOSPES_MATHEMATICA || exit 1

cd "$RADIX_DIR"
exec "$INTERPRETARE_BIN" "$@"
