#!/bin/bash
# tools/voces_avium_infigere.sh - musica/voces_avium.stml ->
# lib/voces_avium_infixum.c (GENERATUM; voces avium,
# include/sonus_phrasis_liber.h). Sub FABRICA_SCRIPTURA exitus in
# scripturam iudicis scribitur (viae eaedem), arbor intacta.
#
# Usus: ./tools/voces_avium_infigere.sh
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
[ -x bin/ferramenta ] || {
    echo "voces_avium_infigere: bin/ferramenta deest (./tools/ferramenta_struere.sh)" >&2
    exit 2; }
FONS=musica/voces_avium.stml
RADIX="${FABRICA_SCRIPTURA:-.}"
EXITUS="$RADIX/lib/voces_avium_infixum.c"
[ -f "$FONS" ] || { echo "voces_avium_infigere: $FONS deest" >&2; exit 2; }
mkdir -p "$RADIX/lib" || exit 2
{
    printf '/* GENERATUM a tools/voces_avium_infigere.sh ex musica/voces_avium.stml - noli manu mutare */\n'
    printf '#include "voces_avium_infixum.h"\n\n#include <string.h>\n\n'
    printf 'interior constans insignatus character _octeti[] = {\n'
    bin/ferramenta infigere < "$FONS" || exit 2
    printf '};\n\n'
    printf 'chorda\nvoces_avium_infixum_textus (\n    Piscina* piscina)\n{\n'
    printf '    chorda c;\n\n'
    printf '    c.mensura  = (i32)magnitudo(_octeti);\n'
    printf '    c.datum    = (i8*)piscina_allocare(piscina, (memoriae_index)c.mensura);\n'
    printf '    memcpy(c.datum, _octeti, (size_t)c.mensura);\n'
    printf '    redde c;\n}\n'
} > "$EXITUS.tmp" && mv "$EXITUS.tmp" "$EXITUS"
