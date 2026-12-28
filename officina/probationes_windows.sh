#!/bin/bash

# officina/probationes_windows.sh - suita officinae in Windows nativo
# (officina M6 II.7a; soror officina/compile_probationes.sh)
#
# Usus (in Windows, Git Bash):
#   ./officina/probationes_windows.sh            # suita tota
#   ./officina/probationes_windows.sh regio      # pars nominis
# Exitus: 0 omnes quae currunt virides | 1 aliqua fracta aut non
#         aedificata | 2 apparatus
#
# Gradus:
#   I.   officina/build/windows/interpretare.exe struitur
#        (windows_struere.sh) - probatio_officina_proles eum lanceat
#   II.  suitae OMISSAE nominantur cum causa et numerantur - numquam
#        tacite, numquam ut praeteritae
#   III. ceterae per tools/windows/probationes.sh (clausura per
#        aedilem, cl, cursus)
#   IV.  summa: OFFICINA SUMMA (windows): N praeteritae, M fractae,
#        K omissae
#
# Porta domus NON est (decretum D6): per ssh ex Mac curritur, fructus
# per commissum notatur.

set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

FILTRUM="${1:-}"

# OMISSAE: suita | causa. Quaeque res EXTRA gradum 2 poscit.
OMISSAE="\
probatio_officina_nativum|tergum nativum in Windows deest (gradus 3)
probatio_officina_tabula_cursus|scripta .sh per /bin/bash lanceat (via POSIX); in Windows cursus plenus ipse (officina/cursor.sh) testis est
probatio_officina_vindex|lib/credo.c interpretatam poscit: bibliothecae domus in Windows nondum interpretantur (decretum A, planum proprium)
probatio_officina_vindex_visum|tessera corpus Windows non habet (linea portae)
probatio_officina_renovatio|renovatio residentis per exec POSIX est (fork, fistulae, stipula bash); in Windows via nulla
probatio_officina_lanceatores|lanceatores POSIX (.sh) et bibliothecas domus interpretatas poscit (decretum A); pars Windows: probatio_officina_proles"

omissa_causa () {
    printf '%s\n' "$OMISSAE" | awk -F'|' -v n="$1" '$1==n {print $2}'
}

./officina/windows_struere.sh interpretare || {
    echo "probationes_windows: interpretare.exe strui nequit" >&2
    exit 2
}

declare -a ELECTAE=()
omissae=0
for plagula in officina/probationes/probatio_*.c; do
    nomen_suitae="$(basename "$plagula" .c)"
    if [ -n "$FILTRUM" ] && [[ "$nomen_suitae" != *"$FILTRUM"* ]]; then
        continue
    fi
    causa="$(omissa_causa "$nomen_suitae")"
    if [ -n "$causa" ]; then
        echo "OMISSA: $nomen_suitae ($causa)"
        omissae=$((omissae + 1))
        continue
    fi
    ELECTAE+=("$plagula")
done

if [ "${#ELECTAE[@]}" -eq 0 ]; then
    echo "OFFICINA SUMMA (windows): 0 praeteritae, 0 fractae, $omissae omissae"
    [ "$omissae" -gt 0 ] && exit 0
    echo "probationes_windows: nulla suita electa" >&2
    exit 2
fi

./tools/windows/probationes.sh "${ELECTAE[@]}" > officina/build/windows/probationes.txt 2>&1
SUMMA="build/porta_windows/probationes/summa.txt"
[ -f "$SUMMA" ] || {
    tail -5 officina/build/windows/probationes.txt
    echo "probationes_windows: cursor portae nihil scripsit" >&2
    exit 2
}
tr -d '\r' < "$SUMMA" | cut -c1-160
virides="$(grep -a -c ' VIRIDIS' "$SUMMA")"
fractae="$(grep -a -c -E ' FRACTA | NON_AEDIFICATA ' "$SUMMA")"
echo "OFFICINA SUMMA (windows): $virides praeteritae, $fractae fractae, $omissae omissae"
[ "$fractae" -eq 0 ]
