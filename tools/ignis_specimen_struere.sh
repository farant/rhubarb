#!/bin/bash
# tools/ignis_specimen_struere.sh - fabrica bin/ignis_specimen (dolia in area;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/ignis_specimen_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/ignis_specimen.c >/dev/null || {
    echo "ignis_specimen: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/ignis_specimen stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "ignis_specimen: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh ignis_specimen bin/ignis_specimen || {
    echo "ignis_specimen: provenientia fracta"; exit 1; }
sh build/aedilis/ignis_specimen/struere.sh >/dev/null || {
    echo "ignis_specimen: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/ignis_specimen
cp build/aedilis/ignis_specimen/ignis_specimen bin/ignis_specimen || exit 1
echo "IGNIS SPECIMEN STRUCTUM: bin/ignis_specimen"
