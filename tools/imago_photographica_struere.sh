#!/bin/bash
# tools/imago_photographica_struere.sh - fabrica
# bin/imago_photographica (imago-photographica-plan T8; exemplar
# tools/negotia_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/imago_photographica_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/imago_photographica.c >/dev/null || {
    echo "imago_photographica: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/imago_photographica stalum nominat cum
# fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "imago_photographica: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh imago_photographica bin/imago_photographica || {
    echo "imago_photographica: provenientia fracta"; exit 1; }
sh build/aedilis/imago_photographica/struere.sh >/dev/null || {
    echo "imago_photographica: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/imago_photographica
cp build/aedilis/imago_photographica/imago_photographica bin/imago_photographica || exit 1
echo "IMAGO_PHOTOGRAPHICA STRUCTUM: bin/imago_photographica"
