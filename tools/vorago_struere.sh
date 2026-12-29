#!/bin/bash
# tools/vorago_struere.sh - fabrica bin/vorago (foramen in prato;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/vorago_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

[ -x bin/aedilis ] || ./tools/aedilis_struere.sh >&2 || exit 1
bin/aedilis tools/vorago.c >/dev/null || {
    echo "vorago: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/vorago stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "vorago: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh vorago bin/vorago || {
    echo "vorago: provenientia fracta"; exit 1; }
sh build/aedilis/vorago/struere.sh >/dev/null || {
    echo "vorago: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/vorago
cp build/aedilis/vorago/vorago bin/vorago || exit 1
echo "VORAGO STRUCTUM: bin/vorago"
