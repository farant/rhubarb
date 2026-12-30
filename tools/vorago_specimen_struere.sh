#!/bin/bash
# tools/vorago_specimen_struere.sh - fabrica bin/vorago_specimen (formae et campi;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/vorago_specimen_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/vorago_specimen.c >/dev/null || {
    echo "vorago_specimen: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/vorago_specimen stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "vorago_specimen: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh vorago_specimen bin/vorago_specimen || {
    echo "vorago_specimen: provenientia fracta"; exit 1; }
sh build/aedilis/vorago_specimen/struere.sh >/dev/null || {
    echo "vorago_specimen: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/vorago_specimen
cp build/aedilis/vorago_specimen/vorago_specimen bin/vorago_specimen || exit 1
echo "VORAGO SPECIMEN STRUCTUM: bin/vorago_specimen"
