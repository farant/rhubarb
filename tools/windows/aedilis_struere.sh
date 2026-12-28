#!/bin/bash

# tools/windows/aedilis_struere.sh - aedilem sub MSVC aedificat
# (soror tools/aedilis_struere.sh; fructus bin/aedilis.exe)
#
# Usus: ./tools/windows/aedilis_struere.sh
# Exit: 0 aedificatum | 2 compilatio aut nexus fractus
#
# Clausura EADEM ac in Mac legitur, non hic iterum scribitur:
#   - tools/aedilis_fontes_generata.sh  (RADIX_FONTES, ab aedile ipso)
#   - silva/amalgama/silva.c            (amalgama commissum, /O2)
#   - tools/aedilis.c
#   - plagula provenientiae (tools/provenientia_scribere.sh; sine
#     bin/fabrica digestum 'ignotum' scribit)
#
# Tres plagulae 'aedilis.c' sunt (lib/, tools/, provenientia): cl /Fo<dir>/
# basim solam servat, ergo principale et provenientia nomina obiectorum
# propria accipiunt.
#
# PONS est: nulla recentiae ratio - omnia semper recompilantur (cl /MP,
# circa X secundas).

set -u
cd "$(dirname "${BASH_SOURCE[0]}")/../.." || exit 2

EX="build/porta_windows/aedilis"
OBI="$EX/obi"
mkdir -p "$OBI" bin
rm -f "$OBI"/*.obj

source tools/aedilis_fontes_generata.sh
bash tools/provenientia_scribere.sh aedilis bin/aedilis > /dev/null 2>&1
PROV="build/fabrica/provenientia/aedilis.c"
[ -f "$PROV" ] || { echo "abest: $PROV" >&2; exit 2; }

VEXILLA="/nologo /TC /W3 /we4013 /fp:precise /D_CRT_SECURE_NO_WARNINGS /Iinclude /Isilva/amalgama"
cl_currere () {
    # $1 = titulus gradus, $2 = plagula responsi
    if ! cmd //c 'tools\windows\ambitus.bat' cl "@$2" > "$EX/$1.txt" 2>&1; then
        echo "FRACTA: $1:" >&2
        grep -E ' error ' "$EX/$1.txt" | sort -u | head -30 >&2
        exit 2
    fi
}

{
    echo "$VEXILLA /MP /c /Fo$OBI/"
    for f in "${RADIX_FONTES[@]}"; do echo "lib/$f.c"; done
} > "$EX/lib.rsp"
cl_currere lib "$EX/lib.rsp"

echo "$VEXILLA /O2 /c /Fo$OBI/silva.obj silva/amalgama/silva.c" > "$EX/silva.rsp"
cl_currere silva "$EX/silva.rsp"

echo "$VEXILLA /c /Fo$OBI/aedilis_principale.obj tools/aedilis.c" > "$EX/principale.rsp"
cl_currere principale "$EX/principale.rsp"

echo "$VEXILLA /c /Fo$OBI/aedilis_provenientia.obj $PROV" > "$EX/provenientia.rsp"
cl_currere provenientia "$EX/provenientia.rsp"

{
    echo "/nologo /Fe$EX/aedilis.exe"
    ls "$OBI"/*.obj
} > "$EX/nexus.rsp"
cl_currere nexus "$EX/nexus.rsp"

# atomice in locum: cursus qui aedilem tenet eum dimidium non videat
cp "$EX/aedilis.exe" bin/aedilis.exe.novum && mv -f bin/aedilis.exe.novum bin/aedilis.exe || exit 2
echo "aedificatum: bin/aedilis.exe ($(cat "$EX"/*.txt | grep -c ' warning ') monita)"
