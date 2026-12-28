#!/bin/bash
# tools/saltator_struere.sh - fabrica bin/saltator (ludus alter;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/saltator_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/saltator.c >/dev/null || {
    echo "saltator: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/saltator stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "saltator: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh saltator bin/saltator || {
    echo "saltator: provenientia fracta"; exit 1; }
sh build/aedilis/saltator/struere.sh >/dev/null || {
    echo "saltator: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/saltator
cp build/aedilis/saltator/saltator bin/saltator || exit 1
echo "SALTATOR STRUCTUM: bin/saltator"
