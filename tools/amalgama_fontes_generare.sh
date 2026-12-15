#!/bin/bash

# tools/amalgama_fontes_generare.sh - listae amalgamatoris ex aedile
#
# AMALGAMA Phasis C: quattuor ordines plagularum manifesti
# (CAPITA_VENDICATA / CORPORA_VENDICATA / CAPITA_PROPRIA /
# CORPORA_PROPRIA) ut snippet generatum emittere, quem amalgamator.c
# manualis #includet. LISTAE derivatae (aedilis), POLITICA manualis
# (fontes_politica.sh iuxta manifestum: radices, exclusa,
# servanda/excludenda per basem). Ordo capitum = topologia stabilis
# (praelatio = snippet prior aut --enumerare binarii praesentis -
# migratio byte-identica); ordo corporum = praelatio (corpora ordine
# libera - probatio permutationis Phasis 0).
#
# Usus: ./tools/amalgama_fontes_generare.sh <proiectum>
#       (proiectum: silva | tessera | officina)

set -u
# Ordinatio LOCO immunis: derivatio per sort/comm currit, et fructus
# OCTETIM confertur (porta -probare infra). Sine hoc, machinae
# duae locis diversis manifesta diversa derivare possunt et porta
# rancorem falsum clamet. (Scriptor excludendorum idem iam per
# 'LC_ALL=C sort' in loco suo facit.)
export LC_ALL=C
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR/.."

si_fracta() { echo "amalgama_fontes_generare: $1" >&2; exit 1; }

# -probare: derivare et CONFERRE, nihil scribere (porta vetustatis).
# Exitus: 0 = recens, 1 = rancidum (regeneratio debetur).
PROBARE=0
PROIECTUM=""
for arg in "$@"; do
    case "$arg" in
        -probare) PROBARE=1 ;;
        -*)       si_fracta "vexillum ignotum: $arg" ;;
        *)
            [ -z "$PROIECTUM" ] || si_fracta "proiectum bis datum"
            PROIECTUM="$arg"
            ;;
    esac
done
[ -n "$PROIECTUM" ] \
    || si_fracta "usus: amalgama_fontes_generare.sh [-probare] <proiectum>"
SEDES="$PROIECTUM/instrumenta/principalia"
POLITICA="$SEDES/fontes_politica.sh"
EXITUS="$SEDES/fontes_generata.h"
[ -f "$POLITICA" ] || si_fracta "politica deest: $POLITICA"
# shellcheck source=/dev/null
. "$POLITICA"

# Sub iudice fabricae (FABRICA_SCRIPTURA) instrumenta NON restruuntur:
# iudex nihil installat, et bin/aedilis relinkatum octetis differt
# (LC_UUID non ex contento - T6: clavis memoriae omnis fragmenti per
# cursum mutabatur). Recentia bin/aedilis ab actione sua iudicatur.
# FABRICA_AGIT (sanare, 1b T5 D3): idem - aedilis actio sua est, et
# arcus ad eam cyclum bootstrap faceret (aedilis ex amalgamate struitur)
if [ -n "${FABRICA_SCRIPTURA:-}" ] || [ -n "${FABRICA_AGIT:-}" ]; then
    [ -x bin/aedilis ] || si_fracta "bin/aedilis deest (./tools/aedilis_struere.sh)"
else
    ./tools/aedilis_struere.sh || exit 1
fi

STATIO="build/aedilis/amalgama_fontes/$PROIECTUM"
rm -rf "$STATIO"
mkdir -p "$STATIO"

# ------------------------------------------------------------------
# derivatio: unio partium + aristarum super radices politicae
# ------------------------------------------------------------------
radices > "$STATIO/radices.txt"
[ -s "$STATIO/radices.txt" ] || si_fracta "radices vacuae"
: > "$STATIO/partes.tsv"
: > "$STATIO/aristae.tsv"
# clausurae (parcum fabricae …AR15): manifestum unum per radicem, ut
# iudex ingressus VEROS catenae amalgamatoris sigillet (fontes,
# excludenda, amalgama memorabiles). Directorium ante cursum vacuatur -
# radix ablata manifestum suum non relinquit. In build/ etiam sub
# iudice (status aedificationis, non arbor).
CLAUSURAE="build/fabrica/clausurae/${PROIECTUM}__amalgama"
if [ "$PROBARE" -eq 0 ]; then
    rm -rf "$CLAUSURAE"
    mkdir -p "$CLAUSURAE"
