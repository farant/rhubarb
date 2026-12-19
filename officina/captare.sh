#!/bin/bash

# officina/captare.sh - effusiones nativas CAPERE (columna stdout
# cursoris; deliverable M2c "native capture pinning")
#
# Quisque suitem undae (cursor -enumerare = UNUS fons veritatis)
# nativam BIS currit:
#   - effusiones inter se differunt -> NONDETERMINISTA (candidata
#     exclusionis nominatae in cursor.c; NON capitur)
#   - aequae -> capitur in
#     officina/build/nativa/<titulus>.stdout
#
# M5b I.8: effusio nativa NON in repositorio (olim
# fixa/stdout_nativa/, LXVII aurea a Iulio senuerunt: suita quae
# sectionem acquirit effusionem mutat). Capitur ex arbore PRAESENTI,
# quoties opus est.
#
# NOTA: generare NON curritur - cursor plagulas ut-sunt demittit,
# ergo nativum easdem ut-sunt aedificet (paritas).
#
# Praerequisita: ./compile_tests.sh cucurrit (obiecta in build/);
#                ./officina/cursor.sh cucurrit (cursor in
#                officina/build/).
#
# Usus: ./officina/captare.sh    # ex radice repositorii
#       ./officina/captare.sh -transitus <via>
#           suitas INDICIS solas (titulus per lineam, '#'
#           commentarium) capit - cursor.sh -porta id vocat. Cursus
#           SIMPLEX (determinismus ad inscriptionem in indicem
#           probatur). Suita quae nectere aut currere nequit
#           nativam NON habet (vetus tollitur) - porta eam REGRESSAM
#           (nativa deest) nominat; exitus hic 0.
#       ./officina/captare.sh -fixa
#           fixturas cursoris (FIXTURAE_CURSORIS infra) nativas
#           aedificat et effusionem IUXTA fontem figit
#           (<titulus>.stdout). Exitus nativus non 0 LICET (fixtura
#           consulto fracta esse potest); nondeterminista aut nexus
#           fractus = exitus 1. Suitas undae NON tangit.

set -u

OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
cd "$RADIX_DIR"

CURSOR_BIN="$OFF_DIR/build/cursor"
AUREA_DIR="$OFF_DIR/build/nativa"
BIN_DIR="$OFF_DIR/build/captare_bin"
CAP_DIR="$OFF_DIR/build/captare_effusiones"

if [ ! -x "$CURSOR_BIN" ]; then
    echo "captare: cursor deest - curre ./officina/cursor.sh primum" >&2
    exit 1
fi

mkdir -p "$AUREA_DIR" "$BIN_DIR" "$CAP_DIR"

# flags IDENTICA compile_tests.sh (paritas nativa)
# vexilla: tools/vexilla.sh (una sedes; LVII copiae olim, 2026-09-02)
source "$RADIX_DIR/tools/vexilla.sh"
declare -a GCC_FLAGS=("${VEXILLA_C89[@]}")
declare -a INCLUDE_FLAGS=("-Iinclude" "-Iprobationes" "-Ibook_assets")

# EXCLUSIONES NEXUS - suitae quas captare nectere NON potest, quaeque
# causam nominatam habent (mos cursoris: quaeque exclusio causam).
# Omnes capsulam GENERATAM poscunt (compile_tests.sh eas per
# SPECULUM_APPS cudit in build/speculum/<titulus>/); captare eam
# generationem non agit. NULLA earum sub machinula praeterit
# (VITIUM/DECIPULA/SISTERE), ergo columna stdout eas numquam
# confert et aureum nullum deest. Porta ergo viridis esse potest -
# porta quae viridis fieri non potest neglegitur, et ita hoc
# instrumentum tacite putruit.
declare -a EXCLUSIONES_NEXUS=(
    "probatio_speculum:capsula speculi generata"
    "probatio_speculum_fontium:capsula speculi generata"
    "probatio_vitrea:capsula vitreae generata"
    "probatio_vitrea_hospes:capsula vitreae generata"
    "probatio_vitrea_tabella:capsula vitreae generata"
)

_causa_exclusionis() {
    local t
    for t in "${EXCLUSIONES_NEXUS[@]}"; do
        if [ "${t%%:*}" = "$1" ]; then
            echo "${t#*:}"
            return 0
        fi
    done
    return 1
}

# compagines: PARITAS cum compile_tests.sh (nexus probationum) - per
# hospitem ex tools/hospes.sh (M6 I.6): in macOS '-ObjC' et
# structurae Cocoa/Security/WebKit/IOKit ut olim hic verbatim, extra
# macOS '-lm' solum. Valores chordae sine spatiis intra verba, ergo
# sine virgulis expanduntur.
source "$RADIX_DIR/tools/hospes.sh"

