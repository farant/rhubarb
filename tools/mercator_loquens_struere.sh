#!/bin/bash
# tools/mercator_loquens_struere.sh - fabrica bin/mercator_loquens (mercator Iaponice loquitur;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/mercator_loquens_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/mercator_loquens.c >/dev/null || {
    echo "mercator_loquens: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/mercator_loquens stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "mercator_loquens: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh mercator_loquens bin/mercator_loquens || {
    echo "mercator_loquens: provenientia fracta"; exit 1; }
sh build/aedilis/mercator_loquens/struere.sh >/dev/null || {
    echo "mercator_loquens: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/mercator_loquens
cp build/aedilis/mercator_loquens/mercator_loquens bin/mercator_loquens || exit 1
echo "MERCATOR LOQUENS STRUCTUM: bin/mercator_loquens"
