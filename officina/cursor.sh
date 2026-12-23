#!/bin/bash

# officina/cursor.sh - Cursorem corporis compilare et
# currere (percursus.sh exemplar)
#
# Usage:
#   ./officina/cursor.sh            # ex radice repositorii
#   ./officina/cursor.sh -porta     # suitae indicis solae contra
#       nativam ex arbore praesenti (porta 'cursor':
#       officina/cursor_porta.sh)
#   ./officina/cursor.sh -celer ... # variante VELOCI (-O2 + LTO,
#       ~3.6x mensuratum; obiecta in build/celer/ - numquam mixta
#       cum -O0!) - pro cursibus benedictionis lapifex-classis.
#       Aedificatio -O0 norma manet (celeritas compilandi +
#       debugabilitas).

set -u

OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
BUILD_DIR="$OFF_DIR/build"

# WINDOWS (officina M6 II.7a): fork, alarm et signa ibi desunt -
# programma ut proles interpretis currit (cursor_windows.sh)
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) exec "$OFF_DIR/cursor_windows.sh" "$@" ;;
esac

CELER=0
if [ "${1:-}" = "-celer" ]; then
    CELER=1
    shift
    BUILD_DIR="$OFF_DIR/build/celer"
fi
mkdir -p "$BUILD_DIR"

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
source "$OFF_DIR/cursor_fontes_generata.sh"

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

CURSOR_SRC="$OFF_DIR/instrumenta/principalia/cursor.c"
CURSOR_BIN="$BUILD_DIR/cursor"
# nexus solum si stalum, atomice (tools/instrumentum_nectere.sh,
# …WB6Q3H): fontes, obiecta, capita instrumentorum = ingressus -
# binarium vetustum mutationem celare non potest
source "$RADIX_DIR/tools/instrumentum_nectere.sh"
instrumentum_nectere "$CURSOR_BIN" "$CURSOR_SRC" $obj_files \
    "$OFF_DIR"/instrumenta/*.h "$OFF_DIR"/instrumenta/principalia/*.h -- \
    "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "$CURSOR_SRC" $obj_files \
    $HOSPES_MATHEMATICA || exit 1

# -porta sine -nativa: effusio nativa suitarum INDICIS ex arbore
# praesenti capitur (captare.sh -transitus) antequam cursor confert
PORTA=0
NATIVA_DATA=0
INDEX="$OFF_DIR/probationes/fixa/cursor_transitus.txt"
# index per hospitem (M6 I.7): Linux suum habet - ut cursor.c
# (VIA_TRANSITUS_HOSPITIS)
if [ "$HOSPES" = "linux" ]; then
    INDEX="$OFF_DIR/probationes/fixa/cursor_transitus_linux.txt"
fi
PRIOR=""
for arg in "$@"; do
    [ "$arg" = "-porta" ] && PORTA=1
    [ "$arg" = "-nativa" ] && NATIVA_DATA=1
    [ "$PRIOR" = "-transitus" ] && INDEX="$arg"
    PRIOR="$arg"
done
if [ $PORTA -eq 1 ] && [ $NATIVA_DATA -eq 0 ]; then
    (cd "$RADIX_DIR" && ./officina/captare.sh -transitus "$INDEX") \
        >&2 || exit 1
fi

exec "$CURSOR_BIN" "$@"
