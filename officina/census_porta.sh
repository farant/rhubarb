#!/bin/bash

# officina/census_porta.sh - PORTA 'census-nativus' (M5b II.10):
# pars functionum domus quae nativae compilantur infra minimum
# fixum (probationes/fixa/census_minimum.txt) cadere non potest
# (crepido spec VI.5: quod semel compilatur, compilari pergit).
#
# Minimum = pars mensurata ad centesimam integram DEMISSA. Crescit
# manu cum census crescit; numquam tacite minuitur - linea '#' in
# plagula minimi causam nominat.
#
# Usus: ./officina/census_porta.sh
#       ./officina/census_porta.sh -minimum-via <via> [-fons <via>]
#           (probationes: minimum aliud, mundus ex plagula una)
# Exitus: 0 sana | 1 infra minimum | 2 usus, mundus aut plagula
#         minimi vitiosa
# Verdictum: PORTA CENSUS: P% nativae, minimum M% - sana|INFRA
# <porta titulus="census-nativus" gradus="fusio" tegit="officina/census_porta.sh officina/census_nativus.sh officina/instrumenta/principalia/census_nativus.c officina/probationes/fixa/census_minimum.txt officina/fontes/* silva/fontes/* include/* lib/*.c" translatio="numquam"/>

set -u
OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$OFF_DIR/.."

VIA_MINIMI="officina/probationes/fixa/census_minimum.txt"
FONS=""
while [ $# -gt 0 ]; do
    case "$1" in
        -minimum-via|-fons)
            if [ $# -lt 2 ]; then
                echo "census_porta: $1 viam poscit" >&2
                exit 2
            fi
            if [ "$1" = "-fons" ]; then
                FONS="$2"
            else
                VIA_MINIMI="$2"
            fi
            shift 2
            ;;
        *)
            echo "census_porta: optio ignota: $1" >&2
            exit 2
            ;;
    esac
done

# plagula minimi: lineae '#' et vacuae neglectae; EXACTE una linea
# restat, numerus integer 0-100. Aliter VITIOSA (exitus 2) - plagula
# vacua numquam minimum nullum est (porta semper viridis esset).
vitiosa() {
    echo "census_porta: plagula minimi vitiosa ($VIA_MINIMI): $1" >&2
    exit 2
}
[ -f "$VIA_MINIMI" ] || vitiosa "deest"
MINIMUM=""
LINEAE=0
while IFS= read -r linea || [ -n "$linea" ]; do
    case "$linea" in
        ''|'#'*) continue ;;
    esac
    LINEAE=$((LINEAE + 1))
    MINIMUM="$linea"
done < "$VIA_MINIMI"
[ "$LINEAE" -eq 1 ] || vitiosa "lineae numeri $LINEAE, una poscitur"
case "$MINIMUM" in
    *[!0-9]*) vitiosa "non numerus integer: $MINIMUM" ;;
esac
[ "$MINIMUM" -le 100 ] || vitiosa "supra centum: $MINIMUM"

declare -a ARGUMENTA=("-minimum" "$MINIMUM")
if [ -n "$FONS" ]; then
    ARGUMENTA+=("-fons" "$FONS")
fi
EFFUSIO="$(./officina/census_nativus.sh "${ARGUMENTA[@]}")"
EXITUS=$?
echo "$EFFUSIO"

# summa census: '=== CENSUS NATIVUS: N compilatae | ... (P%) ==='.
# Sine summa census non cucurrit (aedificatio aut mundus fractus):
# exitus 2, numquam 'infra minimum' (aedificatio fracta exit 1 dat).
SUMMA="$(echo "$EFFUSIO" | grep '^=== CENSUS NATIVUS: ' | tail -1)"
PARS="${SUMMA##*(}"
PARS="${PARS%%\%)*}"
if [ -z "$SUMMA" ] || [ -z "$PARS" ]; then
    echo "census_porta: census summam non dedit (exitus $EXITUS)" >&2
    exit 2
fi
if [ "$EXITUS" -eq 0 ]; then
    echo "PORTA CENSUS: $PARS% nativae, minimum $MINIMUM% - sana"
    exit 0
fi
if [ "$EXITUS" -eq 1 ]; then
    echo "PORTA CENSUS: $PARS% nativae, minimum $MINIMUM% - INFRA"
    exit 1
fi
echo "census_porta: census exitum $EXITUS dedit" >&2
exit 2
