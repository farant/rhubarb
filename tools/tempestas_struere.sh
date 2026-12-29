#!/bin/bash
# tools/tempestas_struere.sh - fabrica bin/tempestas (demonstratio caeli;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/tempestas_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/tempestas.c >/dev/null || {
    echo "tempestas: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/tempestas stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "tempestas: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh tempestas bin/tempestas || {
    echo "tempestas: provenientia fracta"; exit 1; }
sh build/aedilis/tempestas/struere.sh >/dev/null || {
    echo "tempestas: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/tempestas
cp build/aedilis/tempestas/tempestas bin/tempestas || exit 1
echo "TEMPESTAS STRUCTUM: bin/tempestas"
