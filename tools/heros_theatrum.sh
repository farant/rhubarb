#!/bin/bash
# tools/heros_theatrum.sh - heros in scaenis omnibus, pagina una
# (bin/heros_theatrum), picturis ad paginam compressis.
#
# usus:
#   ./tools/heros_theatrum.sh heroes/NAME.stml DIRECTORIUM [IMAGO...]
#       DIRECTORIUM/index.html; IMAGO: picturae exemplares
#   ./tools/heros_theatrum.sh -probati
#       vitia quattuor heroum probatorum denuo in
#       probationes/fixa/heros_theatrum.tsv scribit: eadem in heroe novo
#       non numerantur. Solum cum figura aut motus PROBATUS mutatur.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
T=bin/heros_theatrum
[ -x "$T" ] || T=bin/heros_theatrum.exe
[ -x "$T" ] || { echo "strue: ./tools/heros_theatrum_struere.sh" >&2; exit 2; }
if [ "${1:-}" = -probati ]; then
    F=probationes/fixa/heros_theatrum.tsv
    for A in fox raccoon mushroom rabbit; do
        "$T" "heroes/$A.stml" -tsv
        [ $? -le 1 ] || exit 2
    done | tr -d '\r' | sort -t"$(printf '\t')" -k1,3 -k4,4nr |
        awk -F'\t' '!visum[$1 FS $2 FS $3]++' > "$F.novum" || exit 2
    mv -f "$F.novum" "$F"
    echo "$F: $(wc -l < "$F" | tr -d ' ') versus"
    exit 0
fi
[ $# -ge 2 ] || { sed -n '5,12p' "$0" >&2; exit 2; }
FIG=$1; DIR=$2; shift 2
mkdir -p "$DIR" || exit 2
ARTES=()
N=0
for A in "$@"; do
    N=$((N + 1)); cp "$A" "$DIR/art_$N.${A##*.}" || exit 2
    ARTES+=(-ars "art_$N.${A##*.}")
done
"$T" "$FIG" -in "$DIR" ${ARTES[@]+"${ARTES[@]}"}
RC=$?
[ $RC -le 1 ] || exit $RC
# PNG magnae sunt; ffmpeg si adest in WebP vertit
if command -v ffmpeg >/dev/null 2>&1; then
    for P in "$DIR"/*.png; do
        case "$P" in */art_*) continue ;; esac
        ffmpeg -v error -y -i "$P" -quality 82 "${P%.png}.webp" && rm -f "$P"
    done
    sed 's/}\.png`/}.webp`/' "$DIR/index.html" > "$DIR/index.novum" &&
        mv -f "$DIR/index.novum" "$DIR/index.html"
fi
echo "$DIR/index.html"
exit $RC
