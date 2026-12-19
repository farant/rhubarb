#!/bin/bash
# tools/umbrator_struere.sh - fabrica bin/umbrator (umbrator-spec VI;
# exemplar tools/negotia_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/umbrator_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/umbrator.c >/dev/null || {
    echo "umbrator: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/umbrator stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "umbrator: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh umbrator bin/umbrator || {
    echo "umbrator: provenientia fracta"; exit 1; }
sh build/aedilis/umbrator/struere.sh >/dev/null || {
    echo "umbrator: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/umbrator
cp build/aedilis/umbrator/umbrator bin/umbrator || exit 1
echo "UMBRATOR STRUCTUM: bin/umbrator"
