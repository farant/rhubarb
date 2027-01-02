#!/bin/bash
# tegumentum.sh - picturae linearum ut aurum in tegumento libri
#
# Usus:
#   ./tegumentum.sh                       drawings of the asset folder
#   ./tegumentum.sh ~/Downloads/x.png     this drawing first
#   ./tegumentum.sh a.png b.png c.png     several, V goes through them
#   ./tegumentum.sh x.png -liber 1        on the Japanese binder
#   ./tegumentum.sh x.png -lineare        starts with outlines
#
# Black lines on white paper, PNG or JPEG. Save the picture again and
# press R: the binder reads it anew.
#
# Own tables: put NAME-color.png (and NAME-normal.png,
# NAME-roughness.png if you have them, all of one size) into
# rhubarb-assets/assets__communia/scidulae/mensae; T shows them.
#
# Own papers for the inside of the covers: NAME.png, upright 4:5, into
# rhubarb-assets/assets__communia/scidulae/chartae; P shows them while
# the binder is open.
#
#   V  other drawing        F  solid gold or outlines
#   Tab  other binder       T  other table         P  other paper
#   mouse  turns and tilts the book in the light
#   1 2  ink    3 4  specks    5 6  outline    7 8  depth    0  reset
#   R  read again           Q  quit
set -u
SEDES="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ARGUMENTA=()
while [ $# -gt 0 ]; do
    case "$1" in
        -h|-usus|--help)
            sed -n '4,26s/^# \{0,1\}//p' "${BASH_SOURCE[0]}"; exit 0 ;;
        -lineare|-occulta|-fixus)
            ARGUMENTA+=("$1") ;;
        -*)
            [ $# -ge 2 ] || { echo "tegumentum: $1 ?" >&2; exit 2; }
            ARGUMENTA+=("$1" "$2"); shift ;;
        *)
            [ -f "$1" ] || { echo "tegumentum: no such picture: $1" >&2
                exit 2; }
            ARGUMENTA+=(-pictura
                "$(cd "$(dirname "$1")" && pwd)/$(basename "$1")") ;;
    esac
    shift
done
cd "$SEDES" || exit 1
BIN=bin/scidularium
[ -x "$BIN" ] || BIN=bin/scidularium.exe
# fontes novi: programma refice (solum in Mac; in Windows per ordinem)
if [ ! -x "$BIN" ] || { [ "$BIN" = bin/scidularium ] \
    && [ -n "$(find tools/scidularium.c lib/scidularium_*.c lib/typarium.c \
        include/scidularium_*.h -newer "$BIN" 2>/dev/null | head -1)" ]; }
then
    echo "building the binder first, one or two minutes..."
    ./tools/scidularium_struere.sh || exit 1
fi
exec "$BIN" -tempta ${ARGUMENTA[@]+"${ARGUMENTA[@]}"}
