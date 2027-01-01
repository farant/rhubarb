#!/bin/bash
# tools/tiro_struere.sh - fabrica bin/tiro (ludus exemplaris;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/tiro_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/tiro.c >/dev/null || {
    echo "tiro: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/tiro stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "tiro: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh tiro bin/tiro || {
    echo "tiro: provenientia fracta"; exit 1; }
sh build/aedilis/tiro/struere.sh >/dev/null || {
    echo "tiro: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/tiro
cp build/aedilis/tiro/tiro bin/tiro || exit 1
echo "TIRO STRUCTUM: bin/tiro"
