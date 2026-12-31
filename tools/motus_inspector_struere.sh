#!/bin/bash
# tools/motus_inspector_struere.sh - fabrica bin/motus_inspector
# (include/motus_iudex.h;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/motus_inspector_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/motus_inspector.c >/dev/null || {
    echo "motus_inspector: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/motus_inspector stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "motus_inspector: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh motus_inspector bin/motus_inspector || {
    echo "motus_inspector: provenientia fracta"; exit 1; }
sh build/aedilis/motus_inspector/struere.sh >/dev/null || {
    echo "motus_inspector: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/motus_inspector
cp build/aedilis/motus_inspector/motus_inspector bin/motus_inspector || exit 1
echo "MOTUS_INSPECTOR STRUCTUM: bin/motus_inspector"
