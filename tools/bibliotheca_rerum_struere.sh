#!/bin/bash
# tools/bibliotheca_rerum_struere.sh - fabrica bin/bibliotheca_rerum (index rerum;
# exemplar tools/negotia_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/bibliotheca_rerum_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/bibliotheca_rerum.c >/dev/null || {
    echo "bibliotheca_rerum: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/bibliotheca_rerum stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "bibliotheca_rerum: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh bibliotheca_rerum bin/bibliotheca_rerum || {
    echo "bibliotheca_rerum: provenientia fracta"; exit 1; }
sh build/aedilis/bibliotheca_rerum/struere.sh >/dev/null || {
    echo "bibliotheca_rerum: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/bibliotheca_rerum
cp build/aedilis/bibliotheca_rerum/bibliotheca_rerum bin/bibliotheca_rerum || exit 1
echo "BIBLIOTHECA RERUM STRUCTA: bin/bibliotheca_rerum"
