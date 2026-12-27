#!/bin/bash
# tools/hospes.sh - quae cursores de HOSPITE scire debent: vexilla
# nexus systematis, forma archivi, numerus nucleorum, inodi. HAURITUR
# ('source'), non curritur.
#
# CUR: compile_tests.sh structuras macOS (-framework ...), -ObjC,
# -Wl,-all_load, 'stat -f' et 'sysctl' directe nominabat, ergo extra
# macOS currere non poterat. Hic UNA sedes eorum; in macOS valores
# IIDEM sunt qui olim in scripto stabant, verbum pro verbo.
#
#   HOSPES                  macos | linux | windows | posix
#   HOSPES_MACHINA          arm64 | x86_64 | alia (uname -m; aarch64
#                           = arm64) - tergum nativum officinae arm64
#                           solum emittit
#   HOSPES_NEXUS            vexilla nexus systematis (post obiecta)
#   HOSPES_NEXUS_ARCHIVI    vexillum ante archivum radicis (-ObjC)
#   HOSPES_MATHEMATICA      -lm ubi functiones mathematicae seorsum
#                           stant (in macOS vacuum); pro nexibus qui
#                           structuras macOS numquam nominabant
#   hospes_nexus_totus A    vexilla quae archivum A TOTUM nectunt
#   hospes_inodi PLAGULAE   "inodus nomen" per lineam
#   hospes_status PLAGULAE  "nomen inodus tempus mensura" per lineam
#   hospes_tempus PLAGULA   tempus mutationis (secundae ab epocha)
#   hospes_mensura PLAGULA  octeti
#   hospes_modus PLAGULA    licentiae octales ("600")
#   hospes_nuclei           nuclei ad probationes parallelas
#
# Valores CHORDAE sunt, non tabulae: operarii (bash -c) tabulas non
# hereditant. Nullum verbum spatium continet, ergo sine virgulis
# expanduntur.

case "$(uname -s)" in
    Darwin)               HOSPES="macos" ;;
    Linux)                HOSPES="linux" ;;
    MINGW*|MSYS*|CYGWIN*) HOSPES="windows" ;;
    *)                    HOSPES="posix" ;;
esac

case "$HOSPES" in
    macos)
        HOSPES_NEXUS="-framework Cocoa -framework Security -framework WebKit -framework IOKit -framework Metal -framework QuartzCore -framework AudioToolbox -framework CoreAudio -framework GameController"
        HOSPES_NEXUS_ARCHIVI="-ObjC"
        HOSPES_MATHEMATICA=""
        # suffixum variantis plagulae bibliothecae (indices manu
        # scripti: memoria_processus_$HOSPES_VARIANS)
        HOSPES_VARIANS="macos"
        ;;
    *)
        # functiones mathematicae in libm (aedilis.stml: regula
        # hospes="linux" idem dicit)
        HOSPES_NEXUS="-lm"
        HOSPES_NEXUS_ARCHIVI=""
        HOSPES_MATHEMATICA="-lm"
        HOSPES_VARIANS="posix"
        ;;
esac
case "$(uname -m)" in
    arm64|aarch64) HOSPES_MACHINA="arm64" ;;
    x86_64|amd64)  HOSPES_MACHINA="x86_64" ;;
    *)             HOSPES_MACHINA="alia" ;;
esac
export HOSPES HOSPES_NEXUS HOSPES_NEXUS_ARCHIVI HOSPES_MATHEMATICA
export HOSPES_MACHINA
export HOSPES_VARIANS

HOSPES_FERRAMENTA="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)/bin/ferramenta"
export HOSPES_FERRAMENTA

hospes_nexus_totus () {
    case "$HOSPES" in
        macos) echo "-Wl,-all_load $1" ;;
        *)     echo "-Wl,--whole-archive $1 -Wl,--no-whole-archive" ;;
    esac
}

# FACTA PLAGULARUM: per bin/ferramenta status (instrumentum domus:
# campi nominati, hospes nihil refert). RECASUS si abest (arbor recens)
# aut vetus est (exitus 2, nihil scriptum): 'stat' systematis, forma BSD
# aut GNU. Uterque modus eosdem valores dat et nexus symbolicos
# sequitur, ergo mutatio medio cursu nihil turbat.
#   $1 = campi ferramenti, $2 = forma BSD, $3 = forma GNU
_hospes_facta () {
    local campi="$1" bsd="$2" gnu="$3"
    shift 3
    if [ -x "$HOSPES_FERRAMENTA" ]; then
        # shellcheck disable=SC2086 (campi consulto scissi)
        "$HOSPES_FERRAMENTA" status $campi "$@" 2>/dev/null
        local exitus=$?
        [ "$exitus" -eq 2 ] || return "$exitus"
    fi
    case "$HOSPES" in
        macos) stat -L -f "$bsd" "$@" 2>/dev/null ;;
        *)     stat -L -c "$gnu" "$@" 2>/dev/null ;;
    esac
}

hospes_inodi () { _hospes_facta "-inodus -via" '%i %N' '%i %n' "$@"; }

hospes_status () {
    _hospes_facta "-via -inodus -tempus -mensura" \
        '%N %i %m %z' '%n %i %Y %s' "$@"
}

# plagulae unius: tempus mutationis (secundae ab epocha), octeti,
# licentiae octales ("600")
hospes_tempus () { _hospes_facta -tempus %m %Y "$1"; }
hospes_mensura () { _hospes_facta -mensura %z %s "$1"; }
hospes_modus () { _hospes_facta -modus %Lp %a "$1"; }

hospes_nuclei () {
    case "$HOSPES" in
        macos)
            sysctl -n hw.perflevel0.physicalcpu 2>/dev/null \
                || sysctl -n hw.ncpu 2>/dev/null || echo 4
            ;;
        *)
            nproc 2>/dev/null || echo 4
            ;;
    esac
}

export -f hospes_nexus_totus hospes_inodi hospes_status hospes_nuclei
export -f hospes_tempus hospes_mensura hospes_modus _hospes_facta
