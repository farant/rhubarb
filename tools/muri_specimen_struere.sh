#!/bin/bash
# tools/muri_specimen_struere.sh - fabrica bin/muri_specimen
# (include/muri_specimen.h;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/muri_specimen_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/muri_specimen.c >/dev/null || {
    echo "muri_specimen: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/muri_specimen stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "muri_specimen: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh muri_specimen bin/muri_specimen || {
    echo "muri_specimen: provenientia fracta"; exit 1; }
sh build/aedilis/muri_specimen/struere.sh >/dev/null || {
    echo "muri_specimen: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/muri_specimen
cp build/aedilis/muri_specimen/muri_specimen bin/muri_specimen || exit 1
echo "MURI_SPECIMEN STRUCTUM: bin/muri_specimen"
