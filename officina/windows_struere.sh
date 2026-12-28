#!/bin/bash

# officina/windows_struere.sh - instrumentum officinae sub MSVC
# aedificat (officina M6 II.7a):
#   officina/instrumenta/principalia/TITULUS.c
#       -> officina/build/windows/TITULUS.exe
#
# Usus (in Windows, Git Bash, ex quovis loco):
#   ./officina/windows_struere.sh [TITULUS]     # ordinarie: interpretare
# Exitus: 0 aedificatum | 2 apparatus, compilatio aut nexus fractus
#
# Exemplar tools/windows/instrumentum_struere.sh (linea portae):
# clausura per aedilem (bin/aedilis.exe --varians windows --partes),
# compilatio per cl, nexus. PONS est: nulla recentiae ratio - omnia
# semper recompilantur. Porta domus NON est (decretum D6): codex in
# Mac scribitur et committitur, hic solum curritur.

set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

T="${1:-interpretare}"
FONS="officina/instrumenta/principalia/$T.c"
[ -f "$FONS" ] || { echo "windows_struere: $FONS deest" >&2; exit 2; }

[ -x bin/aedilis.exe ] || ./tools/windows/aedilis_struere.sh >&2 || exit 2

EX="officina/build/windows"
OPUS="$EX/opus_$T"
OBI="$OPUS/obi"
rm -rf "$OPUS"
mkdir -p "$OBI"
source tools/windows/ambitus.sh
msvc_ambitum_capere "$OPUS/ambitus.txt" || exit 2

bin/aedilis "$FONS" --varians windows --partes \
    > "$OPUS/partes.txt" 2> "$OPUS/partes.err" || {
    echo "FRACTA: aedilis: $(head -1 "$OPUS/partes.err")" >&2
    exit 2
}
RADICES="$(bin/aedilis --radices | tr -d '\r' | sed 's|^|/I|' | tr '\n' ' ')"
VEXILLA="/nologo /TC /W3 /we4013 /O2 /fp:precise /D_CRT_SECURE_NO_WARNINGS /D_CRT_NONSTDC_NO_WARNINGS $RADICES"

cl_currere () {
    # $1 = titulus gradus, $2 = plagula responsi
    if ! cl "@$2" < /dev/null > "$OPUS/$1.cl.txt" 2>&1; then
        echo "FRACTA: $1:" >&2
        grep -a -E ' error ' "$OPUS/$1.cl.txt" | sort -u | head -30 >&2
        exit 2
    fi
}

# fontes clausurae: quisque obiectum numeratum accipit (bases
# duplices inter directoria non colliduntur)
N=0
tr -d '\r' < "$OPUS/partes.txt" \
    | awk -F'\t' '$1=="O" || $1=="V" {print $2}' > "$OPUS/fontes.txt"
while read -r f; do
    N=$((N + 1))
    echo "$VEXILLA /c /Fo$OBI/f$N.obj $f" > "$OPUS/f$N.rsp"
    cl_currere "f$N" "$OPUS/f$N.rsp"
done < "$OPUS/fontes.txt"

echo "$VEXILLA /c /Fo$OBI/principale.obj $FONS" > "$OPUS/principale.rsp"
cl_currere principale "$OPUS/principale.rsp"

{
    echo "/nologo /Fe$OPUS/$T.exe"
    ls "$OBI"/*.obj
    # textus in UTF-8 (argumenta, viae): vide utf8.manifest
    echo "/link /MANIFEST:EMBED /MANIFESTINPUT:tools/windows/utf8.manifest"
} > "$OPUS/nexus.rsp"
cl_currere nexus "$OPUS/nexus.rsp"

cp "$OPUS/$T.exe" "$EX/$T.exe.novum" \
    && mv -f "$EX/$T.exe.novum" "$EX/$T.exe" || exit 2
echo "aedificatum: $EX/$T.exe ($N fontes, $(cat "$OPUS"/*.cl.txt | grep -a -c ' warning ') monita)"
