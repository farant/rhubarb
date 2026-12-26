#!/bin/bash
# tools/orbis_struere.sh - fabrica bin/orbis
# (project-specs/orbis-spec.md;
# exemplar tools/quadratum_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/orbis_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/orbis.c >/dev/null || {
    echo "orbis: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/orbis stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "orbis: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh orbis bin/orbis || {
    echo "orbis: provenientia fracta"; exit 1; }
sh build/aedilis/orbis/struere.sh >/dev/null || {
    echo "orbis: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/orbis
cp build/aedilis/orbis/orbis bin/orbis || exit 1
echo "ORBIS STRUCTUM: bin/orbis"
