#!/bin/bash

# tools/windows/silva_instrumentum.sh - instrumentum silvae unum sub MSVC
# aedificat (pons, ut tools/windows/probationes.sh).
#
# Usus: ./tools/windows/silva_instrumentum.sh <titulus>
#       (e.g. examen -> build/porta_windows/silva/examen.exe)
# Exit: 0 aedificatum | 2 compilatio aut nexus fractus
#
# Clausura fontium EADEM ac silva/<titulus>.sh in Mac legitur, non hic
# iterum scribitur:
#   - silva/<titulus>_fontes_generata.sh  (RADIX_FONTES, ab aedile)
#   - silva/fontes/*.c                    (substratum silvae)
#   - silva/materia_substratum.sh         (MATERIA_SUBSTRATUM)
#   - silva/instrumenta/principalia/<titulus>.c + silva_lexicon.c
# Vexilla ut porta_windows.sh (/we4013: functio non declarata = error).
#
# PONS est, non aedificator: nulla recentiae ratio - omnia semper
# recompilantur (cl /MP). Locum verum aedilis in Windows tenebit.

set -u
cd "$(dirname "${BASH_SOURCE[0]}")/../.." || exit 2

[ "$#" -eq 1 ] || { echo "usus: $0 <titulus>" >&2; exit 2; }
TITULUS="$1"
PRINCIPALE="silva/instrumenta/principalia/$TITULUS.c"
GENERATA="silva/${TITULUS}_fontes_generata.sh"
[ -f "$PRINCIPALE" ] || { echo "abest: $PRINCIPALE" >&2; exit 2; }
[ -f "$GENERATA" ] || { echo "abest: $GENERATA" >&2; exit 2; }

source "$GENERATA"
# solum tabula MATERIA_SUBSTRATUM legitur (functio clang vocat)
source silva/materia_substratum.sh

EX="build/porta_windows/silva"
OBI="$EX/obi_$TITULUS"
mkdir -p "$OBI"
RSP="$EX/$TITULUS.rsp"

{
    echo "/nologo /TC /W3 /we4013 /fp:precise /MP /D_CRT_SECURE_NO_WARNINGS"
    echo "/Iinclude /Isilva/fontes /Imateria/fontes /Isilva/instrumenta"
    echo "/Fo$OBI/ /Fe$EX/$TITULUS.exe"
    echo "$PRINCIPALE"
    echo "silva/instrumenta/silva_lexicon.c"
    for f in "${RADIX_FONTES[@]}"; do echo "lib/$f.c"; done
    ls silva/fontes/*.c
    for m in "${MATERIA_SUBSTRATUM[@]}"; do echo "materia/fontes/$m.c"; done
} > "$RSP"

# nomina obiectorum unica esse debent (cl /Fo<dir>/ basim solam servat)
duplicia="$(grep '\.c$' "$RSP" | sed 's|.*/||' | sort | uniq -d)"
if [ -n "$duplicia" ]; then
    echo "FRACTA: bases fontium duplices (obiecta se obruerent):" >&2
    echo "$duplicia" >&2
    exit 2
fi

if ! cmd //c 'tools\windows\ambitus.bat' cl "@$RSP" \
        > "$EX/$TITULUS.compilatio.txt" 2>&1; then
    echo "FRACTA: compilatio aut nexus ($TITULUS):" >&2
    grep -E ' error ' "$EX/$TITULUS.compilatio.txt" | sort -u | head -30 >&2
    exit 2
fi
echo "aedificatum: $EX/$TITULUS.exe ($(grep -c '\.c$' "$RSP") fontes," \
     "$(grep -c ' warning ' "$EX/$TITULUS.compilatio.txt") monita)"