# NEXUS PER ARCHIVUM radicis (ut compile_tests.sh ab 2026-11-02:
# probatio membra sola trahit quae vocat). Olim hic omnia obiecta
# build/*.o nominatim - linea post migrationem ad archivum senuit.
ARCHIVUM_RADICIS="build/probationes/libradix.a"
if [ ! -f "$ARCHIVUM_RADICIS" ]; then
    echo "captare: $ARCHIVUM_RADICIS deest -" \
         "curre ./compile_tests.sh" >&2
    exit 1
fi
# archivum vetustius quam fons bibliothecae = nativa ex codice SENE
# (comparatio falsa). Recusa clare.
RECENTIOR="$(find lib include -newer "$ARCHIVUM_RADICIS" \
    \( -name '*.c' -o -name '*.h' -o -name '*.m' \) 2>/dev/null \
    | head -1)"
if [ -n "$RECENTIOR" ]; then
    echo "captare: $ARCHIVUM_RADICIS vetustius quam $RECENTIOR -" \
         "curre ./compile_tests.sh" >&2
    exit 1
fi

_nectere() {   # <via fontis> <binarium> <plagula erroris>
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "$1" \
        $HOSPES_NEXUS_ARCHIVI "$ARCHIVUM_RADICIS" $HOSPES_NEXUS \
        -o "$2" 2>"$3"
}

_stalum() {    # <binarium> <via fontis>: 0 si nectendum
    [ ! -x "$1" ] || ! [ "$1" -nt "$2" ] \
        || ! [ "$1" -nt "$ARCHIVUM_RADICIS" ]
}

# -fixa: fixturae cursoris (M5b I.4) - aureum iuxta fontem
declare -a FIXTURAE_CURSORIS=(
    "officina/probationes/fixa/cursor/probatio_fixa_saltus.c"
    "officina/probationes/fixa/cursor/probatio_fixa_proles.c"
)
if [ "${1:-}" = "-fixa" ]; then
    MALAE=0
    for via in "${FIXTURAE_CURSORIS[@]}"; do
        titulus="$(basename "$via" .c)"
        bin="$BIN_DIR/$titulus"
        cap1="$CAP_DIR/$titulus.1"
        cap2="$CAP_DIR/$titulus.2"
        # nexus per ARCHIVUM radicis (ut compile_tests.sh: membra
        # sola quae fixtura poscit - sine venditis et compagibus
        # totius corporis)
        if ! _nectere "$via" "$bin" "$CAP_DIR/$titulus.nexus_error"; then
            printf '%-60s NEXUS FRACTUS (%s)\n' "$via" \
                "$CAP_DIR/$titulus.nexus_error"
            MALAE=$((MALAE + 1))
            continue
        fi
        "$bin" >"$cap1" 2>/dev/null
        exitus_nativus=$?
        sleep 1
        "$bin" >"$cap2" 2>/dev/null
        if ! cmp -s "$cap1" "$cap2"; then
            printf '%-60s NONDETERMINISTA\n' "$via"
            MALAE=$((MALAE + 1))
            continue
        fi
        cp "$cap1" "${via%.c}.stdout"
        printf '%-60s FIXA (%s octeti, exitus nativus %s)\n' "$via" \
            "$(wc -c <"$cap1" | tr -d ' ')" "$exitus_nativus"
    done
    [ "$MALAE" -gt 0 ] && exit 1
    exit 0
fi

# -transitus <via>: suitae indicis solae, cursus simplex
if [ "${1:-}" = "-transitus" ]; then
    INDEX="${2:-}"
    if [ -z "$INDEX" ] || [ ! -f "$INDEX" ]; then
        echo "captare: index deest: $INDEX" >&2
        exit 1
    fi
    CAPTAE=0
    CARENTES=0
    while IFS= read -r titulus; do
        case "$titulus" in ''|'#'*) continue ;; esac
        via="probationes/$titulus.c"
        bin="$BIN_DIR/$titulus"
        nativa="$AUREA_DIR/$titulus.stdout"
        rm -f "$nativa"
        if [ ! -f "$via" ]; then
            printf '%-44s PLAGULA DEEST\n' "$via"
            CARENTES=$((CARENTES + 1))
            continue
        fi
        if _stalum "$bin" "$via" \
            && ! _nectere "$via" "$bin" "$CAP_DIR/$titulus.nexus_error"
        then
            printf '%-44s NEXUS FRACTUS (%s)\n' "$via" \
                "$CAP_DIR/$titulus.nexus_error"
            CARENTES=$((CARENTES + 1))
            continue
        fi
        if ! "$bin" >"$CAP_DIR/$titulus.1" 2>/dev/null; then
            printf '%-44s FRACTA (exitus nativus non 0)\n' "$via"
            CARENTES=$((CARENTES + 1))
            continue
        fi
        cp "$CAP_DIR/$titulus.1" "$nativa"
        CAPTAE=$((CAPTAE + 1))
    done <"$INDEX"
    echo "=== CAPTARE (index): $CAPTAE captae | $CARENTES sine nativa ==="
    exit 0
