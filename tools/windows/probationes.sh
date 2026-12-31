#!/bin/bash

# tools/windows/probationes.sh - probationes radicis sub MSVC: clausurae
# per aedilem, compilatio, nexus, cursus (soror compile_tests.sh et
# tools/linux/probatio.sh)
#
# Usus: ./tools/windows/probationes.sh [-operarii N] [nomen...]
#   sine nomine: omnes probationes/probatio_*.c
#   nomen:       pars nominis plagulae (ut compile_tests.sh), e.g.
#                piscina -> probatio_piscina*.c; aut via plagulae
#                ipsa (probatio subsystematis extra probationes/)
#
# Poscit bin/aedilis.exe (./tools/windows/aedilis_struere.sh).
#
# Gradus:
#   I.   ambitus MSVC SEMEL capitur (vcvars per vocationem II secundas
#        constat; hic cl.exe recta ex bash vocatur, parallele)
#   II.  clausura cuiusque probationis: bin/aedilis --varians windows
#        --partes (O = fons domus, V = fons venditus)
#   III. fontes clausurarum SEMEL compilantur, per directorium (cl /MP;
#        /Fo<dir>/ basim solam servat, ergo directorium obiectorum per
#        directorium fontium). Fons qui non compilat obiectum non dat -
#        probationes quae eum poscunt NON_AEDIFICATA nominantur, ceterae
#        pergunt.
#   IV.  probatio quaeque: compilatur, nectitur, currit (terminus MDCCC s)
#
# Fructus in build/porta_windows/probationes/:
#   summa.txt          linea per probationem:
#                        <probatio> VIRIDIS | FRACTA <codex> |
#                        NON_AEDIFICATA <causa>
#   acta/<probatio>.txt      effusio cursus
#   acta/<probatio>.cl.txt   effusio compilationis et nexus
#   fontes/<dir>.txt         effusio compilationis fontium
#   ../fractae/<probatio>.<commissum>.<tempus>.txt   effusio cursus
#                      fracti: EXTRA fructus, qui initio delentur, ne
#                      iteratio causam prioris deleat
# Exitus: 0 omnes virides | 1 aliqua fracta aut non aedificata |
#         2 apparatus
#
# PONS est: nulla recentiae ratio - omnia semper recompilantur.

set -u
cd "$(dirname "${BASH_SOURCE[0]}")/../.." || exit 2

# numerus operariorum: -operarii, aut PROBATIONES_FILA (ut compile_tests.sh;
# tools/ordo.sh cursui levi dimidium dat)
OPERARII="${PROBATIONES_FILA:-8}"
if [ "${1:-}" = "-operarii" ]; then
    OPERARII="${2:?usus: -operarii N}"
    shift 2
fi

[ -x bin/aedilis.exe ] || {
    echo "probationes.sh: bin/aedilis.exe deest" \
         "(./tools/windows/aedilis_struere.sh)" >&2
    exit 2
}

EX="build/porta_windows/probationes"

# SERA (tools/sera.sh, ut compile_tests.sh): cursus duo in arbore una
# olim fructus alter alterius delebant (rm -rf infra). Secundus exspectat,
# post SERA_TECTUM (ordinarie DC s) exitus 2 = NIHIL cucurrit. Sera EXTRA
# $EX stat, quod deletur.
source tools/sera.sh
mkdir -p build/porta_windows
sera_capere "$(pwd)/build/porta_windows/probationes.sera" || exit 2

rm -rf "$EX"
mkdir -p "$EX/partes" "$EX/acta" "$EX/fontes" "$EX/obi" "$EX/exe" "$EX/rsp"

# XLVII probationes "/tmp/..." manu scribunt; in Windows id radix disci
# currentis est (D:\tmp), non /tmp huius testae, et per se non exsistit:
# probationes quae eo scribunt ante alias quae id creant cadebant.
mkdir -p "$(pwd -W | cut -c1-2)/tmp"

