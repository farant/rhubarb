#!/bin/bash
# tools/scansio_iudicare_struere.sh - fabrica bin/scansio_iudicare (parietes sine via; tools/scansio_iudicare.c;
# exemplar tools/moderamen_struere.sh): clausura per aedilem,
# provenientia, structura, installatio per rm + cp (signatura codicis).
#
# Usus: ./tools/scansio_iudicare_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

bin/aedilis tools/scansio_iudicare.c >/dev/null || {
    echo "scansio_iudicare: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/scansio_iudicare stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "scansio_iudicare: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh scansio_iudicare bin/scansio_iudicare || {
    echo "scansio_iudicare: provenientia fracta"; exit 1; }
sh build/aedilis/scansio_iudicare/struere.sh >/dev/null || {
    echo "scansio_iudicare: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/scansio_iudicare
cp build/aedilis/scansio_iudicare/scansio_iudicare bin/scansio_iudicare || exit 1
echo "SCANSIO_IUDICARE STRUCTUM: bin/scansio_iudicare"
