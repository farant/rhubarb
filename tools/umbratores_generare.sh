#!/bin/bash
# tools/umbratores_generare.sh - umbratores bibliothecarum GENERATI
#
# Ex lib/umbratores/*.umbrator per tools/umbrator.c (aedilis struit;
# project-specs/umbrator-spec.md VI) structurae C truncorum, nomina
# introituum, larvae rerum et textus HLSL, in quinque paria plagularum
# (include/T.h, lib/T.c):
#
#   statua_pictrix_umbratores    umbratores scaenae
#   pictrix_ordo_umbratores      monstrator metarum
#   lux_resultans_umbratores     lux resultans in locis clausis
#   pictrix_specimen_umbratores  statua speciminis
#   imagines_schirmi_umbratores  imagines super scaenam
#   pictrix_probatio_umbratores  umbratores probationum machinae
#                                (ex probationes/fixa/pictrix)
#   lamina_umbratores            rectangulum in schirmo manens
#   scidularium_umbratores       scidularium: folia, tegumentum, foci
#
# Usus: ./tools/umbratores_generare.sh            # scribit
#       ./tools/umbratores_generare.sh -probare   # recens? 0/1 (2 fractum)
#
# -probare EXACTA (cmp): plagulae commissae = effusio generatoris
# octetim (GENERATUM in linea prima - uncus pre-commit eas non format).
set -u
export LC_ALL=C
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"

PARIA="statua_pictrix_umbratores pictrix_ordo_umbratores
pictrix_specimen_umbratores imagines_schirmi_umbratores
pictrix_probatio_umbratores lamina_umbratores
lux_resultans_umbratores scidularium_umbratores"
FONTES="lib/umbratores"
FIXA="probationes/fixa/pictrix"
PROBARE=0
for arg in "$@"; do
    case "$arg" in
        -probare) PROBARE=1 ;;
        *) echo "usus: umbratores_generare.sh [-probare]" >&2
           exit 2 ;;
    esac
done

# UMBRATOR_BIN: binarium iam structum (Windows: bin/umbrator.exe, ubi
# aedilis struere.sh non currit)
BIN="${UMBRATOR_BIN:-}"
if [ -z "$BIN" ]; then
    if [ ! -x bin/aedilis ]; then
        echo "umbratores_generare: bin/aedilis abest - strue: ./tools/aedilis_struere.sh" >&2
        exit 2
    fi
    bin/aedilis tools/umbrator.c >/dev/null \
        || { echo "umbratores_generare: aedilis fracta" >&2; exit 2; }
    ./tools/provenientia_scribere.sh umbrator bin/umbrator >/dev/null \
        || { echo "umbratores_generare: provenientia fracta" >&2; exit 2; }
    sh build/aedilis/umbrator/struere.sh >/dev/null \
        || { echo "umbratores_generare: structura fracta" >&2; exit 2; }
    BIN="build/aedilis/umbrator/umbrator"
fi

generare () {
    # $1 = par, $2 = directorium capitis, $3 = directorium corporis
    case "$1" in
        statua_pictrix_umbratores)
            "$BIN" generare -caput "$2/$1.h" -corpus "$3/$1.c" \
                planus="$FONTES/planus.umbrator" \
                umbrosus="$FONTES/umbrosus.umbrator" \
                purgator="$FONTES/purgator.umbrator" \
                lucidus="$FONTES/lucidus.umbrator" \
                antrum="$FONTES/antrum.umbrator" \
                apertus="$FONTES/apertus.umbrator" \
                simplex="$FONTES/simplex.umbrator" \
                herbosus="$FONTES/herbosus.umbrator" \
                herba_focorum="$FONTES/herba_focorum.umbrator" \
                caelum="$FONTES/caelum.umbrator" \
                nebula="$FONTES/nebula.umbrator" \
                aqua="$FONTES/aqua.umbrator" \
                flumen="$FONTES/flumen.umbrator" \
                vapor="$FONTES/vapor.umbrator" \
                scintilla="$FONTES/scintilla.umbrator" \
                acies="$FONTES/acies.umbrator" \
                tonus="$FONTES/tonus.umbrator" >/dev/null ;;
        lux_resultans_umbratores)
            "$BIN" generare -caput "$2/$1.h" -corpus "$3/$1.c" \
                facies="$FONTES/cascadae_facies.umbrator" \
                radii="$FONTES/cascadae_radii.umbrator" \
                summa="$FONTES/cascadae_summa.umbrator" \
                reticulum="$FONTES/reticulum.umbrator" >/dev/null ;;
        pictrix_ordo_umbratores)
            "$BIN" generare -caput "$2/$1.h" -corpus "$3/$1.c" \
                monstrator="$FONTES/monstrator.umbrator" >/dev/null ;;
        pictrix_specimen_umbratores)
            "$BIN" generare -caput "$2/$1.h" -corpus "$3/$1.c" \
                specimen="$FONTES/specimen.umbrator" >/dev/null ;;
        imagines_schirmi_umbratores)
            "$BIN" generare -caput "$2/$1.h" -corpus "$3/$1.c" \
                imago_schirmi="$FONTES/imago_schirmi.umbrator" \
                >/dev/null ;;
        pictrix_probatio_umbratores)
            "$BIN" generare -caput "$2/$1.h" -corpus "$3/$1.c" \
                basis="$FIXA/basis.umbrator" \
                excisor="$FIXA/excisor.umbrator" \
                instantiae="$FIXA/instantiae.umbrator" \
                ordinis="$FIXA/ordinis.umbrator" >/dev/null ;;
        lamina_umbratores)
            "$BIN" generare -caput "$2/$1.h" -corpus "$3/$1.c" \
                lamina="$FONTES/lamina.umbrator" >/dev/null ;;
        scidularium_umbratores)
            "$BIN" generare -caput "$2/$1.h" -corpus "$3/$1.c" \
                scidularii_folium="$FONTES/scidularium_folium.umbrator" \
                scidularii_corpus="$FONTES/scidularium_corpus.umbrator" \
                scidularii_foci="$FONTES/scidularium_foci.umbrator" \
                >/dev/null ;;
        *) return 2 ;;
    esac
}

if [ "$PROBARE" = 1 ]; then
    TMP="$(mktemp -d)"
    trap 'rm -rf "$TMP"' EXIT
    RANCIDA=""
    for par in $PARIA; do
        generare "$par" "$TMP" "$TMP" || exit 2
        cmp -s "$TMP/$par.h" "include/$par.h" \
            || RANCIDA="$RANCIDA include/$par.h"
        cmp -s "$TMP/$par.c" "lib/$par.c" \
            || RANCIDA="$RANCIDA lib/$par.c"
    done
    if [ -z "$RANCIDA" ]; then
        echo "umbratores_generare: omnia paria recentia"
        exit 0
    fi
    echo "umbratores_generare: RANCIDA:$RANCIDA (regenera: ./tools/umbratores_generare.sh)"
    exit 1
fi
# FABRICA_SCRIPTURA (bin/fabrica -plenus)
CAPITA="include"
CORPORA="lib"
if [ -n "${FABRICA_SCRIPTURA:-}" ]; then
    CAPITA="$FABRICA_SCRIPTURA/include"
    CORPORA="$FABRICA_SCRIPTURA/lib"
    mkdir -p "$CAPITA" "$CORPORA" || exit 2
fi
for par in $PARIA; do
    generare "$par" "$CAPITA" "$CORPORA" || exit 2
done