fi

FIXAE=0
NONDETERMINISTAE=0
FRACTAE=0
NEXUS_FRACTI=0
EXCLUSAE=0
LISTA_NONDET=""
LISTA_FRACTAE=""
LISTA_NEXUS_FRACTI=""

while IFS= read -r via; do
    titulus="$(basename "$via" .c)"
    bin="$BIN_DIR/$titulus"
    cap1="$CAP_DIR/$titulus.1"
    cap2="$CAP_DIR/$titulus.2"

    if CAUSA_EXCL="$(_causa_exclusionis "$titulus")"; then
        printf '%-44s EXCLUSA (%s)\n' "$via" "$CAUSA_EXCL"
        EXCLUSAE=$((EXCLUSAE + 1))
        continue
    fi

    # nectere (si fons OPPURE obiectum quodvis binario novius)
    rm -f "$AUREA_DIR/$titulus.stdout"
    if _stalum "$bin" "$via"; then
        if ! _nectere "$via" "$bin" "$CAP_DIR/$titulus.nexus_error"; then
            printf '%-44s NEXUS FRACTUS\n' "$via"
            NEXUS_FRACTI=$((NEXUS_FRACTI + 1))
            LISTA_NEXUS_FRACTI="$LISTA_NEXUS_FRACTI $titulus"
            continue
        fi
    fi

    # cursus duplex - somnus 1s inter cursus: semina time(NULL)
    # in secundo eodem laterent (multipart ita primum latuit!)
    if ! "$bin" >"$cap1" 2>/dev/null; then
        printf '%-44s FRACTA (exitus nativus non 0)\n' "$via"
        FRACTAE=$((FRACTAE + 1))
        LISTA_FRACTAE="$LISTA_FRACTAE $titulus"
        continue
    fi
    sleep 1
    "$bin" >"$cap2" 2>/dev/null

    if ! cmp -s "$cap1" "$cap2"; then
        printf '%-44s NONDETERMINISTA (exclusio nominanda)\n' "$via"
        NONDETERMINISTAE=$((NONDETERMINISTAE + 1))
        LISTA_NONDET="$LISTA_NONDET $titulus"
        continue
    fi

    cp "$cap1" "$AUREA_DIR/$titulus.stdout"
    printf '%-44s FIXA (%s octeti)\n' "$via" \
        "$(wc -c <"$cap1" | tr -d ' ')"
    FIXAE=$((FIXAE + 1))
done < <("$CURSOR_BIN" -enumerare)

echo ""
echo "=== CAPTARE: $FIXAE fixae | $NONDETERMINISTAE nondeterministae |" \
     "$FRACTAE fractae | $NEXUS_FRACTI nexus fracti |" \
     "$EXCLUSAE exclusae ==="
[ -n "$LISTA_NONDET" ] && echo "nondeterministae:$LISTA_NONDET"
[ -n "$LISTA_FRACTAE" ] && echo "fractae:$LISTA_FRACTAE"
[ -n "$LISTA_NEXUS_FRACTI" ] && echo "nexus fracti:$LISTA_NEXUS_FRACTI"

# cautio: effusiones diem hodiernam continentes cras DIFFERENT
HODIE="$(date +%Y-%m-%d)"
SUSPECTAE="$(grep -l "$HODIE" "$AUREA_DIR"/*.stdout 2>/dev/null || true)"
if [ -n "$SUSPECTAE" ]; then
    echo ""
    echo "CAUTIO: aurea diem hodiernam ($HODIE) continentia" \
         "(cras different - exclusiones nominandae?):"
    echo "$SUSPECTAE"
fi

# PORTA: nexus fracti / fractae nativam non habent (vetus sublata
# est - cursor eas 'sine nativa' ostendit, numquam contra nativam
# senem confert). Exitus 1 ut videantur.
# Nondeterministae NON obstant: exclusiones nominatae sunt.
if [ "$NEXUS_FRACTI" -gt 0 ] || [ "$FRACTAE" -gt 0 ]; then
    echo ""
    echo "CAPTARE: $NEXUS_FRACTI nexus fracti," \
         "$FRACTAE fractae - sine nativa." >&2
    exit 1
fi
exit 0
