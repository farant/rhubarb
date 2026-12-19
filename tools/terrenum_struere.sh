#!/bin/bash
# tools/terrenum_struere.sh - fabrica bin/terrenum
# (project-specs/terrenum-spec.md;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/terrenum_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/terrenum.c >/dev/null || {
    echo "terrenum: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/terrenum stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "terrenum: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh terrenum bin/terrenum || {
    echo "terrenum: provenientia fracta"; exit 1; }
sh build/aedilis/terrenum/struere.sh >/dev/null || {
    echo "terrenum: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/terrenum
cp build/aedilis/terrenum/terrenum bin/terrenum || exit 1
echo "TERRENUM STRUCTUM: bin/terrenum"
