#!/bin/bash
# tools/bibliotheca_rerum.sh - res extra git contra indicem
# (bibliotheca_rerum.stml): quid absit, quid mutatum sit, quid non
# inscriptum sit. Idem mandatum in Mac, Linux et Windows (Git Bash).
#
# PORTA NON EST: res in machina quaque adesse non debent.
#
# Usus: ./tools/bibliotheca_rerum.sh [probare|enumerare] [optiones]
#       (sine mandato: probare)
# Exitus: 0 sana | 1 vitia (nominata) | 2 nihil iudicatum
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        BINARIUM="bin/bibliotheca_rerum.exe"
        STRUERE="./tools/windows/instrumentum_struere.sh bibliotheca_rerum" ;;
    *)
        BINARIUM="bin/bibliotheca_rerum"
        STRUERE="./tools/bibliotheca_rerum_struere.sh" ;;
esac

vetus=0
for f in tools/bibliotheca_rerum.c lib/bibliotheca_rerum.c \
    lib/bibliotheca_rerum_index.c include/bibliotheca_rerum.h \
    include/bibliotheca_rerum_index.h; do
    if ! [ "$BINARIUM" -nt "$f" ]; then vetus=1; fi
done
if [ "$vetus" -eq 1 ]; then
    rm -f "$BINARIUM"
    $STRUERE >&2 || {
        echo "bibliotheca_rerum: structura fracta" >&2; exit 2; }
fi
[ $# -gt 0 ] || set -- probare
exec "$BINARIUM" "$@"
