#!/bin/bash
# tools/heroes_infigere.sh - heroes/*.stml -> lib/heroes_infixi.c
# (GENERATUM; plagulae figurarum in binario ludi, include/heroes_infixi.h).
# Versus quisque chorda una manet: differentia legi potest. Sub
# FABRICA_SCRIPTURA exitus in scripturam iudicis scribitur (viae
# eaedem), arbor intacta.
#
# Usus: ./tools/heroes_infigere.sh
set -u
export LC_ALL=C
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
RADIX="${FABRICA_SCRIPTURA:-.}"
EXITUS="$RADIX/lib/heroes_infixi.c"
mkdir -p "$RADIX/lib" || exit 2
awk '
    BEGIN {
        print "/* GENERATUM a tools/heroes_infigere.sh ex heroes/NAME.stml - noli manu mutare */"
        print "#include \"heroes_infixi.h\"\n"
    }
    FNR == 1 {
        if (n) { print "    NIHIL\n};\n" }
        t = FILENAME; sub(/^.*\//, "", t); sub(/\.stml$/, "", t)
        tituli[n++] = t
        print "hic_manens constans character* constans _" t "[] = {"
    }
    {
        sub(/\r$/, ""); gsub(/\\/, "\\\\"); gsub(/"/, "\\\"")
        print "    \"" $0 "\\n\","
    }
    END {
        if (!n) { exit 2 }
        print "    NIHIL\n};\n"
        print "hic_manens constans HerosInfixus HEROES[] = {"
        for (k = 0; k < n; k++) { print "    { \"" tituli[k] "\", _" tituli[k] " }," }
        print "    { NIHIL, NIHIL }\n};\n"
        print "constans HerosInfixus*\nheroes_infixi (vacuum)\n{\n    redde HEROES;\n}"
    }
' heroes/*.stml > "$EXITUS.tmp" && mv "$EXITUS.tmp" "$EXITUS"
