#!/bin/bash
# tools/mundi_vestigia_struere.sh - fabrica bin/mundi_vestigia
# (include/mundi_vestigia.h;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/mundi_vestigia_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/mundi_vestigia.c >/dev/null || {
    echo "mundi_vestigia: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/mundi_vestigia stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "mundi_vestigia: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh mundi_vestigia bin/mundi_vestigia || {
    echo "mundi_vestigia: provenientia fracta"; exit 1; }
sh build/aedilis/mundi_vestigia/struere.sh >/dev/null || {
    echo "mundi_vestigia: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/mundi_vestigia
cp build/aedilis/mundi_vestigia/mundi_vestigia bin/mundi_vestigia || exit 1
echo "MUNDI_VESTIGIA STRUCTUM: bin/mundi_vestigia"
