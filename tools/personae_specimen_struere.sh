#!/bin/bash
# tools/personae_specimen_struere.sh - fabrica bin/personae_specimen (personae spectandae;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/personae_specimen_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/personae_specimen.c >/dev/null || {
    echo "personae_specimen: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/personae_specimen stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "personae_specimen: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh personae_specimen bin/personae_specimen || {
    echo "personae_specimen: provenientia fracta"; exit 1; }
sh build/aedilis/personae_specimen/struere.sh >/dev/null || {
    echo "personae_specimen: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/personae_specimen
cp build/aedilis/personae_specimen/personae_specimen bin/personae_specimen || exit 1
echo "PERSONAE_SPECIMEN STRUCTUM: bin/personae_specimen"
