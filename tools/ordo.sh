#!/bin/bash
# tools/ordo.sh - ORDO CURSUUM: cursus probationum in machina una ordine
# quo venerunt, ex quacumque arbore, in Windows et macOS idem.
#
# usus:
#   ./tools/ordo.sh [OPTIONES] MANDATUM...   exspectat, currit, effusionem
#                                            et exitum mandati reddit
#   ./tools/ordo.sh -quis       quis currat, quis exspectet, quamdiu;
#                               'silet' = ex quo cursus nihil scripsit;
#                               MONITUM si diu silet aut (Windows) vix
#                               processorem tangit: nihil occiditur
#                               (exitus 0 liber, 1 occupatus)
#   ./tools/ordo.sh -sequi N    cursum N (iterum) sequi: effusio ab
#                               initio, exitus eius
#   ./tools/ordo.sh -tolle N    cursum N tollere, ex arbore sua solum
#   ./tools/ordo.sh -quies [S]  ANTE AEDIFICATIONEM extra ordinem:
#                               statim redit, nisi cursus -mensura nunc
#                               currit; tum versum unum scribit et donec
#                               finitur exspectat, ad summum S secundas
#                               (ordinarie 600). Exitus 0 semper:
#                               ./tools/ordo.sh -quies && ./struere.sh
#                               Tesseram non capit; sedes absens aut
#                               fracta neminem tenet.
#
# OPTIONES:
#   -gravis | -levis   pondus declarare. Sine his: cursor probationum
#                      cum nominibus (ad XX suitas) levis, cetera gravia.
#                      Gravis solus currit; leves duo simul, numquam in
#                      arbore una, numquam si suitam eandem tangunt quae
#                      "/tmp/" manu scribit.
#   -mensura           cursus TEMPORA metitur: semper gravis (etiam
#                      cum -levis), -quis 'MENSURA' dicit,
#                      aedificationes per -quies ei cedunt
#   -terminus S        cursus post S secundas CURRENDI occiditur (124)
#   -exspecta S        post S secundas exspectandi desistit: NIHIL
#                      cucurrit, exitus 2 (sine hoc exspectat sine fine)
#   -scopus TEXTUS     quod -quis dicat (ordinarie mandatum ipsum)
#   -dimitte           numerum scribit et redit; cursus pergit
#   -tace              versus 'ordo:' in stderr omittit
#
# LEX: cursus a vocante SOLUTUS est. Vocans mortuus, ssh fracta, sessio
# finita: tessera ordinem suum servat, cursus pergit, omnia manent in
# ~/.rhubarb/ordo/cursus/N/ (effusio.txt = stdout, erratum.txt = stderr,
# exitus). Custos mortuus: arbor processuum cum eo moritur, ordo liber
# est (exitus 137). Servantur C recentissimi.
#
# LUDUS APERTUS (Windows; ORDINARIE NON OBSERVATUR). Si observatur:
# dum ludus noster fenestram VISIBILEM habet, cursus novus non incipit;
# qui currit pergit; ludo clauso ordo sponte pergit. Ludus qui XV minutas
# in fronte non fuit, ludus occultus (-occulta) et fenestra cursus ipsius
# neminem tenent. Solum spectatur: focus, claves, nuntii nulli. -quis
# dicit quid et ex quo teneat.
# OBSERVARE:  touch ~/.rhubarb/ordo/ludus.observa   omnibus, statim
#             (rm eiusdem desinit)
#             ORDO_LUDUS=1 (aut 0) ./tools/ordo.sh ...   cursui uni
#             ORDO_LUDUS=2: dum luditur unus cursus simul (aedifica.sh)
#
# stdin mandati VACUUS est. Processus qui post finem mandati supersunt
# occiduntur. Cursus intra cursum statim currit (ORDO_INTUS).
# SERA VETUS (tools/sera_machinae.sh, solum ubi python est): custos eam
# quoque tenet, ergo vocantes veteres et novi se excludunt.
# Exitus proprii: 2 nihil cucurrit | 124 terminus | 137 custos periit |
# 143 sublatus. Ceteri mandati ipsius sunt.
#
# Binarium ex fontibus sponte struitur (build/ordo/, digesto nominatum),
# sine bin/aedilis aut bin/fabrica. Porta natalis: tools/ordo_fumus.sh.
set -u
ORDO_RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) HOSPES_ORDINIS="windows" ;;
    Darwin)               HOSPES_ORDINIS="macos" ;;
    *)                    HOSPES_ORDINIS="linux" ;;
esac

# via in forma quam programma nativum legit
via_nativa () {
    if [ "$HOSPES_ORDINIS" = windows ]; then cygpath -m "$1"
    else printf '%s\n' "$1"; fi
}

SEDES="${ORDO_SEDES:-$HOME/.rhubarb/ordo}"
SEDES="$(via_nativa "$SEDES")"
VETUS="${SERA_MACHINAE_VIA:-$HOME/.rhubarb/cursus_plenus.sera}"

