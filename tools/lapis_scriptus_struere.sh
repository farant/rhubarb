#!/bin/bash
# tools/lapis_scriptus_struere.sh - fabrica bin/lapis_scriptus (lapis sub musco, littera sequenda;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/lapis_scriptus_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/lapis_scriptus.c >/dev/null || {
    echo "lapis_scriptus: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/lapis_scriptus stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "lapis_scriptus: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh lapis_scriptus bin/lapis_scriptus || {
    echo "lapis_scriptus: provenientia fracta"; exit 1; }
sh build/aedilis/lapis_scriptus/struere.sh >/dev/null || {
    echo "lapis_scriptus: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/lapis_scriptus
cp build/aedilis/lapis_scriptus/lapis_scriptus bin/lapis_scriptus || exit 1
echo "LAPIS SCRIPTUS STRUCTUM: bin/lapis_scriptus"
