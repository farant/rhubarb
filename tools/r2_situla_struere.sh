#!/bin/bash
# tools/r2_situla_struere.sh - fabrica bin/r2_situla (aerarium-plan T7;
# exemplar tools/negotia_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/r2_situla_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/r2_situla.c >/dev/null || {
    echo "r2_situla: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/r2_situla stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "r2_situla: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh r2_situla bin/r2_situla || {
    echo "r2_situla: provenientia fracta"; exit 1; }
sh build/aedilis/r2_situla/struere.sh >/dev/null || {
    echo "r2_situla: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/r2_situla
cp build/aedilis/r2_situla/r2_situla bin/r2_situla || exit 1
echo "R2 SITULA STRUCTA: bin/r2_situla"
