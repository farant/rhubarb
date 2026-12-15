#!/bin/bash
# tools/diagnostica.sh - diagnostica plagularum per clientes materiae
#
# Usage:  ./tools/diagnostica.sh <plagula...> [-machina] [-sine-excerpto]
# Exit:   0 nullum erratum | 1 erratum | 2 nihil iudicatum
# Obiecta SUA in build/diagnostica/: aedificia crustae et css obiecta
# materiae et bibliothecae sua quaeque ferunt - coniuncta colliderent.
set -u
RADIX_DIR="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")/.." && pwd)"
BUILD_DIR="$RADIX_DIR/build/diagnostica"
BIN="$BUILD_DIR/diagnostica"
source "$RADIX_DIR/tools/vexilla.sh"
# hospes: $HOSPES_VARIANS (memoria_processus_macos aut _posix)
source "$RADIX_DIR/tools/hospes.sh"
declare -a GCC_FLAGS=("${VEXILLA_C89[@]}")
declare -a INCLUDE_FLAGS=("-I$RADIX_DIR/include" "-I$RADIX_DIR/materia/fontes" "-I$RADIX_DIR/crusta/fontes" "-I$RADIX_DIR/css/fontes" "-I$RADIX_DIR/html/fontes" "-I$RADIX_DIR/silva/fontes" "-I$RADIX_DIR/silva/instrumenta")
mkdir -p "$BUILD_DIR" || exit 2
CAPITA_NOVA=""
if [ -f "$BIN" ]; then
    CAPITA_NOVA="$(find "$RADIX_DIR/include" "$RADIX_DIR/materia/fontes" "$RADIX_DIR/crusta/fontes" "$RADIX_DIR/css/fontes" "$RADIX_DIR/html/fontes" "$RADIX_DIR/silva/fontes" -name '*.h' -newer "$BIN" 2>/dev/null | head -1)"
fi
OBJ=""
compilare () {
    # in aequalitate temporum RECOMPILA ('-nt' secundis mensuratur)
    if [ ! -f "$2" ] || ! [ "$2" -nt "$1" ] || [ -n "$CAPITA_NOVA" ]; then
        rm -f "$2"
        clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$1" -o "$2" >&2 || {
            echo "diagnostica: compilatio fracta: $1" >&2; exit 2; }
    fi
    OBJ="$OBJ $2"
}
for f in piscina chorda chorda_aedificator xar friatio tabula_dispersa \
         tabula_monstratorum internamentum stml stml_macros selectio similitudo canon credo \
         "memoria_processus_$HOSPES_VARIANS" processus_posix css_lexema html_lexema entitates_html \
         entitates_html_tabula excerptum utf8 runae runae_tabulae \
         iter_directoria via lectiones filum; do
    compilare "$RADIX_DIR/lib/$f.c" "$BUILD_DIR/$f.o"
done
for m in materia_lexicon materia_token materia_nodus materia_scribere \
         materia_arbor materia_arbor_aequalitas materia_coctor \
         materia_diagnostica materia_annotationes materia_excusatio \
         materia_pictor materia_exemplaria; do
    compilare "$RADIX_DIR/materia/fontes/$m.c" "$BUILD_DIR/$m.o"
done
for src in "$RADIX_DIR"/crusta/fontes/*.c "$RADIX_DIR"/css/fontes/*.c \
           "$RADIX_DIR"/html/fontes/*.c; do
    compilare "$src" "$BUILD_DIR/$(basename "$src" .c).o"
done
# C89 (silva-migratio T14): frons silvae tota, ut cursor silvae eam
# nectit (glob - modulus novus non tacite omittitur); tabulae
# grammaticarum probationis (sceletum, imparilis) numquam
for src in "$RADIX_DIR"/silva/fontes/*.c; do
    case "$src" in
        */silva_tabulae_sceleti.c|*/silva_tabulae_imparilis.c) continue ;;
    esac
    compilare "$src" "$BUILD_DIR/$(basename "$src" .c).o"
done
# compositio lexici systematis (T16a) - modulus communis instrumentorum
compilare "$RADIX_DIR/silva/instrumenta/silva_lexicon.c" "$BUILD_DIR/silva_lexicon.o"
if [ ! -f "$BIN" ] || ! [ "$BIN" -nt "$RADIX_DIR/tools/diagnostica.c" ] \
   || [ -n "$(find "$BUILD_DIR" -name '*.o' -newer "$BIN" 2>/dev/null | head -1)" ]; then
    rm -f "$BIN"
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "$RADIX_DIR/tools/diagnostica.c" $OBJ -o "$BIN" >&2 || {
        echo "diagnostica: ligatio fracta" >&2; exit 2; }
fi
# REGULAE ABSOLUTE: via ordinaria regularum RELATIVA est (crusta/lintrum),
# ergo instrumentum ex alio cwd curritur eas invenire non posset - exitus 2
# pro plagula quaque .sh. Involucrum radicem novit; instrumentum non.
export CRUSTA_LINTRUM="${CRUSTA_LINTRUM:-$RADIX_DIR/crusta/lintrum}"
# C89 (T14): clausura capitum per bin/aedilis (via absoluta)
export RHUBARB_RADIX="${RHUBARB_RADIX:-$RADIX_DIR}"
if [ ! -x "$RADIX_DIR/bin/aedilis" ]; then
    "$RADIX_DIR/tools/aedilis_struere.sh" >&2 || exit 2
fi
exec "$BIN" "$@"
