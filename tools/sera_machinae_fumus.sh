#!/bin/bash
# tools/sera_machinae_fumus.sh - porta natalis tools/sera_machinae.sh
#
# I.    libera: mandatum currit, exitus eius redditur, stdin transit
# II.   tenta ex ARBORE ALIA: -exspecta 0 -> 2, tenens nominatur
#       (pid, directorium, scopus), mandatum NON currit, tenens vivit
# III.  exspectatio: tenens exit -> exspectans currit
# IV.   tenens OCCISUS (kill -9) -> sera statim libera, etsi textus manet
# V.    filius relictus seram non hereditat
# VI.   reentrantia: sera intra seram statim currit
# VII.  signum ad mandatum transit, sera libera post
# VIII. duo simul: numquam ambo intra
# IX.   via cum spatiis; -quis plagulam non creat
# Exitus 0 sanum | 1 FRACTUM.
# <porta titulus="sera-machinae"/>
set -u
RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SM="$RADIX/tools/sera_machinae.sh"
fracta=0
credo () { if [ "$1" -eq 0 ]; then echo "  ok   $2"; else echo "  FRACTUM $2"; fracta=$((fracta + 1)); fi; }
T=$(mktemp -d)
mkdir -p "$T/arbor alia"
export SERA_MACHINAE_VIA="$T/sera una/cursus.sera"
unset SERA_MACHINAE_TENTA
TENENS=""
mundare () { [ -n "$TENENS" ] && kill "$TENENS" 2>/dev/null; rm -rf "$T"; }
trap mundare EXIT
# <s> [scopus]: tenens in arbore alia; TENENS = pid involucri
tenere () {
    rm -f "$T/intus"
    ( cd "$T/arbor alia" && exec "$SM" -scopus "${2:-probatio}" bash -c 'echo $$ > "$1"; exec sleep "$2"' _ "$T/intus" "$1" ) &
    TENENS=$!
    local k=0
    while [ ! -s "$T/intus" ] && [ $k -lt 100 ]; do sleep 0.1; k=$((k + 1)); done
}

"$SM" -quis | grep -q libera && [ ! -e "$SERA_MACHINAE_VIA" ]; credo $? "IX: -quis ante usum: libera, nihil creatum"
out=$(echo salve | "$SM" cat); credo $? "I: mandatum currit"
[ "$out" = "salve" ]; credo $? "I: stdin transit"
"$SM" bash -c 'exit 7'; [ $? -eq 7 ]; credo $? "I: exitus mandati redditur"
"$SM" "$T/nusquam" 2>/dev/null; [ $? -eq 127 ]; credo $? "I: mandatum absens: 127"

tenere 30 "cursus plenus"
out=$("$SM" -exspecta 0 touch "$T/cucurrit" 2>&1); rc=$?
[ $rc -eq 2 ] && [ ! -e "$T/cucurrit" ]; credo $? "II: tenta: exitus 2, nihil cucurrit"
echo "$out" | grep -q "pid $TENENS, .*arbor alia, ab .*: cursus plenus"; credo $? "II: tenens nominatur"
kill -0 "$TENENS" 2>/dev/null; credo $? "II: tenens intactus"
"$SM" -quis | grep -q "cursus plenus"; credo $? "II: -quis tenentem dicit"

kill -9 "$TENENS" 2>/dev/null; wait "$TENENS" 2>/dev/null; TENENS=""
[ -s "$SERA_MACHINAE_VIA" ]; credo $? "IV: textus tenentis mortui manet"
"$SM" -exspecta 0 true 2>/dev/null; credo $? "IV: sera tenentis occisi statim libera (filius eius adhuc vivit)"
kill "$(cat "$T/intus")" 2>/dev/null

tenere 2
out=$("$SM" -exspecta 20 echo POSTEA 2>&1); rc=$?
[ $rc -eq 0 ] && echo "$out" | grep -q POSTEA && echo "$out" | grep -q exspecto; credo $? "III: exspectans post tenentem currit"
wait "$TENENS" 2>/dev/null; TENENS=""

"$SM" bash -c 'sleep 20 > /dev/null 2>&1 & echo $! > "$1"' _ "$T/relictus"
"$SM" -exspecta 0 true 2>/dev/null; credo $? "V: filius relictus seram non tenet"
kill "$(cat "$T/relictus")" 2>/dev/null

out=$("$SM" "$SM" -exspecta 0 echo INTUS 2>&1); [ "$out" = "INTUS" ]; credo $? "VI: reentrantia"

tenere 30
kill -TERM "$TENENS"; wait "$TENENS" 2>/dev/null; rc=$?; TENENS=""
[ $rc -eq 143 ] && ! kill -0 "$(cat "$T/intus")" 2>/dev/null; credo $? "VII: TERM ad mandatum transit (rc $rc)"
"$SM" -exspecta 0 true 2>/dev/null; credo $? "VII: sera post signum libera"

for k in 1 2 3 4; do
    "$SM" -exspecta 60 bash -c 'mkdir "$1/uni" || touch "$1/ambo"; sleep 0.3; rmdir "$1/uni"; echo x >> "$1/numerus"' _ "$T" 2>/dev/null &
done
wait
[ ! -e "$T/ambo" ] && [ "$(wc -l < "$T/numerus")" -eq 4 ]; credo $? "VIII: quattuor simul: unus semper, omnes cucurrerunt"

echo
if [ "$fracta" -eq 0 ]; then echo "fumus sera-machinae: sanum"; exit 0; fi
echo "fumus sera-machinae: FRACTUM ($fracta)"; exit 1
