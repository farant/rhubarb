#!/bin/bash

# tools/silva_fontes_generare.sh - snippets RADIX_FONTES launcher-orum
# silvae OMNIUM (via media; exemplar compile_tests_fontes_generare)
#
# Cur non fontes_generare.sh directe: scopus derivationis rectus =
# principalia + silva/fontes/*.c GLOB. Clausurae principalium modulos
# novos non semper vident (lectio silva_annotationes 2026-07-21:
# modulum quod nemo adhuc includit launcher-i tamen per globum
# compilant), et expansio globi in mandato insculpto CONGELAT (arbor/
# auspex/generare/lustrum listas expansas sine modulis novis ferebant).
# Hic scriptor globum tempore currendi expandit; principalia in linea
# "# principalia:" cuiusque snippet perstant.
#
# Usus: ./tools/silva_fontes_generare.sh    (omnia regenerat)

set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR/.."

if [ ! -x bin/aedilis ]; then
    ./tools/aedilis_struere.sh || exit 1
fi

mkdir -p silva/build

# clausurae (fabrica T6): manifestum unum per radicem DISTINCTAM ->
# build/fabrica/clausurae/silva/ (ingressus 'manifesta' actionis
# memorabilis). Derivatio quoque semel per radicem: globus
# silva/fontes/*.c omnibus fragmentis communis est (XXII x XXV
# derivationes eaedem olim, ~CCXXXVIII s).
clausurae="build/fabrica/clausurae/silva"
rm -rf "$clausurae"
mkdir -p "$clausurae"
promptuarium="silva/build/fontes_promptuarium.$$"
mkdir -p "$promptuarium"
trap 'rm -rf "$promptuarium"' EXIT

# exitus aedilis radicis (obiecta) - semel derivatus, deinde e
# promptuario; manifestum simul scriptum
# derivare <scopus> <hospes>: hospes praesens manifestum scribit ut ante;
# ceteri per --varians, sine manifesto (tools/fontes_hospitum.sh)
. tools/fontes_hospitum.sh
HOSPES="$(fontes_hospes_praesens)"
derivare() {
    local clavis
    clavis="$(echo "$1" | sed 's|/|__|g').$2"
    if [ ! -f "$promptuarium/$clavis" ]; then
        if [ "$2" = "$HOSPES" ]; then
            if ! ./bin/aedilis "$1" --enumerare --thesaurus build/aedilis/obiecta \
                    --manifestum "$clausurae/$(echo "$1" | sed 's|/|__|g').stml" \
                    > "$promptuarium/$clavis.nov"; then
                return 1
            fi
        else
            if ! ./bin/aedilis "$1" --enumerare --thesaurus build/aedilis/obiecta \
                    --varians "$(fontes_varians "$2")" \
                    > "$promptuarium/$clavis.nov"; then
                return 1
            fi
        fi
        mv "$promptuarium/$clavis.nov" "$promptuarium/$clavis"
    fi
    cat "$promptuarium/$clavis"
}

for snip in silva/*_fontes_generata.sh; do
    principalia="$(sed -n 's/^# principalia: //p' "$snip")"
    if [ -z "$principalia" ]; then
        # migratio: argumenta ex mandato vetere, fontes/* exuta
        principalia="$(sed -n '2s/^# regeneratio: [^ ]* [^ ]* //p' "$snip" \
            | tr ' ' '\n' | grep -v '^silva/fontes/' | grep -v '^$' \
            | tr '\n' ' ')"
    fi
    if [ -z "${principalia// /}" ]; then
        echo "silva_fontes_generare: principalia non inventa in $snip - recusatum" >&2
        exit 1
    fi

    # derivatio EXTRA fistulas - exitus aedilis numquam absorbetur
    # (lectio: $() fistulatum truncare tacite potest)
    acc="silva/build/fontes_acc.$$"
    partes="$promptuarium/partes"
    rm -rf "$partes"
    mkdir -p "$partes"
    for hospes in $FONTES_HOSPITES; do
        if ! fontes_computabilis "$hospes"; then
            if ! fontes_ex_plagula "$snip" RADIX_FONTES "$hospes" \
                    > "$partes/$hospes"; then
                echo "silva_fontes_generare: pars $hospes ex $snip legi nequit" >&2
                exit 1
            fi
            continue
        fi
        : > "$acc"
        for scopus in $principalia silva/fontes/*.c; do
            if ! derivare "$scopus" "$hospes" >> "$acc"; then
                echo "silva_fontes_generare: derivatio fracta in $scopus ($snip, hospes $hospes)" >&2
                rm -f "$acc"
                exit 1
            fi
        done
        awk '/^lib\/.*\.c$/ { sub(/^lib\//,""); sub(/\.c$/,""); print }' \
            "$acc" | LC_ALL=C sort -u > "$partes/$hospes"
        rm -f "$acc"
    done
    lista="$(cat "$partes/$HOSPES")"
    if [ -z "$lista" ]; then
        echo "silva_fontes_generare: derivatio vacua ($snip) - recusatum" >&2
        exit 1
    fi

    # FABRICA_SCRIPTURA (iudex): fragmentum in scripturam, arbor intacta
    destinatio="$snip"
    if [ -n "${FABRICA_SCRIPTURA:-}" ]; then
        destinatio="$FABRICA_SCRIPTURA/$snip"
        mkdir -p "$(dirname "$destinatio")"
    fi
    {
        echo "# $(basename "$snip") - GENERATUM AB AEDILE - NE MANU EDITES"
        echo "# regeneratio: ./tools/silva_fontes_generare.sh"
        echo "# principalia: $principalia"
        fontes_tabulam_scribere RADIX_FONTES "$partes"
    } > "$destinatio"
    echo "$snip scriptum ($(echo "$lista" | wc -l | tr -d ' ') fontes)"
done
