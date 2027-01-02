#!/bin/bash
# tools/campanae_infigere.sh - musica/campanae.stml ->
# lib/campanae_infixum.c (GENERATUM; campanae,
# include/campana_liber.h). Sub FABRICA_SCRIPTURA exitus in
# scripturam iudicis scribitur (viae eaedem), arbor intacta.
#
# Usus: ./tools/campanae_infigere.sh
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
[ -x bin/ferramenta ] || {
    echo "campanae_infigere: bin/ferramenta deest (./tools/ferramenta_struere.sh)" >&2
    exit 2; }
FONS=musica/campanae.stml
RADIX="${FABRICA_SCRIPTURA:-.}"
EXITUS="$RADIX/lib/campanae_infixum.c"
[ -f "$FONS" ] || { echo "campanae_infigere: $FONS deest" >&2; exit 2; }
mkdir -p "$RADIX/lib" || exit 2
{
    printf '/* GENERATUM a tools/campanae_infigere.sh ex musica/campanae.stml - noli manu mutare */\n'
    printf '#include "campanae_infixum.h"\n\n#include <string.h>\n\n'
    printf 'interior constans insignatus character _octeti[] = {\n'
    bin/ferramenta infigere < "$FONS" || exit 2
    printf '};\n\n'
    printf 'chorda\ncampanae_infixum_textus (\n    Piscina* piscina)\n{\n'
    printf '    chorda c;\n\n'
    printf '    c.mensura  = (i32)magnitudo(_octeti);\n'
    printf '    c.datum    = (i8*)piscina_allocare(piscina, (memoriae_index)c.mensura);\n'
    printf '    memcpy(c.datum, _octeti, (size_t)c.mensura);\n'
    printf '    redde c;\n}\n'
} > "$EXITUS.tmp" && mv "$EXITUS.tmp" "$EXITUS"
