#!/bin/bash
# tools/scansor_struere.sh - fabrica bin/scansor (demonstratio scansionis;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/scansor_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/scansor.c >/dev/null || {
    echo "scansor: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/scansor stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "scansor: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh scansor bin/scansor || {
    echo "scansor: provenientia fracta"; exit 1; }
sh build/aedilis/scansor/struere.sh >/dev/null || {
    echo "scansor: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/scansor
cp build/aedilis/scansor/scansor bin/scansor || exit 1
echo "SCANSOR STRUCTUM: bin/scansor"
