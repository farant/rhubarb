#!/bin/bash
# tools/scidularium_struere.sh - fabrica bin/scidularium (scidularia linguarum;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/scidularium_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/scidularium.c >/dev/null || {
    echo "scidularium: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/scidularium stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "scidularium: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh scidularium bin/scidularium || {
    echo "scidularium: provenientia fracta"; exit 1; }
sh build/aedilis/scidularium/struere.sh >/dev/null || {
    echo "scidularium: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/scidularium
cp build/aedilis/scidularium/scidularium bin/scidularium || exit 1
echo "SCIDULARIUM STRUCTUM: bin/scidularium"
