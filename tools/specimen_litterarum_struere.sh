#!/bin/bash
# tools/specimen_litterarum_struere.sh - fabrica bin/specimen_litterarum (pagina exemplaris linguarum;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/specimen_litterarum_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/specimen_litterarum.c >/dev/null || {
    echo "specimen_litterarum: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/specimen_litterarum stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "specimen_litterarum: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh specimen_litterarum bin/specimen_litterarum || {
    echo "specimen_litterarum: provenientia fracta"; exit 1; }
sh build/aedilis/specimen_litterarum/struere.sh >/dev/null || {
    echo "specimen_litterarum: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/specimen_litterarum
cp build/aedilis/specimen_litterarum/specimen_litterarum bin/specimen_litterarum || exit 1
echo "SPECIMEN LITTERARUM STRUCTUM: bin/specimen_litterarum"
