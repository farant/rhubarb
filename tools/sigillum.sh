#!/bin/bash
# tools/sigillum.sh - digesta plagularum per bin/ferramenta
# (instrumentum domus), loco shasum. CURRITUR, non hauritur: sic et
# 'xargs -0 tools/sigillum.sh' valet, ex quolibet directorio.
#
#   tools/sigillum.sh [-256|-1|-5] [-nudum] [plagula...]
#
# Exitus ut shasum: '<digestum>  <via>' per lineam; sine plagulis
# introitus ordinarius. '-nudum': digestum solum.
#
# RECASUS: si bin/ferramenta abest (arbor recens: quaedam scripta
# currunt antequam instrumenta structa sunt) aut vetus est et sigillum
# nescit (exitus 2, introitu nondum lecto), instrumentum systematis:
# shasum, aut sha256sum / sha1sum / md5sum, aut md5 BSD. Digestum idem
# est undecumque venit, ergo recasus nihil mutat nisi tempus.
set -u -o pipefail

hic="${BASH_SOURCE[0]%/*}"
[ "$hic" != "${BASH_SOURCE[0]}" ] || hic="."
if [ -x "$hic/../bin/ferramenta" ]; then
    "$hic/../bin/ferramenta" sigillum "$@"
    exitus=$?
    [ "$exitus" -eq 2 ] || exit "$exitus"
fi

modus=256
nudum=""
while [ $# -gt 0 ]; do
    case "$1" in
        -256|-1|-5) modus="${1#-}" ;;
        -nudum)     nudum=1 ;;
        -*)         echo "sigillum.sh: vexillum ignotum: $1" >&2; exit 2 ;;
        *)          break ;;
    esac
    shift
done

adest () { command -v "$1" > /dev/null 2>&1; }

if [ "$modus" = 5 ]; then
    if adest md5sum; then mandatum=(md5sum); else mandatum=(md5 -r); fi
elif adest "sha${modus}sum"; then
    mandatum=("sha${modus}sum")
else
    mandatum=(shasum -a "$modus")
fi
adest "${mandatum[0]}" || {
    echo "sigillum.sh: nec bin/ferramenta nec ${mandatum[0]} adest" \
        "(strue: ./tools/ferramenta_struere.sh)" >&2
    exit 1; }

if [ -n "$nudum" ]; then
    "${mandatum[@]}" "$@" | cut -d' ' -f1
elif [ "${mandatum[0]}" = md5 ]; then
    # md5 -r: spatium unum ante viam; introitus sine via
    if [ $# -gt 0 ]; then
        "${mandatum[@]}" "$@" | sed 's/ /  /'
    else
        "${mandatum[@]}" | sed 's/$/  -/'
    fi
else
    "${mandatum[@]}" "$@"
fi
