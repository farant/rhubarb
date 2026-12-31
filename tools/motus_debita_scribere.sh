#!/bin/bash
# tools/motus_debita_scribere.sh - tabula vitiorum notorum denuo scribit
# (probationes/fixa/motus_debita.tsv), ex bin/motus_inspector.
#
# Exitus: 0 scripta | 1 tabula CRESCERET: vitia nova stderr, nihil
# scriptum (cum -accipe tamen scribitur) | 2 instrumentum deest
set -u
cd "$(dirname "$0")/.." || exit 2
I=bin/motus_inspector
[ -x "$I" ] || I=bin/motus_inspector.exe
[ -x "$I" ] || { echo "strue: ./tools/motus_inspector_struere.sh" >&2; exit 2; }
T=probationes/fixa/motus_debita.tsv
N="$(mktemp)" || exit 2
trap 'rm -f "$N"' EXIT
export LC_ALL=C
for f in $("$I" 2>&1 | tr -d '\r' | sed -n 's/^figures://p'); do
    "$I" "$f" -tsv
    [ $? -le 1 ] || exit 2
done | tr -d '\r' | awk -F'\t' '
    { v = $5 < 0 ? -$5 : $5; k = $1 FS $2 FS $3 FS $4
      if (!(k in m) || v > m[k]) m[k] = v }
    END { for (k in m) printf "%s\t%.1f\n", k, m[k] }' | sort > "$N"
if [ "${1:-}" != "-accipe" ] && [ -f "$T" ]; then
    awk -F'\t' '{ k = $1 FS $2 FS $3 FS $4 }
        NR == FNR { v[k] = $5; next }
        !(k in v) || $5 > v[k] + 0.6 { print; r = 1 }
        END { exit r }' "$T" "$N" >&2 || exit 1
fi
cp "$N" "$T"
echo "$T: $(wc -l < "$T") vitia nota"
