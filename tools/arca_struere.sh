#!/bin/bash
# tools/arca_struere.sh - fabrica bin/arca (arca-plan-2 T10;
# exemplar tools/negotia_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/arca_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/arca.c >/dev/null || {
    echo "arca: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/arca stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "arca: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh arca bin/arca || {
    echo "arca: provenientia fracta"; exit 1; }
sh build/aedilis/arca/struere.sh >/dev/null || {
    echo "arca: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/arca
cp build/aedilis/arca/arca bin/arca || exit 1
echo "ARCA STRUCTUM: bin/arca"
