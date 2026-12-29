#!/bin/bash
# tools/vulcanus_struere.sh - fabrica bin/vulcanus (demonstratio terrae;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/vulcanus_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/vulcanus.c >/dev/null || {
    echo "vulcanus: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/vulcanus stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "vulcanus: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh vulcanus bin/vulcanus || {
    echo "vulcanus: provenientia fracta"; exit 1; }
sh build/aedilis/vulcanus/struere.sh >/dev/null || {
    echo "vulcanus: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/vulcanus
cp build/aedilis/vulcanus/vulcanus bin/vulcanus || exit 1
echo "VULCANUS STRUCTUM: bin/vulcanus"
