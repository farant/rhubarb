#!/bin/bash
# tools/ordo_mixtus_fumus.sh - programma PRIUS et novum in ordine uno:
# usus: ordo_mixtus_fumus.sh <arbor cum ordo.sh priore> [semen]
#
# Sedes propria, mandata ficta (scriptum quod acta scribit et dormit);
# ordo verus machinae numquam tangitur. Tesserae priores exspectant dum
# programma mutatur: novae post eas veniunt, prioribus mixtae.
# Probatur: omnis cursus semel; gravis semper sola; leves duae ad summum;
# nulla gravis plus quam ter transita; tesserae priores currunt; ordo
# postea liber; mensura (-mensura, -quies) inter programmata mixta.
# Exitus 0 sanum | 1 FRACTUM.
set -u
RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PRIUS_RADIX="${1:?usus: ordo_mixtus_fumus.sh ARBOR_PRIOR [semen]}"
NOVUM="$RADIX/tools/ordo.sh"
PRIUS="$PRIUS_RADIX/tools/ordo.sh"
RANDOM="${2:-7}"
"$RADIX/tools/ordo_struere.sh" > /dev/null || exit 1
T="$(mktemp -d)"
export ORDO_SEDES="$T/sedes" SERA_MACHINAE_VIA="$T/vetus.sera" ACTA="$T/acta"
unset ORDO_INTUS SERA_MACHINAE_TENTA PROBATIONES_FILA
export ORDO_LUDUS=0
trap 'rm -rf "$T"' EXIT
fracta=0
credo () { if [ "$1" -eq 0 ]; then echo "  ok   $2"; else echo "  FRACTUM $2"; fracta=1; fi; }
cat > "$T/opus.sh" <<'FICTUM'
echo "I $1 $2" >> "$ACTA"; sleep "$3"; echo "F $1 $2" >> "$ACTA"
FICTUM
for a in 1 2 3 4 5 6; do mkdir -p "$T/a$a"; : > "$T/a$a/.git"; done
: > "$ACTA"
total=0
# mittere <prius|novum> <arbor> <gravis|levis> <mora>
mittere () {
    local o="$NOVUM" n; [ "$1" = prius ] && o="$PRIUS"
    total=$((total + 1))
    n="$(cd "$T/a$2" && "$o" -tace -dimitte "-$3" bash "$T/opus.sh" "$total" "$3" "$4")" || return 1
    [ "$n" = "$total" ] || { echo "  FRACTUM numerus $n, exspectatus $total"; fracta=1; }
    echo "$total $1 $3" >> "$T/missae"
}
# tesserae priores: gravis longa currit, ceterae sub ea exspectant
mittere prius 1 gravis 25
mittere prius 2 gravis 1; mittere prius 3 levis 1; mittere prius 4 levis 1
mittere prius 5 gravis 1
# deinde mixtae
for k in 1 2 3 4 5 6 7 8 9 10 11 12 13; do
    q=novum; [ $((RANDOM % 3)) -eq 0 ] && q=prius
    p=levis; [ $((RANDOM % 3)) -eq 0 ] && p=gravis
    mittere $q $((RANDOM % 6 + 1)) $p "$((RANDOM % 2)).$((RANDOM % 10))"
