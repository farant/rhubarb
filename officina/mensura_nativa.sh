#!/bin/bash

# officina/mensura_nativa.sh - mensura dorsi nativi (M5 T10): onus
# quodque (officina/probationes/fixa/nativum/) interpretatum et
# -nativum N-ies currit, medianam temporis cursus capit et tabulam
# scribit.
#
# Tempus = linea '[tempus  cursus N us  compilatio M us]' lanceatoris
# (interpretare -tempus): machinula_currere solum - demissio et nexus
# mundi extra mensuram. Instructiones = '[BENE  N instructiones]'
# cursus interpretati (machinula_numerus_instructionum).
#
# Fructus interpretatus et nativus pares esse debent; aliter linea
# oneris 'DIFFERT' est et exitus 1.
#
# Usus: ./officina/mensura_nativa.sh [-cursus N]
# Exitus: 0 = tabula scripta | 1 = onus differt aut cursus fractus
#         | 2 = usus

set -u

OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
FIXA="officina/probationes/fixa/nativum"
CURSUS=5

while [ $# -gt 0 ]; do
    case "$1" in
        -cursus)
            [ $# -ge 2 ] || { echo "usus: mensura_nativa.sh [-cursus N]" >&2; exit 2; }
            CURSUS="$2"
            shift 2
            ;;
        *)
            echo "usus: mensura_nativa.sh [-cursus N]" >&2
            exit 2
            ;;
    esac
done
case "$CURSUS" in
    ''|*[!0-9]*|0)
        echo "mensura_nativa: -cursus numerum positivum postulat" >&2
        exit 2
        ;;
esac

cd "$RADIX_DIR" || exit 2

# onera: titulus | functio | argumentum | optiones lanceatoris
ONERA=(
    "fasti_ansa|fixum_fasti_ansa|1000000|-plagulae fasti"
    "nucleus_integer|fixum_nucleus_integer|1000000|"
    "nucleus_memoria|fixum_nucleus_memoria|4096|"
)

ACTA="$(mktemp -d "${TMPDIR:-/tmp}/mensura_nativa.XXXXXX")" || exit 2
trap 'rm -rf "${ACTA:?}"' EXIT

# mediana linearum numericarum stdin
mediana() {
    sort -n | awk '{ v[NR] = $1 } END {
        if (NR == 0) { print "-"; exit }
        if (NR % 2) { print v[(NR + 1) / 2] }
        else { printf "%d\n", (v[NR / 2] + v[NR / 2 + 1]) / 2 }
    }'
}

# cursum unum agit: $1 modus (interpretata|nativa), reliqua =
# argumenta lanceatoris. Scribit stdout in $ACTA/fructus, stderr in
# $ACTA/erratum.
currere() {
    "$OFF_DIR/interpretare.sh" "$@" \
        > "$ACTA/fructus" 2> "$ACTA/erratum"
}

status=0
printf '%-18s %14s %12s %9s %16s %14s\n' \
    "onus" "interpretata ms" "nativa ms" "ratio" "instructiones" \
    "compilatio ms"
for onus in "${ONERA[@]}"; do
    IFS='|' read -r titulus functio argumentum optiones <<< "$onus"
    # optiones vacuae: tabula vacua sub 'set -u' in bash 3.2 non
    # expanditur - ergo additur solum si adest
    communia=(-fons "$FIXA/$titulus.c")
    if [ -n "$optiones" ]; then
        # shellcheck disable=SC2206
        communia+=($optiones)
    fi
    communia+=(-tempus)
    : > "$ACTA/t_i"; : > "$ACTA/t_n"; : > "$ACTA/t_c"
    fructus_i=""; fructus_n=""; instructiones="-"; fractum=0

    for ((k = 0; k < CURSUS; k++)); do
        if ! currere "${communia[@]}" "$functio" "$argumentum"; then
            fractum=1; break
        fi
        fructus_i="$(cat "$ACTA/fructus")"
        sed -n 's/^\[tempus  cursus \([0-9]*\) us.*/\1/p' \
            "$ACTA/erratum" >> "$ACTA/t_i"
        instructiones="$(sed -n \
            's/^\[BENE  \([0-9]*\) instructiones\]/\1/p' \
            "$ACTA/erratum")"

        if ! currere "${communia[@]}" -nativum "$functio" \
                "$argumentum" \
            || ! grep -q "^nativum: $functio compilata" \
                "$ACTA/erratum"; then
            fractum=1; break
        fi
        fructus_n="$(cat "$ACTA/fructus")"
        sed -n 's/^\[tempus  cursus \([0-9]*\) us.*/\1/p' \
            "$ACTA/erratum" >> "$ACTA/t_n"
        sed -n 's/.*compilatio \([0-9]*\) us\]/\1/p' \
            "$ACTA/erratum" >> "$ACTA/t_c"
        if [ "$fructus_i" != "$fructus_n" ]; then
            break
        fi
    done

    if [ "$fractum" -ne 0 ]; then
        printf '%-18s FRACTUM (%s)\n' "$titulus" \
            "$(tail -1 "$ACTA/erratum")"
        status=1
        continue
    fi
    if [ "$fructus_i" != "$fructus_n" ]; then
        printf '%-18s DIFFERT (interpretata %s, nativa %s)\n' \
            "$titulus" "$fructus_i" "$fructus_n"
        status=1
        continue
    fi
    m_i="$(mediana < "$ACTA/t_i")"
    m_n="$(mediana < "$ACTA/t_n")"
    m_c="$(mediana < "$ACTA/t_c")"
    awk -v t="$titulus" -v i="$m_i" -v n="$m_n" -v c="$m_c" \
        -v ins="$instructiones" 'BEGIN {
            ratio = (n > 0) ? sprintf("%.1fx", i / n) : "-"
            printf "%-18s %14.1f %12.2f %9s %16s %14.2f\n", t,
                i / 1000, n / 1000, ratio, ins, c / 1000
        }'
done
echo "(mediana $CURSUS cursuum; tempus = machinula_currere solum)"
exit "$status"
