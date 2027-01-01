#!/bin/bash
# tools/heros_theatrum_struere.sh - fabrica bin/heros_theatrum
# (include/heros_scaenae.h;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/heros_theatrum_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/heros_theatrum.c >/dev/null || {
    echo "heros_theatrum: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/heros_theatrum stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "heros_theatrum: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh heros_theatrum bin/heros_theatrum || {
    echo "heros_theatrum: provenientia fracta"; exit 1; }
sh build/aedilis/heros_theatrum/struere.sh >/dev/null || {
    echo "heros_theatrum: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/heros_theatrum
cp build/aedilis/heros_theatrum/heros_theatrum bin/heros_theatrum || exit 1
echo "HEROS_THEATRUM STRUCTUM: bin/heros_theatrum"
