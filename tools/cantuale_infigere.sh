#!/bin/bash
# tools/cantuale_infigere.sh - cantuale.stml -> lib/cantuale_infixum.c
# (GENERATUM; liber ordinarius include/cantuale.h). Sub
# FABRICA_SCRIPTURA exitus in scripturam iudicis scribitur (viae
# eaedem), arbor intacta.
#
# Usus: ./tools/cantuale_infigere.sh
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
[ -x bin/ferramenta ] || {
    echo "cantuale_infigere: bin/ferramenta deest (./tools/ferramenta_struere.sh)" >&2
    exit 2; }
FONS=cantuale.stml
RADIX="${FABRICA_SCRIPTURA:-.}"
EXITUS="$RADIX/lib/cantuale_infixum.c"
[ -f "$FONS" ] || { echo "cantuale_infigere: $FONS deest" >&2; exit 2; }
mkdir -p "$RADIX/lib" || exit 2
{
    printf '/* GENERATUM a tools/cantuale_infigere.sh ex cantuale.stml - noli manu mutare */\n'
    printf '#include "cantuale_infixum.h"\n\n#include <string.h>\n\n'
    printf 'interior constans insignatus character _octeti[] = {\n'
    bin/ferramenta infigere < "$FONS" || exit 2
    printf '};\n\n'
    printf 'chorda\ncantuale_infixum_textus (\n    Piscina* piscina)\n{\n'
    printf '    chorda c;\n\n'
    printf '    c.mensura  = (i32)magnitudo(_octeti);\n'
    printf '    c.datum    = (i8*)piscina_allocare(piscina, (memoriae_index)c.mensura);\n'
    printf '    memcpy(c.datum, _octeti, (size_t)c.mensura);\n'
    printf '    redde c;\n}\n'
} > "$EXITUS.tmp" && mv "$EXITUS.tmp" "$EXITUS"
