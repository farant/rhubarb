#!/bin/bash

# officina/cursor_windows.sh - 'cursor' in Windows nativo (officina M6
# II.7a, decretum D5): programma quodque ut PROLES interpretis currit,
# termino a parente tento (interpretare -cursus). officina/cursor.sh
# huc in Windows transit; cursor.c POSIX immutatus manet.
#
# Usus: ./officina/cursor.sh [-mora n] -plagula <via> [-plagula <via>...]
#
# In Windows SOLUM hoc: mundus lib/ totus (cursus plenus, -sola,
# -porta, -enumerare, -census) bibliothecas domus interpretatas
# poscit, quae ibi nondum sunt (decretum A, planum proprium) - quaeque
# optio talis NOMINATIM recusatur, exitus 2.

set -u
OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
cd "$RADIX_DIR" || exit 2

declare -a ARGUMENTA=()
declare -a PLAGULAE=()
while [ $# -gt 0 ]; do
    case "$1" in
        -plagula)
            [ $# -ge 2 ] || { echo "cursor: -plagula viam poscit" >&2; exit 2; }
            PLAGULAE+=("$2"); shift 2 ;;
        -mora)
            [ $# -ge 2 ] || { echo "cursor: -mora numerum poscit" >&2; exit 2; }
            ARGUMENTA+=("-mora" "$2"); shift 2 ;;
        *)
            echo "cursor: in Windows optio non sustinetur: $1" >&2
            echo "  (solum -plagula <via> et -mora <n>: mundus lib/ totus" >&2
            echo "  bibliothecas domus interpretatas poscit - decretum A)" >&2
            exit 2 ;;
    esac
done
if [ "${#PLAGULAE[@]}" -eq 0 ]; then
    echo "cursor: in Windows cursus plenus non sustinetur" >&2
    echo "  (usus: cursor.sh [-mora n] -plagula <via>...; mundus lib/" >&2
    echo "  totus bibliothecas domus interpretatas poscit - decretum A)" >&2
    exit 2
fi

BIN="officina/build/windows/interpretare.exe"
[ -x "$BIN" ] || ./officina/windows_struere.sh interpretare >&2 || exit 2
exec "$BIN" "${ARGUMENTA[@]}" -cursus "${PLAGULAE[@]}"
