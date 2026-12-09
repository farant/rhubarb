#!/bin/bash
# tools/windows/probatio.sh - probationem UNAM sub MSVC compilat,
# nectit, currit (prima lux portae Windows, 2026-12-09)
#
# Usus: tools/windows/probatio.sh <titulus> <bibliotheca>...
#   tools/windows/probatio.sh piscina credo piscina chorda \
#       chorda_aedificator memoria_processus_windows
#
# <titulus> = probationes/probatio_<titulus>.c; <bibliotheca> =
# lib/<bibliotheca>.c. Clausura MANU datur: aedilis (qui clausuras
# derivat) in Windows nondum aedificatur - hoc scriptum pons est donec
# cursor verus (compile_tests.sh) huc portetur.
#
# Vexilla cum '-' (non '/'): Git Bash argumenta '/x' in vias vertit.
# Exitus: probationis ipsius | 2 = compilatio aut nexus fractus
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/../.." || exit 2

[ "$#" -ge 1 ] || { echo "usus: $0 <titulus> <bibliotheca>..." >&2; exit 2; }
TITULUS="$1"
shift
EX="build/porta_windows/probatio_$TITULUS"
mkdir -p "$EX"

FONTES=("probationes/probatio_$TITULUS.c")
for b in "$@"; do
    FONTES+=("lib/$b.c")
done

if ! cmd //c 'tools\windows\ambitus.bat' cl -nologo -TC -W3 \
        -D_CRT_SECURE_NO_WARNINGS -Iinclude \
        "-Fo$EX/" "-Fe$EX/probatio_$TITULUS.exe" "${FONTES[@]}" \
        > "$EX/compilatio.txt" 2>&1; then
    echo "FRACTA: compilatio aut nexus (probatio_$TITULUS):" >&2
    grep -E 'error|warning' "$EX/compilatio.txt" | head -20 >&2
    exit 2
fi
grep -E 'warning' "$EX/compilatio.txt" | head -10 >&2

"$EX/probatio_$TITULUS.exe"
