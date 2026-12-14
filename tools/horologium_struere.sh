#!/bin/bash
# tools/horologium_struere.sh - fabrica bin/horologium (tempus et
# intervalla scriptorum suitarum; exemplar tools/arca_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/horologium_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/horologium.c >/dev/null || {
    echo "horologium: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/horologium stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "horologium: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh horologium bin/horologium || {
    echo "horologium: provenientia fracta"; exit 1; }
sh build/aedilis/horologium/struere.sh >/dev/null || {
    echo "horologium: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/horologium
cp build/aedilis/horologium/horologium bin/horologium || exit 1
echo "HOROLOGIUM STRUCTUM: bin/horologium"
