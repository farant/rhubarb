#!/bin/bash

# tools/compile_tests_fontes_generare.sh - listae fontium suite ex aedile
#
# VIA MEDIA (probatio sicca adoptionis, non adoptio): structura
# necte-omnia compile_tests.sh INTACTA manet - listae solae
# derivantur. Unio clausurarum aedilis super OMNES principales
# nexos (probationes praeter benchmark + instrumenta necte-omnia)
# -> snippet commissum quem compile_tests.sh fontat.
#
# Lineae: obiecta .c -> SOURCE_FILES, .m -> OBJC_SOURCES.
# vendor/ = linea propria compile_tests (VENDOR_SOURCES + vexilla
# venditoria); build/ = obiecta generata, nexus per-scopum
# (speculum) - ambae hic exclusae.
#
# Usus: ./tools/compile_tests_fontes_generare.sh
# Regeneratio: post bibliothecam / inclusionem / probationem novam
# (nexus fractus clamat - lista stala numquam tacite mentitur).

set -u
# Ordinatio LOCO immunis: fructus OCTETIM confertur (-probare infra).
export LC_ALL=C
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR/.."

# -probare: derivare et CONFERRE, nihil scribere (porta vetustatis).
# Exitus: 0 = recens, 1 = rancidum.
#
# Manifestum hoc SUITE RADICIS totam regit, et - dissimile
# manifestis amalgamatis, quae portam suam 2026-08-20 acceperunt -
# nulla porta id custodiebat. Classis eadem: artificium generatum,
# commissum, a nemine revisum. Derivatio hic PURE ordinata est
# (unio sorted ex aedile), ergo confertio nuda sufficit - nulla
# praelatio, nullum signum temporis.
PROBARE=0
for arg in "$@"; do
    case "$arg" in
        -probare) PROBARE=1 ;;
        *) echo "usus: compile_tests_fontes_generare.sh [-probare]" >&2
           exit 2 ;;
    esac
done

EXITUS="compile_tests_fontes_generata.sh"

if [ ! -x bin/aedilis ]; then
    ./tools/aedilis_struere.sh || exit 1
fi

TEMPORARIUM=$(mktemp)
PARTES=$(mktemp -d)
trap 'rm -rf "$TEMPORARIUM" "$PARTES"' EXIT

# clausurae (fabrica T6): manifestum unum per principale ->
# build/fabrica/clausurae/compile_tests/ (ingressus 'manifesta' actionis
# memorabilis); vacuatum ante cursum
CLAUSURAE="build/fabrica/clausurae/compile_tests"
rm -rf "$CLAUSURAE"
mkdir -p "$CLAUSURAE"

# PLURES (2026-10-22): aedilis UNO processu pro fontibus omnibus
# (bin/aedilis --plures) - olim CCCLXXXI processus (~XXXV s calide,
# ~XXXVIII s frigide in porta generata); nunc ~II.V s calide, ~XIII s
# frigide. Effusio et manifesta octetim eadem (praeter tempus
# 'generatum'), ordine listae.
LISTA="$(mktemp)"
for f in probationes/probatio_*.c \
         tools/generare.c tools/capsula_generare.c \
         instrumenta/nuntium_schema_generare.c; do
    case "$f" in *_benchmark.c) continue ;; esac
    printf '%s\n' "$f" >> "$LISTA"
done
if ! ./bin/aedilis --enumerare --plures "$LISTA" \
        --thesaurus build/aedilis/obiecta --manifesta "$CLAUSURAE" \
        >> "$TEMPORARIUM"; then
    rm -f "$LISTA"
    echo "compile_tests_fontes_generare: derivatio fracta (vide AEDILIS RECUSAT supra)" >&2
    exit 1
fi

UNIO_C=$(sort -u "$TEMPORARIUM" | awk '!/^build\// && !/^vendor\// && /\.c$/')
UNIO_M=$(sort -u "$TEMPORARIUM" | awk '!/^build\// && !/^vendor\// && /\.m$/')

