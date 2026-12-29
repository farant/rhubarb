#!/bin/bash
# tools/harena_struere.sh - fabrica bin/harena (conclave certaminis;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/harena_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/harena.c >/dev/null || {
    echo "harena: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/harena stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "harena: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh harena bin/harena || {
    echo "harena: provenientia fracta"; exit 1; }
sh build/aedilis/harena/struere.sh >/dev/null || {
    echo "harena: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/harena
cp build/aedilis/harena/harena bin/harena || exit 1
echo "HARENA STRUCTUM: bin/harena"
