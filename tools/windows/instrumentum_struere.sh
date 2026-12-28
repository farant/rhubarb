#!/bin/bash

# tools/windows/instrumentum_struere.sh - instrumentum UNUM sub MSVC
# aedificat: tools/TITULUS.c -> bin/TITULUS.exe
#
# TITULUS 'probatio_X': probationes/probatio_X.c - demonstrationes quas
# homo spectat (probationes.sh eas praetermittit), ut combinado.
# TITULUS applicationis: apps/TITULUS/TITULUS.c, ut pictor.
#
# Usus: ./tools/windows/instrumentum_struere.sh TITULUS
# Exit: 0 aedificatum | 2 apparatus, compilatio aut nexus fractus
#
# Clausura per aedilem legitur (bin/aedilis.exe --varians windows
# --partes), ut tools/windows/probationes.sh: O = fons domus, V =
# fons venditus. Aedilis ipse struitur si deest. Plagula provenientiae
# per tools/provenientia_scribere.sh (sine bin/fabrica digestum
# 'ignotum' scribit).
#
# PONS est: nulla recentiae ratio - omnia semper recompilantur.

set -u
cd "$(dirname "${BASH_SOURCE[0]}")/../.." || exit 2

T="${1:?usus: instrumentum_struere.sh TITULUS}"
case "$T" in
    probatio_*) FONS="probationes/$T.c" ;;
    *)          FONS="tools/$T.c"
                [ -f "$FONS" ] || FONS="apps/$T/$T.c" ;;
esac
[ -f "$FONS" ] || { echo "instrumentum_struere: $FONS deest" >&2; exit 2; }

[ -x bin/aedilis.exe ] || ./tools/windows/aedilis_struere.sh >&2 || exit 2

EX="build/porta_windows/instrumenta/$T"
OBI="$EX/obi"
rm -rf "$EX"
mkdir -p "$OBI" bin
source tools/windows/ambitus.sh
msvc_ambitum_capere "$EX/ambitus.txt" || exit 2

if [ "$FONS" = "tools/$T.c" ]; then
    bash tools/provenientia_scribere.sh "$T" "bin/$T" > /dev/null 2>&1
    PROV="build/fabrica/provenientia/$T.c"
    [ -f "$PROV" ] || { echo "abest: $PROV" >&2; exit 2; }
fi

bin/aedilis "$FONS" --varians windows --partes \
    > "$EX/partes.txt" 2> "$EX/partes.err" || {
    echo "FRACTA: aedilis: $(head -1 "$EX/partes.err")" >&2
    exit 2
}
RADICES="$(bin/aedilis --radices | tr -d '\r' | sed 's|^|/I|' | tr '\n' ' ')"
VEXILLA="/nologo /TC /W3 /we4013 /O2 /fp:precise /D_CRT_SECURE_NO_WARNINGS $RADICES"

cl_currere () {
    # $1 = titulus gradus, $2 = plagula responsi
    if ! cl "@$2" < /dev/null > "$EX/$1.cl.txt" 2>&1; then
        echo "FRACTA: $1:" >&2
        grep -E ' error ' "$EX/$1.cl.txt" | sort -u | head -30 >&2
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

echo "$VEXILLA /c /Fo$OBI/principale.obj $FONS" > "$EX/principale.rsp"
cl_currere principale "$EX/principale.rsp"

{
    echo "/nologo /Fe$EX/$T.exe"
    ls "$OBI"/*.obj
    # textus in UTF-8 (argumenta, viae): vide utf8.manifest
    echo "/link /MANIFEST:EMBED /MANIFESTINPUT:tools/windows/utf8.manifest"
} > "$EX/nexus.rsp"
cl_currere nexus "$EX/nexus.rsp"

cp "$EX/$T.exe" "bin/$T.exe.novum" \
    && mv -f "bin/$T.exe.novum" "bin/$T.exe" || exit 2
echo "aedificatum: bin/$T.exe ($(cat "$EX"/*.cl.txt | grep -c ' warning ') monita)"
