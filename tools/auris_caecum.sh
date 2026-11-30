#!/bin/bash
# tools/auris_caecum.sh - probatio caeca auris (spec auris V.3, D8)
#
# Praeparata omnia (bin/auditio sine argumentis) ad semen reddit,
# ordine semine mixto litteris A, B, C ... nominat, et pro quaque
# littera relationem (-inspicere) et picturam (-imago) in DIR scribit.
# Linea prima relationis ('auris: radius (semen 1)') titulum proderet:
# in 'auris: <littera>' mutatur. Clavis (littera -> praeparatum) in
# DIR.clavis, EXTRA DIR - agens caecus solum DIR videt.
#
# Usus:  tools/auris_caecum.sh DIR [semen]     (semen ordinarium 1)
# Exitus: 0 bene | 1 auditio fracta | 2 usus (DIR iam exstat non
#         vacuum, aut bin/auditio deest)
set -u
RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
AUDITIO="$RADIX/bin/auditio"
if [ $# -lt 1 ] || [ $# -gt 2 ]; then
    echo "usus: tools/auris_caecum.sh DIR [semen]" >&2
    exit 2
fi
DIR="${1%/}"
SEMEN="${2:-1}"
CLAVIS="$DIR.clavis"
if [ ! -x "$AUDITIO" ]; then
    echo "auris_caecum: $AUDITIO deest (./tools/auditio_struere.sh)" >&2
    exit 2
fi
if [ -d "$DIR" ] && [ -n "$(ls -A "$DIR")" ]; then
    echo "auris_caecum: $DIR non vacuum" >&2
    exit 2
fi
mkdir -p "$DIR" || exit 2

# praeparata ex indice auditionis; ordo mixtus semine (awk srand)
PRAEPARATA=$("$AUDITIO" 2>/dev/null | awk '/^  [a-z_]+ / { print $1 }')
MIXTA=$(printf '%s\n' $PRAEPARATA \
    | awk -v s="$SEMEN" 'BEGIN { srand(s) } { printf "%.12f %s\n", rand(), $1 }' \
    | sort -n | awk '{ print $2 }')
LITTERAE=ABCDEFGHIJKLMNOPQRSTUVWXYZ
: > "$CLAVIS"
i=0
for p in $MIXTA; do
    l="${LITTERAE:$i:1}"
    if ! "$AUDITIO" "$p" "$SEMEN" -inspicere -imago "$DIR/$l.png" \
            > "$DIR/$l.txt.tmp" 2> /dev/null; then
        echo "auris_caecum: auditio $p fracta" >&2
        exit 1
    fi
    sed "1s/.*/auris: $l/" "$DIR/$l.txt.tmp" > "$DIR/$l.txt"
    rm -f "$DIR/$l.txt.tmp"
    printf '%s\t%s\n' "$l" "$p" >> "$CLAVIS"
    i=$((i + 1))
done
echo "auris_caecum: $i soni in $DIR (semen $SEMEN), clavis $CLAVIS"
exit 0
