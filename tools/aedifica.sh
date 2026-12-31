#!/bin/bash
# tools/aedifica.sh - LOCI AEDIFICATIONUM in Windows: ad summum duae
# aedificationes simul in machina una, prioritate humili, ex quacumque
# arbore. Probationes numquam exspectant nec exspectantur: ordo suus est
# (tools/ordo.sh idem programma, sedes altera ~/.rhubarb/aedificatio).
#
# usus (ex quacumque arbore, etiam vetere):
#   bash ~/.rhubarb/aedifica.sh MANDATUM...   e.g.
#   bash ~/.rhubarb/aedifica.sh ./tools/windows/instrumentum_struere.sh ambulator
#   bash ~/.rhubarb/aedifica.sh -quis         quis aedificet, quis exspectet
# ex hac arbore:
#   ./tools/aedifica.sh -institue             exemplar illud ponit
#
# LEX: duae simul, numquam duae in arbore una; dum ludus noster
# fenestram visibilem habet, UNA (ludus XV minutas extra frontem neminem
# tenet; inspectio quae deficit neminem tenet). Cursui MENSURAE ceditur
# DUM IN ORDINE STATUR, ad summum X minutas; intra locum ordo.sh -quies
# statim redit. In mandato NIHIL EXSPECTA: locus otiosus alios tenet.
# Aedificatio quae X minutas vix laborat aut nihil scribit monetur (-quis
# et exspectantibus), numquam occiditur. Exspectans in stderr dicit quid
# exspectet. Effusio et exitus mandati intacta; stdin vacuus. Vocans
# interruptus (INT, TERM) aedificationem tollit; processus mortuus locum
# statim reddit. Intra cursum probationum, intra aedificationem aliam et
# extra Windows: mandatum statim currit. Ordo qui deficit neminem tenet.
# In mandato solum AEDIFICA: cursus probationum intra locum positus
# locum teneret dum in ordine suo exspectat.
#
# INSTITUTIO: exemplar totum in directorio novo ponitur (versio-DIGESTUM),
# deinde ~/.rhubarb/aedifica.sh uno gradu (mv) mutatur: nemo inter duo
# exemplaria cadit, versiones priores manent. Porta: aedifica_fumus.sh.
set -u
HIC="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SEDES_AED="${AEDIFICATIO_SEDES:-$HOME/.rhubarb/aedificatio}"
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) ;;
    *) [ "${1:-}" = -quis ] || [ "${1:-}" = -institue ] && { echo "aedifica: extra Windows nihil"; exit 0; }
       exec "$@" ;;
esac

if [ "${1:-}" = -institue ]; then
    source "$HIC/ordo_struere.sh" || exit 2
    PORTA_AED="${2:-$HOME/.rhubarb/aedifica.sh}"
    signum="$(cat "$HIC"/{aedifica,ordo,ordo_intus,ordo_commissum}.sh "$BINARIUM" | cksum | cut -d' ' -f1)"
    versio="$SEDES_AED/versio-$signum"
    if [ ! -d "$versio" ]; then
        nova="$SEDES_AED/nova-$$"
        mkdir -p "$nova/tools" && cp "$HIC"/{aedifica,ordo,ordo_intus,ordo_commissum}.sh "$nova/tools/" \
            && cp "$BINARIUM" "$nova/ordo.exe" && mv "$nova" "$versio" || exit 2
    fi
    printf '#!/bin/bash\n# ex tools/aedifica.sh -institue; usus ibi\nexec bash "%s/tools/aedifica.sh" "$@"\n' "$versio" > "$PORTA_AED.$$" \
        && chmod +x "$PORTA_AED.$$" && mv -f "$PORTA_AED.$$" "$PORTA_AED" || exit 2
    echo "INSTITUTUM: $PORTA_AED -> $versio"; exit 0
fi

export ORDO_SILENTIUM_S="${ORDO_SILENTIUM_S:-600}"
[ -x "$HIC/../ordo.exe" ] && export ORDO_BINARIUM="$HIC/../ordo.exe"
in_loco () { ORDO_SEDES="$SEDES_AED/ordo" bash "$HIC/ordo.sh" "$@"; }
[ "${1:-}" = -quis ] && { in_loco -quis | sed "s/: nihil novi incipit donec clauditur.*/: dum luditur una aedificatio simul/"; exit "${PIPESTATUS[0]}"; }
# intra locum: mandatum currit dum vocans vivit
if [ "${1:-}" = -intus ]; then
    vocans="$2"; shift 2
    unset ORDO_BINARIUM; export AEDIFICATIO_INTUS=1
    nice -n 10 "$@" & opus=$!
    tail --pid="$vocans" -f /dev/null & custos=$!
    wait -n "$opus" "$custos"
    if kill -0 "$custos" 2>/dev/null || ! kill -0 "$opus" 2>/dev/null; then
        kill "$custos" 2>/dev/null; wait "$custos" 2>/dev/null
        wait "$opus"; exit $?
    fi
    exit 143      # vocans periit: ordo reliquos occidit
fi
[ $# -gt 0 ] || { echo "usus: aedifica.sh MANDATUM... | -quis | -institue" >&2; exit 2; }
if [ -n "${ORDO_INTUS:-}" ] || [ -n "${AEDIFICATIO_INTUS:-}" ]; then exec "$@"; fi

# mandatum ambitum vocantis habet: ordo verus et numerus operariorum
# quos ordo intus ponit restituuntur
ambitus=(env -u ORDO_INTUS -u ORDO_LUDUS -u ORDO_LUDUS_SEDES -u ORDO_QUIES_SEDES -u ORDO_SILENTIUM_S -u ORDO_BINARIUM)
[ -n "${PROBATIONES_FILA:-}" ] || ambitus+=(-u PROBATIONES_FILA)
# env: -u ante NOMEN=VALOR
if [ -n "${ORDO_SEDES:-}" ]; then ambitus+=("ORDO_SEDES=$ORDO_SEDES"); else ambitus+=(-u ORDO_SEDES); fi
# mensurae ceditur dum IN ORDINE statur, non in loco; et aedificatio quae
# X minutas nihil scribit monetur (cursus probationum: XXX)
export ORDO_QUIES_SEDES="$(cygpath -m "${ORDO_SEDES:-$HOME/.rhubarb/ordo}")"
# fenestra probationis ex ordine probationum ludus non est
export ORDO_LUDUS_SEDES="$(cygpath -m "${ORDO_SEDES:-$HOME/.rhubarb/ordo}")"
n="$(ORDO_LUDUS="${ORDO_LUDUS:-2}" in_loco -levis -tace -dimitte -scopus "$*" \
    "${ambitus[@]}" bash "$HIC/aedifica.sh" -intus $$ "$@")"
case "$n" in
    ''|*[!0-9]*) echo "aedifica: ordo locorum deficit, aedificatio sine loco currit" >&2; exec nice -n 10 "$@" ;;
esac
in_loco -sequi "$n" & sequens=$!
trap 'in_loco -tolle "$n" > /dev/null 2>&1; wait "$sequens"; exit 143' INT TERM HUP
wait "$sequens"
