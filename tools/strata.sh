#!/bin/bash
# tools/strata.sh - porta 'strata': quis modulus machinae ludorum quem
# includat (strata.stml; iudex lib/strata.c; gradus II consilii Ginger
# Ale). Idem mandatum in Mac, Linux et Windows (Git Bash).
#
# Cadit ubi modulus stratum superius includit, modulum non declaratum
# includit, familiam supellectilis sine utitur= includit, aut ubi
# exceptio, usus, modulus declaratus nulli rei verae respondet. Via,
# linea, moduli ambo et strata ambo nominantur.
#
# bin/strata deest aut fontibus suis vetustius est: prius struitur (in
# Windows per tools/windows/instrumentum_struere.sh).
#
# Lineae #include solae iudicium mutant, et strata.stml: ergo omni
# plagulae include/ et lib/ debetur. Iudicium ipsum infra I s.
#
# Usus: ./tools/strata.sh [-radix DIR] [-machina]
# Exitus: 0 strata servantur | 1 vitia (nominata) | 2 nihil iudicatum
# <porta titulus="strata" genus="praeiudicium" tegit="strata.stml strata.canon docs/ginger-ale.md include/* lib/*.c lib/*.m lib/*.h tools/ambulator.c tools/strata.sh tools/strata_struere.sh" currit="tools/strata.c"/>
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        BINARIUM="bin/strata.exe"
        STRUERE="./tools/windows/instrumentum_struere.sh strata" ;;
    *)
        BINARIUM="bin/strata"
        STRUERE="./tools/strata_struere.sh" ;;
esac

vetus=0
[ -x "$BINARIUM" ] || vetus=1
for f in tools/strata.c lib/strata.c include/strata.h \
    lib/unitates_arboris.c include/unitates.h; do
    # aequalitas quoque vetus est (eodem secundo)
    if ! [ "$BINARIUM" -nt "$f" ]; then vetus=1; fi
done
if [ "$vetus" -eq 1 ]; then
    # binarium vetus numquam pro novo iudicat
    rm -f "$BINARIUM"
    $STRUERE >&2 || { echo "strata: structura fracta" >&2; exit 2; }
fi
exec "$BINARIUM" "$@"
