#!/bin/bash
# tools/iactator_struere.sh - fabrica bin/iactator (demonstratio personae;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/iactator_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/iactator.c >/dev/null || {
    echo "iactator: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/iactator stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "iactator: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh iactator bin/iactator || {
    echo "iactator: provenientia fracta"; exit 1; }
sh build/aedilis/iactator/struere.sh >/dev/null || {
    echo "iactator: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/iactator
cp build/aedilis/iactator/iactator bin/iactator || exit 1
echo "IACTATOR STRUCTUM: bin/iactator"
