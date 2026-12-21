#!/bin/bash
# tools/genitor_struere.sh - fabrica bin/genitor
# (include/genitor.h;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/genitor_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/genitor.c >/dev/null || {
    echo "genitor: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/genitor stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "genitor: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh genitor bin/genitor || {
    echo "genitor: provenientia fracta"; exit 1; }
sh build/aedilis/genitor/struere.sh >/dev/null || {
    echo "genitor: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/genitor
cp build/aedilis/genitor/genitor bin/genitor || exit 1
echo "GENITOR STRUCTUM: bin/genitor"