# ---- I. ambitus MSVC semel ------------------------------------------
source tools/windows/ambitus.sh
msvc_ambitum_capere "$EX/ambitus.txt" || exit 2

# ---- probationes electae --------------------------------------------
# PROPRIAE: probationes solius Windows (extra probationes/, ne scripta
# ceterorum systematum eas legant)
PROPRIAE="tools/windows/probationes"
: > "$EX/electae.txt"
NOMINA_VACUA=0
if [ "$#" -eq 0 ]; then
    ls probationes/probatio_*.c $PROPRIAE/probatio_*.c \
        >> "$EX/electae.txt"
else
    for nomen_datum in "$@"; do
        # via plagulae ipsa (probatio subsystematis, e.g.
        # umbrator/probationes/probatio_umbrator_lector.c)
        if [ -f "$nomen_datum" ]; then
            echo "$nomen_datum" >> "$EX/electae.txt"
            continue
        fi
        inventae="$(ls probationes/probatio_*"$nomen_datum"*.c \
            $PROPRIAE/probatio_*"$nomen_datum"*.c 2>/dev/null)"
        # nomen quod nihil invenit olim tacite praeteribatur: cursus
        # viridis minus probabat quam nominatum erat
        if [ -z "$inventae" ]; then
            echo "probationes.sh: nomen '$nomen_datum' nullam" \
                "probationem invenit" >&2
            NOMINA_VACUA=1
            continue
        fi
        echo "$inventae" >> "$EX/electae.txt"
    done
    [ "$NOMINA_VACUA" -eq 0 ] || exit 2
fi
sort -u -o "$EX/electae.txt" "$EX/electae.txt"
# facultas="fenestra": demonstrationes quas homo claudit (hic usque ad
# terminum penderent). Praetermittuntur et NOMINANTUR.
xargs grep -l 'aedilis facultas="fenestra"' < "$EX/electae.txt" \
    > "$EX/demonstrationes.txt"
grep -vxFf "$EX/demonstrationes.txt" "$EX/electae.txt" \
    > "$EX/electae.nova"
mv "$EX/electae.nova" "$EX/electae.txt"
DEMONSTRATIONES="$(grep -c . "$EX/demonstrationes.txt")"
[ "$DEMONSTRATIONES" -eq 0 ] \
    || echo "demonstrationes praetermissae (facultas fenestra):" \
        "$DEMONSTRATIONES"
NUMERUS="$(grep -c . "$EX/electae.txt")"
[ "$NUMERUS" -gt 0 ] || { echo "probationes.sh: nulla probatio electa" >&2; exit 2; }
echo "probationes electae: $NUMERUS"

# ---- II. clausurae ---------------------------------------------------
clausura_una () {
    local t
    t="$(basename "$1" .c)"
    bin/aedilis "$1" --varians windows --partes \
        > "$EX/partes/$t.txt" 2> "$EX/partes/$t.err" \
        || echo "AEDILIS" > "$EX/partes/$t.fracta"
}
export -f clausura_una
export EX
xargs -P "$OPERARII" -I{} bash -c 'clausura_una {}' < "$EX/electae.txt"

RADICES="$(bin/aedilis --radices | tr -d '\r' | sed 's|^|/I|' | tr '\n' ' ')"
# /O2: par cum compile_tests.sh (-O2); sine eo probationes graves
# (cellae, extensio) sub VIII operariis terminum superabant.
# /fp:precise: par cum -ffp-contract=off (tools/vexilla.sh) - 'a * b + c'
# bis rotundatur. NUMQUAM addenda: /arch:AVX2 et supra, /fp:fast,
# /fp:contract (instructa fusa; digesta fluitantia fixa caderent).
# Porta: tools/vexilla_fumus.sh X; ratio: issues/00650.
VEXILLA_COMMUNIA="/nologo /W3 /we4013 /O2 /fp:precise /D_CRT_SECURE_NO_WARNINGS $RADICES"
VEXILLA="/TC $VEXILLA_COMMUNIA"
VEXILLA_PROBATIONIS="$VEXILLA_COMMUNIA"   # sine /TC: vide gradum IV
VEXILLA_VENDITA="/nologo /TC /W0 /O2 /fp:precise /D_CRT_SECURE_NO_WARNINGS /DBR_ENABLE_INTRINSICS=1 /DSQLITE_ENABLE_FTS5 /DSQLITE_THREADSAFE=0 /DSQLITE_DQS=0 /DSQLITE_DEFAULT_MEMSTATUS=0 /DSQLITE_OMIT_LOAD_EXTENSION /DSQLITE_OMIT_DEPRECATED /DSQLITE_DEFAULT_WAL_SYNCHRONOUS=1 /Ivendor"

