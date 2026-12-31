#!/bin/bash
# tools/commentarius_pagina_generare.sh - pagina temporum (bin/commentarius
# pagina) ex tools/commentarius_pagina.html in lib/commentarius_pagina.c
#
# Pagina una est, sine rebus externis; in binario manet, ne instrumentum
# arborem fontium quaerat. Fons virgulas duplices et obliquas retro non
# habet (HTML et JS virgulis simplicibus scribuntur): litterae C nihil
# mutant.
#
# Sub FABRICA_SCRIPTURA exitus in scripturam iudicis scribitur, arbor
# intacta.
#
# Usus: ./tools/commentarius_pagina_generare.sh            # scribit
#       ./tools/commentarius_pagina_generare.sh -probare   # recens? 0/1
set -u
export LC_ALL=C
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
FONS="tools/commentarius_pagina.html"
EXITUS="lib/commentarius_pagina.c"
PROBARE=0
case "${1:-}" in
    "") ;;
    -probare) PROBARE=1 ;;
    *) echo "usus: commentarius_pagina_generare.sh [-probare]" >&2; exit 2 ;;
esac
if grep -q '["\\]' "$FONS" || grep -q '[^ -~]' "$FONS"; then
    echo "commentarius_pagina: $FONS signa vetita habet (duplices," \
        "obliqua retro, non ASCII)" >&2
    exit 1
fi
NOVUM="$(mktemp)" || exit 2
trap 'rm -f "$NOVUM"' EXIT
awk '
BEGIN {
    print "/* GENERATUM ex tools/commentarius_pagina.html per tools/commentarius_pagina_generare.sh - NE MANU MUTES */"
    print "#include \"commentarius_pagina.h\""
    print ""
    print "constans character* constans COMMENTARII_PAGINA[] = {"
}
{
    s = $0
    while (length(s) > 64) {
        print "    \"" substr(s, 1, 64) "\","
        s = substr(s, 65)
    }
    print "    \"" s "\\n\","
}
END { print "    NIHIL"; print "};" }
' "$FONS" > "$NOVUM" || exit 2
if [ "$PROBARE" = 1 ]; then
    cmp -s "$NOVUM" "$EXITUS" || {
        echo "commentarius_pagina: $EXITUS vetus est" >&2; exit 1; }
    exit 0
fi
if [ -n "${FABRICA_SCRIPTURA:-}" ]; then
    EXITUS="$FABRICA_SCRIPTURA/$EXITUS"
    mkdir -p "$(dirname "$EXITUS")" || exit 2
fi
cp "$NOVUM" "$EXITUS"