fi
# PLURES (2026-10-22): radices omnes UNO processu aedilis, radix quaeque
# SEMEL derivata (partes et aristae ex eodem fructu) - olim duo
# processus per radicem sine thesauro (silva XXIII radices: ~XX s ->
# ~I.VI s). Partes, aristae, manifesta octetim eadem (praeter tempus
# 'generatum').
if [ "$PROBARE" -eq 0 ]; then
    ./bin/aedilis --plures "$STATIO/radices.txt" \
        --partes --partes-ad "$STATIO/partes.tsv" \
        --aristae --aristae-ad "$STATIO/aristae.tsv" \
        --manifesta "$CLAUSURAE" \
        || si_fracta "derivatio fracta (vide AEDILIS RECUSAT supra)"
else
    ./bin/aedilis --plures "$STATIO/radices.txt" \
        --partes --partes-ad "$STATIO/partes.tsv" \
        --aristae --aristae-ad "$STATIO/aristae.tsv" \
        || si_fracta "derivatio fracta (vide AEDILIS RECUSAT supra)"
fi
# postcondicio clausurarum: manifestum per radicem. Directorium vacuum
# (aedilis vexillum tacite neglegens) nihil sigillaret - memoria
# fabricae semper congrueret, tacite falsa
if [ "$PROBARE" -eq 0 ]; then
    NUMERUS_MANIFESTORUM=$(find "$CLAUSURAE" -name '*.stml' | wc -l | tr -d ' ')
    NUMERUS_RADICUM=$(wc -l < "$STATIO/radices.txt" | tr -d ' ')
    [ "$NUMERUS_MANIFESTORUM" = "$NUMERUS_RADICUM" ] \
        || si_fracta "clausurae incompletae: $NUMERUS_MANIFESTORUM manifesta pro $NUMERUS_RADICUM radicibus ($CLAUSURAE)"
fi
sort -u "$STATIO/aristae.tsv" > "$STATIO/aristae_unicae.tsv"

# copiae (exclusa politicae + latina = linea mechanismi)
_purgare() {
    while IFS= read -r v; do
        [ "$v" = "include/latina.h" ] && continue
        exclusa_est "$v" && continue
        echo "$v"
    done
}
awk -F'\t' '$1=="C" { print $2 }' "$STATIO/partes.tsv" | sort -u \
    | _purgare > "$STATIO/capita.txt"
{ awk -F'\t' '$1=="O" { print $2 }' "$STATIO/partes.tsv"
  cat "$STATIO/radices.txt"; } | sort -u \
    | _purgare > "$STATIO/corpora.txt"

# ------------------------------------------------------------------
# VARIANTES HOSPITUM (officina M6 I.2). aedilis variantem HOSPITIS
# PRAESENTIS derivat (lib/x_macos.c in macOS, lib/x_posix.c in Linux),
# ergo manifestum per hospitem differret et amalgama commissa in
# hospite altero rancida esset. Politica quae 'hospites_amalgamatis'
# definit (e.g. "macos linux") sorores poscit: cuique corpori cum
# suffixo variantis additur varians quam QUISQUE hospes nominatus
# eligeret - eadem regula ac aedilis (<variantes> in aedilis.stml:
# attributum nomine hospitis, alioquin praelatio; prima plagula quae
# exstat vincit). Unio eadem ex utroque hospite; amalgamator sorores
# sub custodibus praeprocessoris emittit (silva_amalgama.c). Politica
# sine 'hospites_amalgamatis' (silva, tessera) = nihil additur.
# ------------------------------------------------------------------
_praelatio_hospitis() {  # $1 = hospes -> suffixa variantium, ordine
    local linea valor
    linea="$(grep -m1 '<variantes ' aedilis.stml)"
    [ -n "$linea" ] || si_fracta "<variantes> in aedilis.stml deest"
    valor="$(printf '%s\n' "$linea" | sed -n "s/.* $1=\"\([^\"]*\)\".*/\1/p")"
    if [ -z "$valor" ]; then
        valor="$(printf '%s\n' "$linea" | sed -n 's/.* praelatio="\([^"]*\)".*/\1/p')"
    fi
    [ -n "$valor" ] || si_fracta "praelatio variantium pro '$1' non lecta"
    echo "$valor"
}
if command -v hospites_amalgamatis >/dev/null 2>&1; then
    OMNES_VARIANTES="macos linux windows posix"
    : > "$STATIO/sorores.txt"
    while IFS= read -r v; do
        stirps=""
        for s in $OMNES_VARIANTES; do
            case "$v" in
                *"_$s.c") stirps="${v%_"$s".c}" ;;
            esac
        done
        [ -n "$stirps" ] || continue
        for h in $(hospites_amalgamatis); do
            for s in $(_praelatio_hospitis "$h"); do
                if [ -f "${stirps}_$s.c" ]; then
                    echo "${stirps}_$s.c" >> "$STATIO/sorores.txt"
                    break
                fi
            done
        done
    done < "$STATIO/corpora.txt"
    cat "$STATIO/corpora.txt" "$STATIO/sorores.txt" | sort -u \
        > "$STATIO/corpora_cum_sororibus.txt"
    mv "$STATIO/corpora_cum_sororibus.txt" "$STATIO/corpora.txt"
