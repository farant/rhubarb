#!/bin/bash
# tools/ductus_generare.sh - lib/ductus_tabula.c ex KanjiVG (ductus.h)
#
# KanjiVG in arbore non iacet: git clone --depth 1
# https://github.com/KanjiVG/kanjivg alibi, deinde
#
# Usus: ./tools/ductus_generare.sh VIA_KANJIVG
#       ./tools/ductus_generare.sh -probare   # tabula intacta? 0/1
#
# -probare: fons abest, ergo regenerari nequit; digestum tabulae saltem
# probat eam manu mutatam non esse (porta: generata_iudicare.sh). Post
# regenerationem DIGESTUM renova.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
DIGESTUM="af7cc59ed33805130e6e5bd8ae1ec6919610781e385f7f79eedcc1e1dc1e36de"
if [ "${1:-}" = "-probare" ]; then
    if command -v sha256sum >/dev/null 2>&1; then
        D="$(sha256sum < lib/ductus_tabula.c)"
    else
        D="$(shasum -a 256 < lib/ductus_tabula.c)"
    fi
    [ "${D%% *}" = "$DIGESTUM" ] && exit 0
    echo "lib/ductus_tabula.c MUTATA: digestum aliud est"
    exit 1
fi
[ -d "${1:-}/kanji" ] || {
    echo "usus: ductus_generare.sh VIA_KANJIVG (clona KanjiVG)" >&2
    exit 2; }
bin/aedilis tools/ductus_generare.c >/dev/null || {
    echo "ductus_generare: aedilis fracta" >&2; exit 2; }
sh build/aedilis/ductus_generare/struere.sh >/dev/null || {
    echo "ductus_generare: structura fracta" >&2; exit 2; }
build/aedilis/ductus_generare/ductus_generare "$1/kanji" \
    lib/ductus_tabula.c
