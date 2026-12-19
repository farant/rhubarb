#!/bin/bash

# tools/windows/moderamen_struere.sh - instrumentum moderaminum sub
# MSVC aedificat (soror tools/moderamen_struere.sh; fructus
# bin/moderamen.exe)
#
# Usus: ./tools/windows/moderamen_struere.sh
# Exit: 0 aedificatum | 2 apparatus, compilatio aut nexus fractus
#
# Clausura per aedilem legitur (bin/aedilis.exe --varians windows
# --partes), ut tools/windows/probationes.sh: O = fons domus, V =
# fons venditus. Plagula provenientiae per
# tools/provenientia_scribere.sh (sine bin/fabrica digestum
# 'ignotum' scribit).
#
# PONS est: nulla recentiae ratio - omnia semper recompilantur.

set -u
cd "$(dirname "${BASH_SOURCE[0]}")/../.." || exit 2

[ -x bin/aedilis.exe ] || {
    echo "moderamen_struere: bin/aedilis.exe deest" \
         "(./tools/windows/aedilis_struere.sh)" >&2
    exit 2
}

EX="build/porta_windows/moderamen"
OBI="$EX/obi"
rm -rf "$EX"
mkdir -p "$OBI" bin

bash tools/provenientia_scribere.sh moderamen bin/moderamen > /dev/null 2>&1
PROV="build/fabrica/provenientia/moderamen.c"
[ -f "$PROV" ] || { echo "abest: $PROV" >&2; exit 2; }

bin/aedilis tools/moderamen.c --varians windows --partes \
    > "$EX/partes.txt" 2> "$EX/partes.err" || {
    echo "FRACTA: aedilis: $(head -1 "$EX/partes.err")" >&2
    exit 2
}
RADICES="$(bin/aedilis --radices | tr -d '\r' | sed 's|^|/I|' | tr '\n' ' ')"
VEXILLA="/nologo /TC /W3 /we4013 /O2 /D_CRT_SECURE_NO_WARNINGS $RADICES"

cl_currere () {
    # $1 = titulus gradus, $2 = plagula responsi
    # (< /dev/null: cmd aliter introitum ansae 'while' consumit)
    if ! cmd //c 'tools\windows\ambitus.bat' cl "@$2" \
        < /dev/null > "$EX/$1.txt" 2>&1; then
        echo "FRACTA: $1:" >&2
        grep -E ' error ' "$EX/$1.txt" | sort -u | head -30 >&2
        exit 2
    fi
}

# fontes clausurae: quisque obiectum numeratum accipit (bases
# duplices inter directoria non colliduntur)
N=0
tr -d '\r' < "$EX/partes.txt" \
    | awk -F'\t' '$1=="O" || $1=="V" {print $2}' > "$EX/fontes.txt"
while read -r f; do
    N=$((N + 1))
    echo "$VEXILLA /c /Fo$OBI/f$N.obj $f" > "$EX/f$N.rsp"
    cl_currere "f$N" "$EX/f$N.rsp"
done < "$EX/fontes.txt"

echo "$VEXILLA /c /Fo$OBI/principale.obj tools/moderamen.c" > "$EX/principale.rsp"
cl_currere principale "$EX/principale.rsp"

{
    echo "/nologo /Fe$EX/moderamen.exe"
    ls "$OBI"/*.obj
} > "$EX/nexus.rsp"
cl_currere nexus "$EX/nexus.rsp"

cp "$EX/moderamen.exe" bin/moderamen.exe.novum \
    && mv -f bin/moderamen.exe.novum bin/moderamen.exe || exit 2
echo "aedificatum: bin/moderamen.exe ($(cat "$EX"/*.txt | grep -c ' warning ') monita)"