done
! grep -q '^F 1 ' "$ACTA"; credo $? "omnes missae dum prima currit"
fin=$((SECONDS + 240))
until [ "$(ls "$ORDO_SEDES"/cursus/*/exitus 2>/dev/null | wc -l)" -eq "$total" ] || [ $SECONDS -ge $fin ]; do sleep 0.5; done
[ "$(grep -c '^I' "$ACTA")" -eq "$total" ] && [ "$(sed -n 's/^F \([0-9]*\) .*/\1/p' "$ACTA" | sort -nu | wc -l)" -eq "$total" ]; credo $? "cursus $total, quisque semel"
[ "$(cat "$ORDO_SEDES"/cursus/*/exitus | grep -c '^codex=0')" -eq "$total" ]; credo $? "exitus omnes 0"
awk '$1 == "I" {n++; g += ($3 == "gravis"); if (n > 2 || (g && n > 1)) mala = 1} $1 == "F" {n--; g -= ($3 == "gravis")} END {exit mala || n}' "$ACTA"; credo $? "gravis semper sola, leves duae ad summum"
awk '$1 == "I" {if ($3 == "gravis") {t = 0; for (k in coepit) if (k + 0 > $2 + 0) t++; if (t > max) max = t}; coepit[$2] = 1} END {print max + 0; exit max > 3}' "$ACTA" > "$T/max"; credo $? "gravis ad summum ter transita (hic $(cat "$T/max"))"
"$NOVUM" -quis | grep -q liber; credo $? "ordo liber"
echo "ordo: $(awk '$1 == "I" {printf "%s%s ", $2, substr($3, 1, 1)}' "$ACTA")"
echo "missae: $(awk '{printf "%s%s%s ", $1, substr($3, 1, 1), ($2 == "prius" ? "*" : "")}' "$T/missae")(* = programma prius)"
# translatio: tools/ordo.sh arboris prioris uno gradu (mv) fit versus qui
# novum vocat; tesserae prius missae in programmate suo manent
: > "$ACTA"; mkdir "$T/arbor prior"; cp -R "$PRIUS_RADIX/tools" "$PRIUS_RADIX/lib" "$PRIUS_RADIX/include" "$T/arbor prior/"
V="$T/arbor prior/tools/ordo.sh"
mittere_v () { n="$(cd "$T/a$1" && "$V" -tace -dimitte "-$2" bash "$T/opus.sh" "$3" "$2" "$4")"; }
"$T/arbor prior/tools/ordo_struere.sh" > /dev/null
mittere_v 1 gravis 101 12; mittere_v 2 gravis 102 1; mittere_v 3 levis 103 1; ultima_prior="$n"
( cd "$T/a4" && "$V" -tace -gravis bash "$T/opus.sh" 104 gravis 1; echo "$?" > "$T/sequens" ) & sequens=$!
until [ -f "$ORDO_SEDES/cursus/$((ultima_prior + 1))/tessera" ]; do sleep 0.2; done
printf "#!/bin/bash\nexec \"%s\" \"\$@\"\n" "$NOVUM" > "$V.nova"; chmod +x "$V.nova"; mv -f "$V.nova" "$V"
mittere_v 5 levis 105 1
wait "$sequens"; fin=$((SECONDS + 60)); until "$NOVUM" -quis | grep -q liber || [ $SECONDS -ge $fin ]; do sleep 0.5; done
[ "$(cat "$T/sequens")" = 0 ] && [ "$(grep -c "^F" "$ACTA")" -eq 5 ] && [ "$(grep -c "^I" "$ACTA")" -eq 5 ]; credo $? "translatio: quinque cursus, quisque semel, vocans exspectans pergit"
[ "$(sed -n "s/^I \(10[124]\) .*/\1/p" "$ACTA" | tr "\n" " ")" = "101 102 104 " ]; credo $? "graves priores ordine suo (levis 103 transire licet): $(awk "/^I/" "$ACTA" | cut -d" " -f2 | tr "\n" " ")"
grep -q "^transit=1" "$ORDO_SEDES/cursus/$n/tessera"; credo $? "post translationem programma novum"
# mensura: programma prius signum ignorat, sed ordinem servat; cursus
# prioris programmatis aedificationem numquam tenet
: > "$ACTA"
mitte () { ( cd "$T/a$2" && "$1" -tace -dimitte "$3" bash "$T/opus.sh" "$4" "$5" "$6" ); }
currit () { local k=$((SECONDS + 40)); until "$NOVUM" -quis | grep -q "CURRIT    $1 "; do [ $SECONDS -ge $k ] && return 1; sleep 0.2; done; }
p="$(mitte "$PRIUS" 1 -gravis 201 gravis 8)"; m="$(mitte "$NOVUM" 2 -mensura 202 gravis 8)"
currit "$p"; "$NOVUM" -quies 2> "$T/q"; [ $? -eq 0 ] && [ ! -s "$T/q" ] && ! grep -q '^F 201' "$ACTA"; credo $? "gravis programmatis prioris aedificationem non tenet"
currit "$m"; l="$(mitte "$PRIUS" 3 -levis 203 levis 1)"; "$PRIUS" -quis > "$T/q"; grep -q "CURRIT    $m gravis " "$T/q" && grep -q "EXSPECTAT $l levis" "$T/q"; credo $? "programma prius mensuram gravem videt et ei cedit"
"$NOVUM" -quies 2> "$T/q"; [ $? -eq 0 ] && grep -q "mensura $m currit" "$T/q" && grep -q '^F 202' "$ACTA"; credo $? "-quies mensuram inter cursus priores exspectat"
fin=$((SECONDS + 60)); until "$NOVUM" -quis | grep -q liber || [ $SECONDS -ge $fin ]; do sleep 0.5; done
[ "$(tr '\n' ' ' < "$ACTA")" = "I 201 gravis F 201 gravis I 202 gravis F 202 gravis I 203 levis F 203 levis " ]; credo $? "quisque semel, ordine suo, mensura sola"
[ "$fracta" -eq 0 ] && echo "fumus ordo mixtus: sanum" || echo "fumus ordo mixtus: FRACTUM"
exit "$fracta"
