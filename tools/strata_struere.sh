#!/bin/bash
# tools/strata_struere.sh - fabrica bin/strata (strata machinae ludorum;
# exemplar tools/negotia_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/strata_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/strata.c >/dev/null || {
    echo "strata: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/strata stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "strata: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh strata bin/strata || {
    echo "strata: provenientia fracta"; exit 1; }
sh build/aedilis/strata/struere.sh >/dev/null || {
    echo "strata: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/strata
cp build/aedilis/strata/strata bin/strata || exit 1
echo "STRATA STRUCTA: bin/strata"
