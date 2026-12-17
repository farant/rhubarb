#!/bin/bash
# tools/ferramenta_struere.sh - fabrica bin/ferramenta (instrumenta
# parva scriptorum: json, horologium; exemplar tools/arca_struere.sh):
# clausura per aedilem, provenientia, structura, installatio per rm + cp
# (signatura codicis).
#
# Usus: ./tools/ferramenta_struere.sh
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
mkdir -p bin

# Windows (Git Bash): MSVC, clausura eadem, sine fabrica
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        exec ./tools/windows/instrumentum_struere.sh ferramenta ;;
esac

# arbor frigida: aedilis primum, ut scriptum hoc SOLUM sufficiat
[ -x bin/aedilis ] || ./tools/aedilis_struere.sh >/dev/null || {
    echo "ferramenta: aedilis non structus"; exit 1; }
bin/aedilis tools/ferramenta.c >/dev/null || {
    echo "ferramenta: aedilis fracta"; exit 1; }
# provenientia (fabrica T7): digestum ingressuum in binarium scribitur;
# 'bin/fabrica iudicare' bin/ferramenta stalum nominat cum fons mutatur
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >/dev/null || {
    echo "ferramenta: fabrica non structa"; exit 1; }
./tools/provenientia_scribere.sh ferramenta bin/ferramenta || {
    echo "ferramenta: provenientia fracta"; exit 1; }
sh build/aedilis/ferramenta/struere.sh >/dev/null || {
    echo "ferramenta: structura fracta"; exit 1; }
# SIGNATURA: destinatio TOLLENDA ante copiam (macOS signaturam codicis
# per vnode condit; 'cp' super binarium quod modo cucurrit SIGKILL
# intermittentem parit - vide tools/negotia_struere.sh).
rm -f bin/ferramenta
cp build/aedilis/ferramenta/ferramenta bin/ferramenta || exit 1
echo "FERRAMENTA STRUCTA: bin/ferramenta"
