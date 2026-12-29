#!/bin/bash
# tools/ordo_intus.sh - mandatum intra cursum ordinis (a custode solo
# vocatur, numquam manu): argumenta ex plagula octetim restituit, deinde
# mandatum FIT (exec). Ergo nec spatia nec '/' initialis in Windows
# mutantur.
# <plagula argumentorum> <gravis|levis> <sedes> <via serae veteris>
plagula="$1"; pondus="$2"
export ORDO_INTUS="$3" ORDO_SEDES="$3"
# vocantes tools/sera_machinae.sh intra cursum seram iam tentam sciant
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        if [ "${ORDO_CONV_PRIOR:-ABEST}" = ABEST ]; then unset MSYS2_ENV_CONV_EXCL
        else export MSYS2_ENV_CONV_EXCL="$ORDO_CONV_PRIOR"; fi
        # MSYS TEMP et TMP in "/tmp" vertit cum parens nativus est
        [ -n "${ORDO_TEMP_PRIOR:-}" ] && export TEMP="$ORDO_TEMP_PRIOR"
        [ -n "${ORDO_TMP_PRIOR:-}" ] && export TMP="$ORDO_TMP_PRIOR"
        unset MSYS2_ARG_CONV_EXCL ORDO_CONV_PRIOR ORDO_TEMP_PRIOR ORDO_TMP_PRIOR
        nuclei="${NUMBER_OF_PROCESSORS:-8}" ;;
    Darwin)
        export SERA_MACHINAE_TENTA="$4"
        nuclei="$(sysctl -n hw.perflevel0.physicalcpu 2>/dev/null || echo 4)" ;;
    *)
        export SERA_MACHINAE_TENTA="$4"
        nuclei="$(nproc 2>/dev/null || echo 4)" ;;
esac
# levis: dimidium operariorum (nisi vocans ipse numerum dedit)
if [ "$pondus" = levis ] && [ -z "${PROBATIONES_FILA:-}" ]; then
    export PROBATIONES_FILA="$(( nuclei > 1 ? nuclei / 2 : 1 ))"
fi
mandatum=()
corpus=0
locus=.
prius=
while IFS= read -r -d '' verbum; do
    if [ "$corpus" = 1 ]; then mandatum+=("$verbum")
    elif [ "$verbum" = "--" ]; then corpus=1
    elif [ "$prius" = "-locus" ]; then locus="$verbum"; prius=
    else prius="$verbum"; fi
done < "$plagula"
# quid nunc probetur (iuxta plagulam argumentorum); numquam obstat
if source "${BASH_SOURCE[0]%/*}/ordo_commissum.sh" 2>/dev/null; then
    echo "coeptum=$(commissum_notare "$locus")" > "${plagula%/*}/coeptum" 2>/dev/null
    unset -f commissum_notare
fi
unset plagula pondus nuclei verbum corpus locus prius
exec "${mandatum[@]}"
