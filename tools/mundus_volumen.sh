#!/bin/bash
# tools/mundus_volumen.sh - volumen mundi ex repositorio solo: res et
# figurae (plastica), loci (apps/mundus/loci), scaenae
# (apps/scaena/loci) et persona "mushroom" (probationes/fixa/statuae).
# Personae recentes hic NON sunt: ambulator ordinarie volumen
# bibliothecae rerum legit (hoc solum per -volumen). Iterum cursum:
# solum mutata scribuntur, nihil removetur.
#
# Usus: ./tools/mundus_volumen.sh [VIA]     (ordinaria build/mundus.volumen)
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
V="${1:-build/mundus.volumen}"
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) E=.exe ;;
    *)                    E= ;;
esac
mkdir -p build

for t in plastica mundus scaena statuae; do
    [ -x "bin/$t$E" ] && continue
    echo "mundus_volumen: bin/$t deest, struitur"
    if [ -n "$E" ]; then
        ./tools/windows/instrumentum_struere.sh "$t"
    else
        "./tools/${t}_struere.sh"
    fi || { echo "mundus_volumen: bin/$t non structum"; exit 1; }
done

"bin/plastica$E" condere -volumen "$V" || exit 1
"bin/mundus$E" condere -volumen "$V" || exit 1
"bin/scaena$E" condere -volumen "$V" || exit 1
"bin/statuae$E" addere probationes/fixa/statuae/fungus.glb \
    -volumen "$V" -titulus mushroom || exit 1
echo "VOLUMEN MUNDI: $V"
