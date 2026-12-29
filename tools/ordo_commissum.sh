#!/bin/bash
# tools/ordo_commissum.sh - quid in arbore sit: HAURITUR ab ordo.sh (cum
# tessera petitur) et ab ordo_intus.sh (cum cursus coepit). Cursus enim
# probat quod in arbore est cum COEPIT, non cum petitus est.
#
# commissum_notare <directorium>: commissum breve; "+N" si quid in arbore
# nondum commissum est (N = digestum mutationum: mutationes aliae, numerus
# alius; plagularum novarum nomina solum). Extra git: nihil. Sera indicis
# numquam capitur.
commissum_notare () {
    local c m
    c="$(git -C "$1" rev-parse --short=9 HEAD 2>/dev/null)" || return 0
    m="$(git --no-optional-locks -C "$1" status --porcelain 2>/dev/null)"
    if [ -n "$m" ]; then
        m="$( { printf '%s\n' "$m"; git --no-optional-locks -C "$1" diff HEAD 2>/dev/null; } | cksum)"
        c="$c+${m%% *}"
    fi
    printf '%s\n' "$c"
}
