#!/bin/bash
# tools/fila_sanitare.sh - SANITATOR FILORUM: suitae quae fila gignunt
# (stamen, opifices, et usores eorum) sub ThreadSanitizer aedificantur
# et currunt. Cursus qui cursum datorum (data race) continet monitum
# 'WARNING: ThreadSanitizer' scribit: porta tum fracta est.
# (project-specs/opifices-spec.md, sectio VII)
#
# Soror tools/sonda.sh (ASan + UBSan): clausura per bin/aedilis,
# scriptum et obiecta PROPRIA in build/fila_sanitare/<T>/, vexilla
# '-O2 -g' -> '-O1 -g -fno-omit-frame-pointer -fsanitize=thread',
# '-Werror' demptum. Substitutio probatur (transformatio tacita nihil
# probat). ThreadSanitizer cum ASan misceri non potest: porta sua.
#
# LIMES HONESTUS: sanitator cursus videt qui in HOC cursu accidunt.
# Regula R6 (opifices.h: bibliothecae lectae) cetera tegit.
#
# Usus: ./tools/fila_sanitare.sh [VIA.c ...]
#   sine argumentis: probationes/probatio_stamen.c et
#   probationes/probatio_opifices.c
# Effusio: per suitam linea
#   FILA <T>: exitus N · ThreadSanitizer: K monita
# et in fine 'FILA SANA' aut 'FILA FRACTA: M'.
# Exitus: 0 sana · 1 fracta · 2 usus aut structura fracta · 3
#   sanitator in hac machina non currit (nec sana nec fracta)
#
# MACHINAE (2026-12-22): Ubuntu 24.04 (clang 18) currit. Mac mini
# (macOS 27.2, clang 15 instrumentorum lineae mandatorum) NON currit:
# bibliotheca sanitatoris vetus systema novum non intercipit
# ('Interceptors are not working') - exitus 3, non porta rubra.
set -u
RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$RADIX" || exit 2
[ -x bin/aedilis ] || { echo "fila_sanitare: bin/aedilis deest (./tools/aedilis_struere.sh)" >&2; exit 2; }
if [ $# -eq 0 ]; then
    set -- probationes/probatio_stamen.c probationes/probatio_opifices.c
fi
NOVA="-O1 -g -fno-omit-frame-pointer -fsanitize=thread"
MORA="${FILA_MORA:-300}"
mala=0
for VIA in "$@"; do
    [ -f "$VIA" ] || { echo "fila_sanitare: plagula abest: $VIA" >&2; exit 2; }
    T=$(basename "$VIA" .c)
    D="$RADIX/build/fila_sanitare/$T"
    mkdir -p "$D/obiecta"
    if ! bin/aedilis "$VIA" --exitus "$D" --obiecta "$D/obiecta" > "$D/aedilis.log" 2>&1; then
        sed 's/^/  /' "$D/aedilis.log" | tail -5 >&2
        echo "fila_sanitare: aedilis fracta ($T)" >&2; exit 2
    fi
    sed -e "s/^VEXILLA=\"\\(.*\\) -O2 -g\"\$/VEXILLA=\"\\1 $NOVA\"/" -e '/^VEXILLA=/s/ -Werror//' \
        "$D/struere.sh" > "$D/struere_fila.sh"
    if ! grep -qF -- " $NOVA\"" "$D/struere_fila.sh"; then
        echo "fila_sanitare: substitutio vexillorum defecit ($D/struere.sh) - nihil aedificatum" >&2; exit 2
    fi
    if ! sh "$D/struere_fila.sh" > "$D/struere.log" 2>&1; then
        grep -E 'error|Undefined|undefined' "$D/struere.log" | head -8 >&2
        echo "fila_sanitare: structura fracta ($D/struere.log)" >&2; exit 2
    fi
    [ -x "$D/$T" ] || { echo "fila_sanitare: binarium absens ($D/$T)" >&2; exit 2; }
    TSAN_OPTIONS="halt_on_error=0" "$D/$T" > "$D/effusio.log" 2>&1 &
    PID=$!
    initium=$SECONDS
    custodia=""
    while kill -0 "$PID" 2>/dev/null; do
        if [ $(( SECONDS - initium )) -gt "$MORA" ]; then
            kill -9 "$PID" 2>/dev/null; custodia=" · CUSTODIA: mora excessa (> $MORA s)"; break
        fi
        sleep 0.5
    done
    wait "$PID" 2>/dev/null
    rc=$?
    if grep -q 'Interceptors are not working' "$D/effusio.log"; then
        echo "FILA $T: sanitator in hac machina non currit (bibliotheca sanitatoris systema non intercipit)"
        echo "FILA NON CURSA"
        exit 3
    fi
    monita=$(grep -c 'WARNING: ThreadSanitizer' "$D/effusio.log")
    echo "FILA $T: exitus $rc · ThreadSanitizer: $monita monita$custodia"
    if [ "$rc" -ne 0 ] || [ "$monita" -ne 0 ]; then
        grep -A6 -m2 'WARNING: ThreadSanitizer' "$D/effusio.log" | cut -c1-160
        mala=$(( mala + 1 ))
    fi
done
if [ "$mala" -ne 0 ]; then
    echo "FILA FRACTA: $mala"
    exit 1
fi
echo "FILA SANA"
exit 0
