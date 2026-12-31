#!/bin/bash
# tools/servata_conferre_struere.sh - fabrica bin/servata_conferre
# (duo servata ambulatoris conferre: tools/servata_conferre.c;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/servata_conferre_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/servata_conferre.c >/dev/null || {
    echo "servata_conferre: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/servata_conferre stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "servata_conferre: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh servata_conferre bin/servata_conferre || {
    echo "servata_conferre: provenientia fracta"; exit 1; }
sh build/aedilis/servata_conferre/struere.sh >/dev/null || {
    echo "servata_conferre: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/servata_conferre
cp build/aedilis/servata_conferre/servata_conferre bin/servata_conferre || exit 1
echo "SERVATA_CONFERRE STRUCTUM: bin/servata_conferre"