# ---- III. fontes clausurarum semel ------------------------------------
# lib/x.c -> obi/lib/x.obj ; gesta/fontes/y.c -> obi/gesta__fontes/y.obj
cat "$EX"/partes/*.txt 2>/dev/null | tr -d '\r' \
    | awk -F'\t' '$1=="O" || $1=="V" {print $1 "\t" $2}' | sort -u \
    > "$EX/fontes.tsv"
cut -f2 "$EX/fontes.tsv" | sed 's|/[^/]*$||' | sort -u > "$EX/directoria.txt"
while read -r dir; do
    planum="$(echo "$dir" | sed 's|/|__|g')"
    mkdir -p "$EX/obi/$planum"
    for genus in O V; do
        awk -F'\t' -v g="$genus" -v d="$dir" \
            '$1==g { p=$2; sub(/\/[^\/]*$/, "", p); if (p==d) print $2 }' \
            "$EX/fontes.tsv" > "$EX/rsp/fontes_${planum}_$genus.lista"
        [ -s "$EX/rsp/fontes_${planum}_$genus.lista" ] || continue
        {
            if [ "$genus" = "O" ]; then echo "$VEXILLA"; else echo "$VEXILLA_VENDITA"; fi
            echo "/MP$OPERARII /c /Fo$EX/obi/$planum/"
            cat "$EX/rsp/fontes_${planum}_$genus.lista"
        } > "$EX/rsp/fontes_${planum}_$genus.rsp"
        cl "@$EX/rsp/fontes_${planum}_$genus.rsp" \
            > "$EX/fontes/${planum}_$genus.txt" 2>&1
        [ "$NUMERUS" -le 20 ] || echo "fontes: $dir"
    done
done < "$EX/directoria.txt"
FONTES_OMNES="$(grep -c . "$EX/fontes.tsv")"
FONTES_BONI="$(find "$EX/obi" -name '*.obj' | wc -l)"
echo "fontes clausurarum: $FONTES_BONI/$FONTES_OMNES compilati"

# ---- IV. probatio quaeque ---------------------------------------------
# linea per probationem finitam: silentium longum tunc aliquid significat
# (sine verbo VIRIDIS aut FRACTA: lineae summae solae numerantur)
probatio_nuntiata () {
    probatio_una "$1"
    [ "$NUMERUS" -le 20 ] \
        || echo "[$(ls "$EX/acta" | grep -c '\.res$')/$NUMERUS] $(basename "$1" .c)"
}
probatio_una () {
    local f t partes desunt o obi dir titulus
    f="$1"
    # sera iuvenis manet: sera.sh tenentem vivum post LX min derelinquit
    [ -d "${SERA_TENTA:-}" ] && touch "$SERA_TENTA"
    t="$(basename "$f" .c)"
    if [ -f "$EX/partes/$t.fracta" ]; then
        echo "$t NON_AEDIFICATA aedilis: $(head -1 "$EX/partes/$t.err" | cut -c1-120)" \
            > "$EX/acta/$t.res"
        return
    fi
    partes="$(tr -d '\r' < "$EX/partes/$t.txt" \
        | awk -F'\t' '$1=="O" || $1=="V" {print $2}')"
    desunt=""
    obi=""
    # sine processibus filiis: clausurae magnae plagulas DCC habent, et
    # quisque processus in Windows tarde nascitur
    for o in $partes; do
        case "$o" in */*) dir="${o%/*}" ;; *) dir="." ;; esac
        titulus="${o##*/}"; titulus="${titulus%.c}"
        o="$EX/obi/${dir//\//__}/$titulus.obj"
        if [ -f "$o" ]; then obi="$obi $o"; else desunt="$desunt $titulus"; fi
    done
    if [ -n "$desunt" ]; then
        echo "$t NON_AEDIFICATA fontes:$desunt" | cut -c1-200 > "$EX/acta/$t.res"
        return
    fi
    mkdir -p "$EX/exe/$t"
    {
        # /Tc pro fonte solo: /TC obiecta quoque ut C legeret
        echo "$VEXILLA_PROBATIONIS"
        echo "/Fo$EX/exe/$t/ /Fe$EX/exe/$t/$t.exe"
        echo "/Tc$f"
        for o in $obi; do echo "$o"; done
    } > "$EX/rsp/$t.rsp"
    if ! cl "@$EX/rsp/$t.rsp" > "$EX/acta/$t.cl.txt" 2>&1; then
        if grep -q 'unresolved external' "$EX/acta/$t.cl.txt"; then
            echo "$t NON_AEDIFICATA nexus: $(grep -o 'unresolved external symbol [A-Za-z0-9_]*' "$EX/acta/$t.cl.txt" | awk '{print $4}' | sort -u | head -3 | tr '\n' ' ')" > "$EX/acta/$t.res"
        else
            echo "$t NON_AEDIFICATA compilatio: $(grep -E ' error ' "$EX/acta/$t.cl.txt" | head -1 | sed 's/.*: error //' | cut -c1-120)" > "$EX/acta/$t.res"
        fi
        return
    fi
    timeout 1800 "$EX/exe/$t/$t.exe" > "$EX/acta/$t.txt" 2>&1
    local codex=$?
    if [ "$codex" -eq 0 ]; then
        echo "$t VIRIDIS" > "$EX/acta/$t.res"
    else
        echo "$t FRACTA $codex" > "$EX/acta/$t.res"
    fi
}
export -f probatio_una probatio_nuntiata
export VEXILLA_PROBATIONIS NUMERUS
xargs -P "$OPERARII" -I{} bash -c 'probatio_nuntiata {}' < "$EX/electae.txt"