# -quies: quidquid hic deficit, aedificatio pergit. Intra cursum statim:
# mensura quae ipsa aedificat se ipsam exspectaret.
if [ "${1:-}" = -quies ]; then
    case "${2-600}" in
        ''|*[!0-9]*) echo "ordo: -quies numerum secundarum poscit" >&2; exit 2 ;;
    esac
    [ "${ORDO_INTUS:-}" = "$SEDES" ] && exit 0
    # intra locum aedificationis: iam cessum est, et locus otiosus alios tenet
    [ -n "${AEDIFICATIO_INTUS:-}" ] && exit 0
    [ -d "$SEDES/viva" ] || exit 0
fi

# exemplar institutum (tools/aedifica.sh) binarium suum nominat; aliter
# tools/ordo_struere.sh BINARIUM ponit
if [ -n "${ORDO_BINARIUM:-}" ]; then BINARIUM="$ORDO_BINARIUM"
else source "$ORDO_RADIX/tools/ordo_struere.sh" || { [ "${1:-}" = -quies ] && exit 0; exit 2; }
fi

# argumenta ad programma nativum intacta; ambitus quoque (ordo_intus.sh
# valorem priorem restituit)
programma () {
    if [ "$HOSPES_ORDINIS" = windows ]; then
        ORDO_TEMP_PRIOR="${TEMP-}" ORDO_TMP_PRIOR="${TMP-}" \
        ORDO_CONV_PRIOR="${MSYS2_ENV_CONV_EXCL-ABEST}" \
        MSYS2_ARG_CONV_EXCL='*' MSYS2_ENV_CONV_EXCL='*' \
        ORDO_SEDES="$SEDES" "$BINARIUM" "$@"
    else
        ORDO_SEDES="$SEDES" "$BINARIUM" "$@"
    fi
}

hic="$(via_nativa "$(pwd -P)")"
[ "${1:-}" = -tace ] && [ "${2:-}" = -sequi ] && { programma -sequi "${3:?usus: -sequi N}" tace; exit $?; }
case "${1:-}" in
    -quis)  programma -quis; exit $? ;;
    -sequi) programma -sequi "${2:?usus: -sequi N}"; exit $? ;;
    -quies) programma -quies "${2-600}"; rc=$?
            # solum interruptio ab homine aedificationem sistit
            [ $rc -eq 130 ] || [ $rc -eq 143 ] || rc=0; exit $rc ;;
    -tolle) programma -tolle "${2:?usus: -tolle N}" "$hic"; exit $? ;;
esac

declare -a OPTIONES=()
while [ $# -gt 0 ]; do
    case "$1" in
        -gravis|-levis|-mensura|-dimitte|-tace) OPTIONES+=("$1"); shift ;;
        -terminus|-exspecta)
            case "${2:-}" in
                ''|*[!0-9]*) echo "ordo: $1 numerum poscit" >&2; exit 2 ;;
            esac
            OPTIONES+=("$1" "$2"); shift 2 ;;
        -scopus)
            [ $# -ge 2 ] || { echo "ordo: -scopus textum poscit" >&2; exit 2; }
            OPTIONES+=("$1" "$2"); shift 2 ;;
        --) shift; break ;;
        -*) echo "ordo: optio ignota: $1 (vide caput tools/ordo.sh)" >&2; exit 2 ;;
        *)  break ;;
    esac
done
[ $# -gt 0 ] || { echo "usus: ordo.sh [OPTIONES] MANDATUM... | -quis | -quies [S] | -sequi N | -tolle N" >&2; exit 2; }

# intra cursum (novum aut sub sera vetere): statim
if [ "${ORDO_INTUS:-}" = "$SEDES" ] || [ "${SERA_MACHINAE_TENTA:-}" = "$VETUS" ]; then
    exec "$@"
fi

# directorium scripti quod currit (primum argumentum, aut secundum post bash)
scriptum="$1"
case "${1##*/}" in bash|sh) scriptum="${2:-}" ;; esac
locus="$hic"
if [ -f "$scriptum" ]; then
    locus="$(via_nativa "$(cd "$(dirname "$scriptum")" && pwd -P)")"
fi

source "$ORDO_RADIX/tools/ordo_commissum.sh"
umask 077
mkdir -p "$SEDES/nova" || exit 2
nova="$(mktemp "$SEDES/nova/n.XXXXXX")" || exit 2
printf '%s\0' -bash "$(via_nativa "$BASH")" \
    -intus "$(via_nativa "$ORDO_RADIX/tools/ordo_intus.sh")" \
    -directorium "$hic" -locus "$locus" -vetus "$VETUS" \
    -commissum "$(commissum_notare "$locus")" \
    ${OPTIONES[@]+"${OPTIONES[@]}"} -- "$@" > "$nova" || exit 2
# porta natalis custodem per hoc nomen invenit
[ -n "${ORDO_FUMUS_NOVA:-}" ] && basename "$nova" > "$ORDO_FUMUS_NOVA"
programma -mitte "$nova"
