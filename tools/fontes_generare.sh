#!/bin/bash

# tools/fontes_generare.sh - snippet RADIX_FONTES ex aedile
# (generice - pro scriptis instrumentorum quae listas manuales
# bibliothecarum ferunt; exemplar primum: aedilis_struere.sh ipse,
# se-hospitans)
#
# Usus: ./tools/fontes_generare.sh <exitus.sh> <fons.c> [...]
#
# Clausurae scoporum uniuntur, obiecta lib/*.c ad bases nudantur,
# snippet fons-abile emittitur. Snippet COMMITTITUR - consumptor
# eum fontat sine aedile praesente (ovum bootstrap fractum);
# regeneratio bin/aedilis requirit.

set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR/.."

if [ $# -lt 2 ]; then
    echo "usus: fontes_generare.sh <exitus.sh> <fons.c> [...]" >&2
    exit 1
fi
exitus="$1"
shift

if [ ! -x bin/aedilis ]; then
    ./tools/aedilis_struere.sh || exit 1
fi

# clausurae (fabrica T6): manifestum unum per radicem, ut iudex
# ingressus fragmenti VEROS sigillet (actio memorabilis). Directorium
# ante cursum vacuatur - radix ablata manifestum suum non relinquit.
clausurae="build/fabrica/clausurae/$(echo "${exitus%.sh}" | sed 's|/|__|g')"
rm -rf "$clausurae"
mkdir -p "$clausurae"

# index cuiusque hospitis (tools/fontes_hospitum.sh): hospes praesens
# manifesta scribit ut ante; ceteri per --varians, sine manifestis;
# qui hic computari nequit (macos extra macOS) ex indice exstante
. tools/fontes_hospitum.sh
HOSPES="$(fontes_hospes_praesens)"
partes="$(mktemp -d)"
trap 'rm -rf "$partes"' EXIT
for hospes in $FONTES_HOSPITES; do
    if ! fontes_computabilis "$hospes"; then
        if ! fontes_ex_plagula "$exitus" RADIX_FONTES "$hospes" \
                > "$partes/$hospes"; then
            echo "fontes_generare: pars $hospes hic computari nequit et $exitus deest" >&2
            exit 1
        fi
        continue
    fi
    for scopus in "$@"; do
        if [ "$hospes" = "$HOSPES" ]; then
            ./bin/aedilis "$scopus" --enumerare --thesaurus build/aedilis/obiecta \
                --manifestum "$clausurae/$(echo "$scopus" | sed 's|/|__|g').stml" \
                || exit 1
        else
            ./bin/aedilis "$scopus" --enumerare --thesaurus build/aedilis/obiecta \
                --varians "$(fontes_varians "$hospes")" || exit 1
        fi
    done | awk '/^lib\/.*\.c$/ { sub(/^lib\//,""); sub(/\.c$/,""); print }' \
         | LC_ALL=C sort -u > "$partes/$hospes"
    if [ "${PIPESTATUS[0]}" -ne 0 ]; then
        echo "fontes_generare: derivatio fracta (hospes $hospes)" >&2
        exit 1
    fi
done
lista="$(cat "$partes/$HOSPES")"
if [ -z "$lista" ]; then
    echo "fontes_generare: derivatio vacua - recusatum" >&2
    exit 1
fi

# FABRICA_SCRIPTURA (iudex fabricae): fragmentum in scripturam, arbor
# intacta; clausurae tamen in build/ (status aedificationis, non arbor)
destinatio="$exitus"
if [ -n "${FABRICA_SCRIPTURA:-}" ]; then
    destinatio="$FABRICA_SCRIPTURA/$exitus"
    mkdir -p "$(dirname "$destinatio")"
fi

# scriptura SOLUM si contentum mutatum (2026-10-02): rescriptio omni
# cursu mtime fragmenti renovabat - structores qui per mtime iudicant
# (aedilis_struere.sh fragmentum suum fontat) semper relinkabant
novum="$destinatio.novum.$$"
{
    echo "# $(basename "$exitus") - GENERATUM AB AEDILE - NE MANU EDITES"
    echo "# regeneratio: ./tools/fontes_generare.sh $exitus $*"
    fontes_tabulam_scribere RADIX_FONTES "$partes"
} > "$novum"
if cmp -s "$novum" "$destinatio"; then
    rm -f "$novum"
else
    mv -f "$novum" "$destinatio"
fi

echo "$exitus scriptum ($(echo "$lista" | wc -l | tr -d ' ') fontes)"