fi

# fissio vendicata/propria (propria = sub directorio proiecti)
grep    "^$PROIECTUM/" "$STATIO/capita.txt"  > "$STATIO/cp.txt" || true
grep -v "^$PROIECTUM/" "$STATIO/capita.txt"  > "$STATIO/cv.txt" || true
grep    "^$PROIECTUM/" "$STATIO/corpora.txt" > "$STATIO/op.txt" || true
grep -v "^$PROIECTUM/" "$STATIO/corpora.txt" > "$STATIO/ov.txt" || true

# ------------------------------------------------------------------
# praelatio ordinis: snippet prior si adest, alioquin --enumerare
# binarii amalgamatoris praesentis (semen migrationis)
# ------------------------------------------------------------------
if [ -f "$EXITUS" ]; then
    awk -F'"' '
        /CAPITA_VENDICATA\[\]/  { s = "CV" }
        /CORPORA_VENDICATA\[\]/ { s = "OV" }
        /CAPITA_PROPRIA\[\]/    { s = "CP" }
        /CORPORA_PROPRIA\[\]/   { s = "OP" }
        s != "" && /^    \{ "/ { print s "\t" $2 }
    ' "$EXITUS" > "$STATIO/praelatio.tsv"
else
    BINARIUM="$PROIECTUM/build/amalgamator"
    [ -x "$BINARIUM" ] \
        || si_fracta "praelatio deest: nec $EXITUS nec $BINARIUM (curre $PROIECTUM/amalgamare.sh prius)"
    "$BINARIUM" --enumerare > "$STATIO/praelatio.tsv" \
        || si_fracta "--enumerare fractum"
fi
for g in CV OV CP OP; do
    awk -F'\t' -v g="$g" '$1==g { print $2 }' \
        "$STATIO/praelatio.tsv" > "$STATIO/praelatio_$g.txt"
done

# candidati ordinati: praelatio (in copia) primum, novi sorted post
_candidati() {  # $1 = copia.txt, $2 = praelatio.txt
    awk 'NR==FNR { copia[$0]=1; next }
         ($0 in copia) && !(visa[$0]++) { print; emissa[$0]=1 }
         END { }' "$1" "$2"
    comm -23 <(sort "$1") <(sort "$2")
}

# topologia stabilis (Kahn, praelatio-prior; cyclus = fractura)
_topo() {  # $1 = candidati ordinati, $2 = aristae
    awk -F'\t' '
        NR==FNR { ordo[++n]=$0; in_copia[$0]=1; next }
        ($1 in in_copia) && ($2 in in_copia) {
            dep[$1] = dep[$1] SUBSEP $2 }
        END {
            numerus_emissorum = 0
            while (numerus_emissorum < n) {
                progressus = 0
                for (i = 1; i <= n; i++) {
                    c = ordo[i]
                    if (emissum[c]) continue
                    paratum = 1
                    m = split(dep[c], ds, SUBSEP)
                    for (j = 1; j <= m; j++) {
                        if (ds[j] != "" && !emissum[ds[j]]) {
                            paratum = 0; break } }
                    if (paratum) {
                        print c; emissum[c] = 1
                        numerus_emissorum++; progressus = 1 } }
                if (!progressus) {
                    print "CYCLUS" > "/dev/stderr"; exit 1 } } }
    ' "$1" "$2"
}

_candidati "$STATIO/cv.txt" "$STATIO/praelatio_CV.txt" > "$STATIO/cv_cand.txt"
_candidati "$STATIO/cp.txt" "$STATIO/praelatio_CP.txt" > "$STATIO/cp_cand.txt"
_topo "$STATIO/cv_cand.txt" "$STATIO/aristae_unicae.tsv" > "$STATIO/cv_ordo.txt" \
    || si_fracta "cyclus in capitibus vendicatis"
_topo "$STATIO/cp_cand.txt" "$STATIO/aristae_unicae.tsv" > "$STATIO/cp_ordo.txt" \
    || si_fracta "cyclus in capitibus propriis"
_candidati "$STATIO/ov.txt" "$STATIO/praelatio_OV.txt" > "$STATIO/ov_ordo.txt"
_candidati "$STATIO/op.txt" "$STATIO/praelatio_OP.txt" > "$STATIO/op_ordo.txt"

# validatio: ordo emissionis (CV+CP) contra aristas - defensio
cat "$STATIO/cv_ordo.txt" "$STATIO/cp_ordo.txt" > "$STATIO/capita_ordo.txt"
VIOLATIONES=$(awk -F'\t' '
    NR==FNR { ordo[$0]=FNR; next }
    ($1 in ordo) && ($2 in ordo) && ordo[$2] > ordo[$1] {
        printf "  %s ante %s\n", $1, $2 }
' "$STATIO/capita_ordo.txt" "$STATIO/aristae_unicae.tsv")
[ -z "$VIOLATIONES" ] || si_fracta "ordo emissus invalidus:
$VIOLATIONES"

# ------------------------------------------------------------------
# emissio
# ------------------------------------------------------------------
_basis() { b="${1##*/}"; echo "${b%.*}"; }

_ordines_emittere() {  # $1 = ordo.txt, $2 = est_corpus, $3 = est_vendicata
    primus=1
    while IFS= read -r v; do
        [ -n "$v" ] || continue
        [ $primus -eq 1 ] || echo ","
        primus=0
        b=$(_basis "$v")
        printf '    { "%s", %s, %s, %s, %s }' \
            "$v" "$(servanda_pro "$b")" "$(excludenda_pro "$b")" \
            "$2" "$3"
    done < "$1"
    echo ""
}

{
    echo "/* fontes_generata.h - GENERATUM AB AEDILE - NE MANU EDITES"
    echo " *"
    echo " * Listae plagularum amalgamatoris ($PROIECTUM) ex clausuris"
    echo " * derivatis; politica (servanda/excludenda/exclusa) manualis in"
    echo " * fontes_politica.sh + amalgamator.c manet. Ordo capitum ="
    echo " * topologia stabilis (praelatio = emissio prior)."
    echo " * Regeneratio: ./tools/amalgama_fontes_generare.sh $PROIECTUM"
    echo " */"
    echo ""
    echo "interior constans AmalgamaPlagula CAPITA_VENDICATA[] = {"
    _ordines_emittere "$STATIO/cv_ordo.txt" FALSUM VERUM
    echo "};"
    echo ""
    echo "interior constans AmalgamaPlagula CORPORA_VENDICATA[] = {"
    _ordines_emittere "$STATIO/ov_ordo.txt" VERUM VERUM
    echo "};"
    echo ""
    echo "interior constans AmalgamaPlagula CAPITA_PROPRIA[] = {"
    _ordines_emittere "$STATIO/cp_ordo.txt" FALSUM FALSUM
    echo "};"
    echo ""
    echo "interior constans AmalgamaPlagula CORPORA_PROPRIA[] = {"
    _ordines_emittere "$STATIO/op_ordo.txt" VERUM FALSUM
    echo "};"
} > "$STATIO/fontes_generata.h.novum"

CAPITA_N=$(wc -l < "$STATIO/capita_ordo.txt" | tr -d ' ')
CORPORA_N=$(cat "$STATIO/ov_ordo.txt" "$STATIO/op_ordo.txt" | wc -l | tr -d ' ')

if [ "$PROBARE" -eq 1 ]; then
    # Scriptor hic per se IDEMPOTENS est: praelationem ex EXITU
    # commisso legit (supra), ergo arbore immota ordinem eundem
    # reddit ex CONSTRUCTIONE, non forte. Ideo confertio nuda
    # sufficit - nulla normalizatio, nullum signum temporis.
    if [ ! -f "$EXITUS" ]; then
        echo "amalgama_fontes_generare ($PROIECTUM): RANCIDUM - $EXITUS deest"
        exit 1
    fi
    if cmp -s "$STATIO/fontes_generata.h.novum" "$EXITUS"; then
        echo "amalgama_fontes_generare ($PROIECTUM): recens ($CAPITA_N capita, $CORPORA_N corpora)"
        exit 0
    fi
    echo "amalgama_fontes_generare ($PROIECTUM): RANCIDUM - $EXITUS derivationi non congruit"
    diff "$EXITUS" "$STATIO/fontes_generata.h.novum" \
        | grep -E '^[<>].*\{ "' | head -8
    echo "  regenera: ./tools/amalgama_fontes_generare.sh $PROIECTUM"
    exit 1
fi

# FABRICA_SCRIPTURA (bin/fabrica -plenus, plan 1a T4): exitus in
# directorium scripturae, via eadem ac commissa; arbor intacta
if [ -n "${FABRICA_SCRIPTURA:-}" ]; then
    mkdir -p "$FABRICA_SCRIPTURA/$SEDES" || exit 1
    mv "$STATIO/fontes_generata.h.novum" "$FABRICA_SCRIPTURA/$EXITUS"
    exit 0
fi
mv "$STATIO/fontes_generata.h.novum" "$EXITUS"
echo "amalgama_fontes_generare ($PROIECTUM): $EXITUS ($CAPITA_N capita, $CORPORA_N corpora)"