cat "$EX"/acta/*.res | sort > "$EX/summa.txt"
# effusiones fractarum servantur: cursus proximus $EX initio delet
SERVATAE="build/porta_windows/fractae"
COMMISSUM="$(git rev-parse --short HEAD 2>/dev/null || echo ignotum)"
TEMPUS="$(date +%Y%m%d-%H%M%S)"
while read -r t status _; do
    [ "$status" = "FRACTA" ] || continue
    mkdir -p "$SERVATAE"
    cp "$EX/acta/$t.txt" "$SERVATAE/$t.$COMMISSUM.$TEMPUS.txt"
done < "$EX/summa.txt"
VIRIDES="$(grep -c ' VIRIDIS$' "$EX/summa.txt")"
FRACTAE="$(grep -c ' FRACTA ' "$EX/summa.txt")"
NON="$(grep -c ' NON_AEDIFICATA ' "$EX/summa.txt")"
grep ' FRACTA ' "$EX/summa.txt"
if [ "$NUMERUS" -le 20 ]; then
    grep ' NON_AEDIFICATA ' "$EX/summa.txt"
fi
echo "PROBATIONES WINDOWS: $VIRIDES virides, $FRACTAE fractae," \
     "$NON non aedificatae (ex $NUMERUS; $EX/summa.txt)"
[ "$FRACTAE" -eq 0 ] && [ "$NON" -eq 0 ]
