#!/bin/bash
# tools/vorago_campos_infigere.sh - campi/vorago/*.stml -> lib/vorago_campi.c
# (GENERATUM; mos constitutio_canon_infigere.sh). Ordo CAMPI ordo ludi est.
# Sub FABRICA_SCRIPTURA exitus in scripturam iudicis scribitur.
#
# Usus: ./tools/vorago_campos_infigere.sh
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
CAMPI="pratum pomarium ovile forum lapicidina turris castrum"
FERRAMENTA=bin/ferramenta
[ -x "$FERRAMENTA" ] || FERRAMENTA=bin/ferramenta.exe
[ -x "$FERRAMENTA" ] || {
    echo "vorago_campos_infigere: bin/ferramenta deest (./tools/ferramenta_struere.sh)" >&2
    exit 2; }
RADIX="${FABRICA_SCRIPTURA:-.}"
EXITUS="$RADIX/lib/vorago_campi.c"
mkdir -p "$RADIX/lib" || exit 2
{
    printf '/* GENERATUM a tools/vorago_campos_infigere.sh ex campi/vorago - noli manu mutare */\n'
    printf '#include "vorago_campi.h"\n\n#include <string.h>\n\n'
    for c in $CAMPI; do
        [ -f "campi/vorago/$c.stml" ] || {
            echo "vorago_campos_infigere: campi/vorago/$c.stml deest" >&2
            exit 2; }
        printf 'interior constans insignatus character _%s[] = {\n' "$c"
        "$FERRAMENTA" infigere < "campi/vorago/$c.stml" || exit 2
        printf '};\n\n'
    done
    printf 'interior constans structura {\n    constans character* titulus;\n'
    printf '    constans insignatus character* octeti;\n    i32 mensura;\n} CAMPI[] = {\n'
    for c in $CAMPI; do
        printf '    { "%s", _%s, (i32)magnitudo(_%s) },\n' "$c" "$c" "$c"
    done | sed '$ s/,$//'
    printf '};\n\n#define NUMERUS ((i32)(magnitudo(CAMPI) / magnitudo(CAMPI[ZEPHYRUM])))\n\n'
    cat <<'FINIS'
i32
vorago_campi_numerus (vacuum)
{
    redde NUMERUS;
}

constans character*
vorago_campi_titulus (
    i32 k)
{
    redde k < NUMERUS ? CAMPI[k].titulus : NIHIL;
}

chorda
vorago_campi_textus (
    i32 k)
{
    chorda c;

    c.mensura  = k < NUMERUS ? CAMPI[k].mensura : ZEPHYRUM;
    c.datum    = k < NUMERUS
        ? (i8*)(memoriae_index)CAMPI[k].octeti : NIHIL;
    redde c;
}

i32
vorago_campi_quaerere (
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < NUMERUS; k++)
    {
        si (strcmp(CAMPI[k].titulus, titulus) == ZEPHYRUM)
        {
            frange;
        }
    }
    redde k;
}
FINIS
} > "$EXITUS.tmp" && mv "$EXITUS.tmp" "$EXITUS"
