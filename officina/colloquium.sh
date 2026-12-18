#!/bin/bash

# officina/colloquium.sh - COLLOQUIUM: sessio interactiva (M4b)
#
# Usage:
#   ./officina/colloquium.sh [-plagulae a,b,c] [-posix]
#
# Familia oneratorum fontes-lateris (cursor/interpretare): obiecta
# fontium officinae + amalgama silvae + sessio. Currendum ex radice
# repositorii (aut -radix via).

set -u

OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
BUILD_DIR="$OFF_DIR/build/colloquium"
mkdir -p "$BUILD_DIR"

# vexilla: tools/vexilla.sh (una sedes; LVII copiae olim, 2026-09-02)
source "$RADIX_DIR/tools/vexilla.sh"
# hospes: HOSPES_MATHEMATICA (-lm extra macOS; machinula sin, sqrt,
# pow... vocat - in Linux libm seorsum stat; in macOS vacuum)
source "$RADIX_DIR/tools/hospes.sh"
declare -a GCC_FLAGS=("${VEXILLA_C89[@]}")
declare -a INCLUDE_FLAGS=(
    "-I$RADIX_DIR/include"
    "-I$RADIX_DIR/silva/amalgama"
    "-I$RADIX_DIR/silva/instrumenta"
    "-I$OFF_DIR/fontes"
    "-I$OFF_DIR/instrumenta"
)

# GENERATUM AB AEDILE - fontes derivati (regeneratio: vide snippet)
source "$OFF_DIR/colloquium_fontes_generata.sh"

# capita mutata sine recompilo = corruptio ABI (inventum v0.2;
# EXCUBITOR hanc plagulam ARMATAM nominavit - sessio.o stalum +
# amalgama recens = mixtura corrumpens in proximo cursu)
source "$RADIX_DIR/tools/caput_recens.sh"
caput_recens_directoria "$RADIX_DIR/include" "$OFF_DIR/fontes" "$OFF_DIR/instrumenta" "$RADIX_DIR/silva/amalgama" "$RADIX_DIR/silva/instrumenta" "$RADIX_DIR/silva/fontes"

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

# silva_lexicon (compositio systematis - praeparator eam vocat)
src="$RADIX_DIR/silva/instrumenta/silva_lexicon.c"
obj="$BUILD_DIR/silva_lexicon.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] \
    || caput_recentius "$obj"; then
    echo "  [lexicon] silva_lexicon.c" >&2
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "-I$RADIX_DIR/silva/fontes" "-I$RADIX_DIR/materia/fontes" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"

# nexus_ordines (praeparator eam vocat post 8bbf97f7; deerat usque
# ad 2026-11-02 - parcum 01M4XR3Q; porta: probatio_officina_lanceatores)
src="$RADIX_DIR/silva/instrumenta/nexus_ordines.c"
obj="$BUILD_DIR/nexus_ordines.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] \
    || caput_recentius "$obj"; then
    echo "  [ordines] nexus_ordines.c" >&2
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"

src="$OFF_DIR/instrumenta/praeparator.c"
obj="$BUILD_DIR/praeparator.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] \
    || caput_recentius "$obj"; then
    echo "  [praeparator] praeparator.c" >&2
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"

# bibliothecae (#include -> plagulae per aedilem; sessio eam vocat in
# turnis directivis - officina-bibliothecae T3)
src="$OFF_DIR/instrumenta/bibliothecae.c"
obj="$BUILD_DIR/bibliothecae.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] \
    || caput_recentius "$obj"; then
    echo "  [bibliothecae] bibliothecae.c" >&2
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"

src="$OFF_DIR/instrumenta/sessio.c"
obj="$BUILD_DIR/sessio.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] \
    || caput_recentius "$obj"; then
    echo "  [sessio] sessio.c" >&2
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"

BIN="$BUILD_DIR/colloquium"
src="$OFF_DIR/instrumenta/principalia/colloquium.c"
if [ ! -f "$BIN" ] || ! [ "$BIN" -nt "$src" ] || [ -n "$obj_files" ]; then
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "$src" $obj_files $HOSPES_MATHEMATICA -o "$BIN" || exit 1
fi

# canalis excubitoris: verdictum post-constructionem (tacet nisi stala)
"$RADIX_DIR/excubitor.sh" -tacitus "officina/build/colloquium/" >&2 || true

cd "$RADIX_DIR" && exec "$BIN" "$@"
