#!/bin/bash
# tools/ductus_generare.sh - lib/ductus_tabula.c ex KanjiVG (ductus.h)
#
# KanjiVG in arbore non iacet: git clone --depth 1
# https://github.com/KanjiVG/kanjivg alibi, deinde
#
# Usus: ./tools/ductus_generare.sh VIA_KANJIVG
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
[ -d "${1:-}/kanji" ] || {
    echo "usus: ductus_generare.sh VIA_KANJIVG (clona KanjiVG)" >&2
    exit 2; }
bin/aedilis tools/ductus_generare.c >/dev/null || {
    echo "ductus_generare: aedilis fracta" >&2; exit 2; }
sh build/aedilis/ductus_generare/struere.sh >/dev/null || {
    echo "ductus_generare: structura fracta" >&2; exit 2; }
build/aedilis/ductus_generare/ductus_generare "$1/kanji" \
    lib/ductus_tabula.c
