#!/bin/bash
# tools/motus_officina_struere.sh - fabrica bin/motus_officina
# (include/heros_gestus.h;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/motus_officina_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/motus_officina.c >/dev/null || {
    echo "motus_officina: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/motus_officina stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "motus_officina: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh motus_officina bin/motus_officina || {
    echo "motus_officina: provenientia fracta"; exit 1; }
sh build/aedilis/motus_officina/struere.sh >/dev/null || {
    echo "motus_officina: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/motus_officina
cp build/aedilis/motus_officina/motus_officina bin/motus_officina || exit 1
echo "MOTUS_OFFICINA STRUCTUM: bin/motus_officina"
