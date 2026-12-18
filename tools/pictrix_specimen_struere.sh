#!/bin/bash
# tools/pictrix_specimen_struere.sh - fabrica bin/pictrix_specimen
# (project-specs/pictura-gpu-spec.md gradus I;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/pictrix_specimen_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/pictrix_specimen.c >/dev/null || {
    echo "pictrix_specimen: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/pictrix_specimen stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "pictrix_specimen: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh pictrix_specimen bin/pictrix_specimen || {
    echo "pictrix_specimen: provenientia fracta"; exit 1; }
sh build/aedilis/pictrix_specimen/struere.sh >/dev/null || {
    echo "pictrix_specimen: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/pictrix_specimen
cp build/aedilis/pictrix_specimen/pictrix_specimen bin/pictrix_specimen || exit 1
echo "PICTRIX SPECIMEN STRUCTUM: bin/pictrix_specimen"
