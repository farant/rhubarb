#!/bin/bash
# tools/ambulator_struere.sh - fabrica bin/ambulator (issues/00634;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/ambulator_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/ambulator.c >/dev/null || {
    echo "ambulator: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/ambulator stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "ambulator: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh ambulator bin/ambulator || {
    echo "ambulator: provenientia fracta"; exit 1; }
sh build/aedilis/ambulator/struere.sh >/dev/null || {
    echo "ambulator: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/ambulator
cp build/aedilis/ambulator/ambulator bin/ambulator || exit 1
echo "AMBULATOR STRUCTUM: bin/ambulator"
