#!/bin/bash
# tools/horologium.sh - tempus et intervalla scriptorum suitarum per
# bin/ferramenta (instrumentum domus), sine perl et sine bc. HAURITUR
# ('source'), non curritur.
#
#   hor_nunc                tempus nunc in secundis (sex digiti)
#   hor_nunc_ms             idem in millisecundis integris
#   hor_differentia A B...  A - B - ...
#   hor_minor A B           reditus 0 si A < B
#   hor_quotiens A B [N]    A / B cum N digitis fractionis (ordinarium 1)
#
# RECASUS: si bin/ferramenta abest (arbor recens: suita ipsa
# instrumenta struit), secundae INTEGRAE ex 'date' et arithmetica
# testae - tempora tunc grossa sunt, sed nihil frangitur. Electio
# SEMEL fit, cum plagula hauritur, et exportatur: horologium medio
# cursu structum cursum currentem non mutat (tempus monotonum
# instrumenti et tempus epochae 'date' inter se misceri non possunt).
# Monitum semel per arborem processuum scribitur.

if [ -z "${HOROLOGIUM_ELECTUM:-}" ]; then
    _hor_radix="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
    if [ -x "$_hor_radix/bin/ferramenta" ]; then
        HOROLOGIUM="$_hor_radix/bin/ferramenta"
    else
        HOROLOGIUM=""
        echo "horologium: bin/ferramenta abest - tempora in secundis" \
            "integris (strue: ./tools/ferramenta_struere.sh)" >&2
    fi
    HOROLOGIUM_ELECTUM=1
    export HOROLOGIUM HOROLOGIUM_ELECTUM
    unset _hor_radix
fi

hor_nunc () {
    if [ -n "$HOROLOGIUM" ]; then "$HOROLOGIUM" horologium nunc; else date +%s; fi
}

hor_nunc_ms () {
    if [ -n "$HOROLOGIUM" ]; then
        "$HOROLOGIUM" horologium nunc -ms
    else
        echo "$(($(date +%s) * 1000))"
    fi
}

hor_differentia () {
    if [ -n "$HOROLOGIUM" ]; then
        "$HOROLOGIUM" horologium differentia "$@"
    else
        local _hor_r="${1%%.*}" _hor_x
        shift
        for _hor_x in "$@"; do
            _hor_x="${_hor_x%%.*}"
            _hor_r=$((${_hor_r:-0} - ${_hor_x:-0}))
        done
        echo "$_hor_r"
    fi
}

hor_minor () {
    if [ -n "$HOROLOGIUM" ]; then
        "$HOROLOGIUM" horologium minor "$@"
    else
        local _hor_a="${1%%.*}" _hor_b="${2%%.*}"
        [ "${_hor_a:-0}" -lt "${_hor_b:-0}" ]
    fi
}

hor_quotiens () {
    if [ -n "$HOROLOGIUM" ]; then
        "$HOROLOGIUM" horologium quotiens "$@"
    else
        local _hor_a="${1%%.*}" _hor_b="${2%%.*}"
        [ "${_hor_b:-0}" -ne 0 ] || return 2
        echo "$((${_hor_a:-0} / _hor_b))"
    fi
}

export -f hor_nunc hor_nunc_ms hor_differentia hor_minor hor_quotiens
