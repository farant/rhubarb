#!/bin/bash
# <cursus titulus="umbrator/compile_probationes.sh" versio="I"/>
# CHASSIS CURSUUM (analytica T6; exemplar toml): cursus in annalibus
source "$(dirname "${BASH_SOURCE[0]}")/../tools/cursus.sh"

# Effusio cursus ultimi semper in build/test_logs/umbrator.log
# radicis (stdout + stderr; codex exitus per PIPESTATUS servatus).
# <porta titulus="umbrator" tegit="materia/fontes/* umbrator/*.sh umbrator/aedificatio.stml umbrator/fontes/* umbrator/grammatica/* umbrator/probationes/* lib/umbratores/* probationes/fixa/pictrix/*" currit="tools/fabrica.c" translatio="numquam"/>
if [ -z "${UMBRATOR_PROBATIONES_EFFUSIO:-}" ]; then
    export UMBRATOR_PROBATIONES_EFFUSIO=1
    # effusio in plagula TEMPORARIA extra arborem, post cursum in locum
    # movetur: bin/fabrica arborem totam ante et post actionem
    # photographat - log in arbore crescens actionem 'scripsit extra
    # vestigium' faceret (vide toml/compile_probationes.sh)
    mkdir -p "$(dirname "$0")/../build/test_logs"
    _effusio="$(mktemp "${TMPDIR:-/tmp}/umbrator.log.XXXXXX")"
    "$0" "$@" 2>&1 | tee "$_effusio"
    _rc="${PIPESTATUS[0]}"
    mv -f "$_effusio" "$(dirname "$0")/../build/test_logs/umbrator.log"
    exit "$_rc"
fi

# umbrator/compile_probationes.sh - IANUA probationum umbrator (exemplar
# toml/compile_probationes.sh). Suita est compositum
# probationes_umbrator (umbrator/aedificatio.stml): quaeque probatio actio sua,
# verdictum clavatum iis quae legit. 'bin/fabrica probare' membra stala
# currit (acta impressa), fresca SERVAT ('servata', linea 'servatae N/M'
# cum causa iudicis) - eadem vocatio ac porta (silva.py).
#
# Usage:
#   ./umbrator/compile_probationes.sh              # omnes (fresca servata)
#   ./umbrator/compile_probationes.sh lector       # quarum titulus "lector" continet
#   ./umbrator/compile_probationes.sh -vis [...]   # omnes (electae) iterum
#
# Exitus: 0 sanum, 1 fractae, 2 NULLA CURSA (filtrum sine paribus,
# fabrica occupata aut declarationes fractae).

set -u
RADIX_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$RADIX_DIR" || exit 2
[ -x bin/fabrica ] || ./tools/fabrica_struere.sh >&2 \
    || { echo "FRACTA: bin/fabrica struere nequit - NULLA PROBATIO CURSA"; exit 2; }
# SERA CURSORIS (tools/sera.sh; porta sera VIII): cursus duo eiusdem
# suitae - secundus exspectat (ad SERA_TECTUM), deinde exitus 2. Sine
# 'exec': trap EXIT seram dimittit (exec eum perderet, sera vetus
# maneret)
source "$RADIX_DIR/tools/sera.sh"
sera_capere "$RADIX_DIR/umbrator/build/cursor.sera" || exit 2
bin/fabrica probare probationes_umbrator "$@"
exit $?