# INDEX CUIUSQUE HOSPITIS (tools/fontes_hospitum.sh): pars communis +
# additamenta. Hospes praesens supra derivatus est (cum manifestis);
# ceteri per --varians, sine manifestis; macos extra macOS ex indice
# exstante servatur (fontes .m oraculum clang cum SDK macOS requirunt).
. tools/fontes_hospitum.sh
HOSPES="$(fontes_hospes_praesens)"
mkdir -p "$PARTES/c" "$PARTES/m"
for hospes in $FONTES_HOSPITES; do
    if [ "$hospes" = "$HOSPES" ]; then
        printf '%s\n' "$UNIO_C" | sed '/^$/d' > "$PARTES/c/$hospes"
        printf '%s\n' "$UNIO_M" | sed '/^$/d' > "$PARTES/m/$hospes"
        continue
    fi
    if ! fontes_computabilis "$hospes"; then
        if    ! fontes_ex_plagula "$EXITUS" SOURCE_FILES "$hospes" \
                    > "$PARTES/c/$hospes" \
           || ! fontes_ex_plagula "$EXITUS" OBJC_SOURCES "$hospes" \
                    > "$PARTES/m/$hospes"; then
            rm -f "$LISTA"
            echo "compile_tests_fontes_generare: pars $hospes hic computari nequit et $EXITUS deest" >&2
            exit 1
        fi
        continue
    fi
    if ! ./bin/aedilis --enumerare --plures "$LISTA" \
            --thesaurus build/aedilis/obiecta \
            --varians "$(fontes_varians "$hospes")" \
            > "$PARTES/crudum"; then
        rm -f "$LISTA"
        echo "compile_tests_fontes_generare: derivatio fracta (hospes $hospes)" >&2
        exit 1
    fi
    sort -u "$PARTES/crudum" \
        | awk '!/^build\// && !/^vendor\// && /\.c$/' > "$PARTES/c/$hospes"
    sort -u "$PARTES/crudum" \
        | awk '!/^build\// && !/^vendor\// && /\.m$/' > "$PARTES/m/$hospes"
done
rm -f "$LISTA"

if [ -z "$UNIO_C" ]; then
    echo "compile_tests_fontes_generare: unio vacua - recusatum" >&2
    exit 1
fi

# obiecta plana (build/<basis>.o) - collisio basium obiectum prius
# tacite obrueret; recusa clare
DUPLICATA=$(printf '%s\n%s\n' "$UNIO_C" "$UNIO_M" \
    | awk -F/ 'NF { print $NF }' | sort | uniq -d)
if [ -n "$DUPLICATA" ]; then
    echo "compile_tests_fontes_generare: bases obiectorum collidunt:" >&2
    echo "$DUPLICATA" >&2
    exit 1
fi

DESTINATIO="$EXITUS"
# FABRICA_SCRIPTURA (iudex fabricae): fragmentum in scripturam, arbor
# intacta
if [ -n "${FABRICA_SCRIPTURA:-}" ] && [ "$PROBARE" -eq 0 ]; then
    DESTINATIO="$FABRICA_SCRIPTURA/$EXITUS"
fi
if [ "$PROBARE" -eq 1 ]; then
    DESTINATIO="$TEMPORARIUM.novum"
    trap 'rm -rf "$TEMPORARIUM" "$TEMPORARIUM.novum" "$PARTES"' EXIT
fi

{
    echo "# $EXITUS - GENERATUM AB AEDILE - NE MANU EDITES"
    echo "# unio clausurarum omnium principalium suite (necte-omnia)"
    echo "# regeneratio: ./tools/compile_tests_fontes_generare.sh"
    fontes_tabulam_scribere SOURCE_FILES "$PARTES/c"
    fontes_tabulam_scribere OBJC_SOURCES "$PARTES/m"
} > "$DESTINATIO"

if [ "$PROBARE" -eq 1 ]; then
    if [ ! -f "$EXITUS" ]; then
        echo "compile_tests_fontes_generare: RANCIDUM - $EXITUS deest"
        exit 1
    fi
    if cmp -s "$DESTINATIO" "$EXITUS"; then
        echo "compile_tests_fontes_generare: recens"
        exit 0
    fi
    echo "compile_tests_fontes_generare: RANCIDUM - $EXITUS derivationi non congruit"
    diff "$EXITUS" "$DESTINATIO" | grep -E '^[<>]' | head -8
    echo "  regenera: ./tools/compile_tests_fontes_generare.sh"
    exit 1
fi

echo "$EXITUS scriptum ($(echo "$UNIO_C" | wc -l | tr -d ' ') C + $(echo "$UNIO_M" | wc -l | tr -d ' ') ObjC)"
