#!/bin/bash

# officina/tabula_cursus.sh - tabula cursus pleni (officina M6 2b.5):
# effusiones interpretis per suitam in classes digerit et cum nativis
# confert. Nihil currit: directoria iam scripta legit, in omni hospite.
#
# Usus: ./officina/tabula_cursus.sh <opus> <nativa>
#   <opus>    index.txt (via suitae per lineam), int/<suita>.out,
#             int/<suita>.err (cursor_windows.sh ea scribit)
#   <nativa>  <suita>.status, <suita>.stdout (cursor_windows.sh
#             -captare); suita sine status = DEEST
#
# Scribit in <opus>:
#   tabula.txt  suita TAB classis TAB collatio TAB status nativus TAB
#               causa ('-' = nihil dicendum)
#   causae.txt  numerus TAB classis TAB causa, frequentior prima: quid
#               primum deest et quot suitas tenet
#
# Classes: PRAETERIIT; EXITUS (codex); SISTERE, DECIPULA, VITIUM,
#   RECUSATIO, ONUS_RECUSATUM, NEXUS_FRACTUS, REGIO_NEGATA, RUINA
#   (causa prima); TEMPUS; CUSTOS = suita quae custodem credonis
#   poscit (SUITAE_CUSTODIS infra) nec praeteriit; VERSUS_DEEST =
#   interpres versum tabulae non dedit.
# Collatio (praeteritarum solum): PAR | DISPAR | NONDETERMINISTA
#   (nativa ipsa inter cursus mutat: non confertur) | SINE_NATIVA.
#   CR ante finem lineae in utraque parte neglegitur.
#
# Exitus: 0 tabula scripta (rubra licet: mensura, non porta)
#         2 apparatus

set -u

# assertiones earum ruinam aut moram SPERANT; sine custode in Windows
# non sustinentur (M6 2b.4, decretum B2)
SUITAE_CUSTODIS=" probatio_credo probatio_credo_processus probatio_memoria_custodita "

OPUS="${1:-}"
NATIVA="${2:-}"
[ -f "$OPUS/index.txt" ] && [ -n "$NATIVA" ] || {
    echo "usus: tabula_cursus.sh <opus> <nativa>" \
         "(<opus>/index.txt deest?)" >&2
    exit 2
}

# suita TAB classis TAB causa. Versus tabulae: ULTIMA linea quae a via
# suitae incipit (suita ipsa ante eum garrire potest)
classes_legere () {
    awk -v dir="$OPUS/int" '
    {
        sub(/\r$/, "")
        if ($0 == "") next
        via = $0
        t = via; sub(/^.*\//, "", t); sub(/\.c$/, "", t)
        plagula = dir "/" t ".err"
        versus = ""
        while ((getline linea < plagula) > 0) {
            if (index(linea, via " ") == 1)
                versus = substr(linea, length(via) + 1)
        }
        close(plagula)
        sub(/\r$/, "", versus); sub(/^ +/, "", versus)
        classis = "VERSUS_DEEST"; causa = "-"
        if (versus != "") {
            caput = versus; sub(/ *\(.*$/, "", caput)
            if (caput ~ /^PRAETERIIT/) classis = "PRAETERIIT"
            else if (caput ~ /^EXITUS /) {
                classis = "EXITUS"
                split(caput, verba, / +/); causa = verba[2]
            } else {
                classis = caput; gsub(/ +/, "_", classis)
                if (match(versus, /\(.*\)/))
                    causa = substr(versus, RSTART + 1, RLENGTH - 2)
            }
        }
        gsub(/\t/, " ", causa)
        print t "\t" classis "\t" causa
    }' "$OPUS/index.txt"
}

pares () {
    cmp -s <(tr -d '\r' < "$1") <(tr -d '\r' < "$2")
}

classes_legere | while IFS=$'\t' read -r t classis causa; do
    status="DEEST"
    if [ -f "$NATIVA/$t.status" ]; then
        read -r status _ < "$NATIVA/$t.status"
        status="${status%$'\r'}"
    fi
    collatio="-"
    if [ "$classis" = "PRAETERIIT" ]; then
        case "$status" in
            CAPTA)
                if pares "$OPUS/int/$t.out" "$NATIVA/$t.stdout"; then
                    collatio="PAR"
                else
                    collatio="DISPAR"
                fi ;;
            NONDETERMINISTA) collatio="NONDETERMINISTA" ;;
            *)               collatio="SINE_NATIVA" ;;
        esac
    elif [[ "$SUITAE_CUSTODIS" == *" $t "* ]]; then
        if [ "$causa" = "-" ]; then causa="$classis"
        else causa="$classis $causa"; fi
        classis="CUSTOS"
    fi
    printf '%s\t%s\t%s\t%s\t%s\n' "$t" "$classis" "$collatio" \
        "$status" "$causa"
done > "$OPUS/tabula.txt"

awk -F'\t' '
    $2 != "PRAETERIIT" && $2 != "EXITUS" && $2 != "TEMPUS" &&
    $2 != "CUSTOS" { n[$2 "\t" $5]++ }
    END { for (k in n) print n[k] "\t" k }' "$OPUS/tabula.txt" \
    | LC_ALL=C sort -t "$(printf '\t')" -k1,1nr -k2 > "$OPUS/causae.txt"

awk -F'\t' '
    { n++; c[$2]++; l[$3]++; if ($4 == "DEEST") d++ }
    END {
        printf "CURSUS: %d suitae | %d praeterierunt (%d par, %d dispar, %d nondeterminista, %d sine nativa)\n",
            n, c["PRAETERIIT"], l["PAR"], l["DISPAR"],
            l["NONDETERMINISTA"], l["SINE_NATIVA"]
        m = split("ONUS_RECUSATUM TEMPUS SISTERE DECIPULA VITIUM RECUSATIO EXITUS CUSTOS NEXUS_FRACTUS REGIO_NEGATA RUINA VERSUS_DEEST", o, " ")
        for (i = 1; i <= m; i++) {
            if (c[o[i]]) printf "  %-16s %d\n", o[i], c[o[i]]
            s += c[o[i]]
        }
        # classis ignota numquam tacite cadit
        if (n - s - c["PRAETERIIT"] > 0)
            printf "  %-16s %d\n", "ALIAE", n - s - c["PRAETERIIT"]
        printf "sine fructu nativo: %d\n", d + 0
    }' "$OPUS/tabula.txt"
echo "tabula: $OPUS/tabula.txt | causae primae: $OPUS/causae.txt"
