#!/bin/bash
# tools/ordo_fumus.sh - porta natalis tools/ordo.sh: mandata parva sola
# (sleep, echo, exitus), sedes et sera vetus PROPRIAE - ordo verus
# machinae numquam tangitur. In Windows et macOS idem.
#
# I.    exitus, effusio, erratum, octeti; argumenta cum spatiis,
#       virgulis, '/' initiali; ambitus; mandatum absens 127
# II.   quinque vocantes ex arboribus diversis: ordo venientium, numquam
#       duo graves simul
# III.  pondus: nomina -> levis; sine nominibus, optio ignota, scriptum
#       ignotum -> gravis; duo leves simul, tertius exspectat; leves in
#       arbore una aut cum suita eadem "/tmp/" numquam simul
# IV.   leves gravem exspectantem transeunt, tres ad summum, numquam
#       gravem arboris suae; gravis semper sola
# V.    custos occisus: 137, proles et nepotes mortui, ordo liber
# VI.   custos exspectans occisus: ordo non obstat
# VII.  vocans occisus (exspectans et currens): cursus pergit, -sequi
#       effusionem et exitum reddit
# VIII. -terminus 124, -exspecta 2, -tolle 143 cum prole; aliena arbor
#       tollere non potest; -mensura gravis et signata, -quies illi soli
#       cedit (limes, custos occisus, sedes absens aut fracta)
# IX.   proles relicta post finem occiditur; cursus intra cursum statim
# X.    -quis: currens, exspectans, silentium; finiti veteres delentur,
#       vivi numquam; commissum petitum et coeptum
# XI.   sera vetus (ubi python): tenens vetus novum tenet, gravis et
#       levis novi veterem tenent, vetus intra novum statim currit
# XII.  ludus apertus (Windows): fenestra visibilis cursus novos tenet,
#       occulta aut cursus ipsius non; oblitus et ORDO_LUDUS=0
#       solvunt; sine ludus.observa et ORDO_LUDUS non quaeritur
# XIII. loci aedificationum (tools/aedifica.sh; Windows): duo simul, tertius
#       exspectat et dicit quid; unus dum luditur; vocans occisus locum
#       reddit; exitus et effusio intacta; exemplar institutum
# Greges VII simul currunt (A I IX X, B II IV XI, C III, D V VI, E VII
# VIII, F XII, G XIII); argumentum unum gregem solum currit.
# Exitus 0 sanum | 1 FRACTUM.
# <porta titulus="ordo"/>
set -u
RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
O="$RADIX/tools/ordo.sh"
"$RADIX/tools/ordo_struere.sh" > /dev/null || exit 1
# greges simul, quisque in sede propria; sine argumento: omnes
if [ $# -eq 0 ]; then
    A="$(mktemp -d)"; trap 'rm -rf "$A"' EXIT
    for grex in A B C D E F G; do bash "$0" "$grex" > "$A/$grex" 2>&1 & done
    wait
    cat "$A"/?
    n="$(cat "$A"/? | grep -c FRACTUM)"; ok="$(cat "$A"/? | grep -c '^  ok ')"
    finiti="$(grep -c '^GREX PERACTUS' "$A"/? | awk -F: '{s += $2} END {print s}')"
    echo
    if [ "$n" -eq 0 ] && [ "$finiti" -eq 7 ]; then echo "fumus ordo: sanum ($ok)"; exit 0; fi
    echo "fumus ordo: FRACTUM ($n fracta, $finiti greges ex 7 peracti)"; exit 1
fi
grex () { [ "$GREX" = "$1" ]; }
GREX="$1"
fracta=0
credo () { if [ "$1" -eq 0 ]; then echo "  ok   $2"; else echo "  FRACTUM $2"; fracta=$((fracta + 1)); fi; }
T="$(mktemp -d)"
export ORDO_SEDES="$T/sedes ordinis" SERA_MACHINAE_VIA="$T/vetus.sera"
unset ORDO_INTUS SERA_MACHINAE_TENTA PROBATIONES_FILA
# homo fortasse nunc ludit: ceteri greges id non curant
export ORDO_LUDUS=0
trap 'rm -rf "$T"' EXIT
case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) WINDOWS=1 ;; *) WINDOWS=0 ;; esac

# arbores fictae cum cursore probationum ficto
for a in a b c d e; do
    mkdir -p "$T/arbor $a/probationes"; : > "$T/arbor $a/.git"
    cat > "$T/arbor $a/compile_tests.sh" <<'FICTUM'
#!/bin/bash
echo "initium $(basename "$PWD") $*" >> "$ACTA"
if [ -n "${PORTA:-}" ]; then "$TENE" "$PORTA"; else sleep "${MORA:-1}"; fi
echo "finis $(basename "$PWD") $*" >> "$ACTA"
FICTUM
    chmod +x "$T/arbor $a/compile_tests.sh"
    for s in una altera; do echo 'x' > "$T/arbor $a/probationes/probatio_$s.c"; done
    echo '"/tmp/fixa"' > "$T/arbor $a/probationes/probatio_fixa.c"
done
# cursus qui currit donec porta PLAGULA aperitur (: > PLAGULA), ad V
# minutas: nulla probatio celeritatem machinae supponit
export TENE="$T/tene.sh"
printf '#!/bin/bash\nwhile [ ! -e "$1" ] && [ $SECONDS -lt 300 ]; do sleep 0.2; done\n' > "$TENE"; chmod +x "$TENE"
# mora cursuum parvorum: in Windows natalis cursus I ad II s constat
if [ $WINDOWS = 1 ]; then LONGA=8; else LONGA=2; fi
export ACTA="$T/acta"
in_arbore () { ( cd "$T/arbor $1" && shift && exec "$O" "$@" ); }
# exspectare donec mandatum verum fiat (ad CXX s)
donec () { local k=$((SECONDS + 120)); until "$@" > /dev/null 2>&1; do [ $SECONDS -ge $k ] && return 1; sleep 0.2; done; }
quis_habet () { "$O" -quis | grep -q -- "$1"; }
finitus () { [ -f "$ORDO_SEDES/cursus/$1/exitus" ]; }
ultimus () { cat "$ORDO_SEDES/numerus"; }
# custodem cursus N occidere (per lineam imperii; sedes hac porta propria)
custodem_occidere () {
    local n="$1" p
    p="$(custodis_pid "$n")"
    [ -n "$p" ] || return 1
    if [ $WINDOWS = 1 ]; then MSYS2_ARG_CONV_EXCL='*' taskkill /F /PID "$p" > /dev/null 2>&1
    else kill -9 "$p"; fi
}
# custos cursum N nominat: plagula argumentorum nova -> pid. Nomen novae
# in linea imperii custodis manet; N per ordinem nominum in $T/novae
custodis_pid () {
    local nova; nova="$(cat "$T/nova.$1")"
    if [ $WINDOWS = 1 ]; then
        powershell.exe -NoProfile -Command "Get-CimInstance Win32_Process -Filter \"Name like 'ordo-%'\" | Where-Object { \$_.CommandLine -match '-custos' -and \$_.CommandLine -match '$nova' } | ForEach-Object { \$_.ProcessId }" < /dev/null | tr -d '\r' | head -1
    else
        # vigil eandem lineam habet: custos prior natus est
        ps -axo pid=,command= | grep -- "-custos" | grep -F "$nova" | grep -v grep | awk '{print $1}' | sort -n | head -1
    fi
}
# cursum dimittere et nomen novae notare: N in stdout
mittere () {
    local arbor="$1" n nova; shift
    n="$(cd "$T/arbor $arbor" && ORDO_FUMUS_NOVA="$T/nova.nunc" "$O" -tace -dimitte "$@")"
    mv "$T/nova.nunc" "$T/nova.$n"; echo "$n"
}

if grex A; then
echo "I. transitus"
out="$("$O" -tace bash -c 'echo out; echo err >&2; exit 7' 2> "$T/err")"; rc=$?
[ $rc -eq 7 ] && [ "$out" = out ] && [ "$(cat "$T/err")" = err ]; credo $? "exitus 7, stdout, stderr seorsum"
declare -a ARG=('a b' '/tmp/x' '' "q\"u'o\\te" '*' $'linea\nduae' 'c:\x\' '/c/x:/d/y' '-n' 'àé')
printf '%s\0' "${ARG[@]}" > "$T/exspectata"
"$O" -tace bash -c 'printf "%s\0" "$@"' _ "${ARG[@]}" | cmp -s - "$T/exspectata"; credo $? "argumenta octetim paria"
printf 'a\r\n\0b\n' > "$T/oct"; "$O" -tace cat "$T/oct" | cmp -s - "$T/oct"; credo $? "effusio octetim par"
FOO=/tmp/abc:/usr bash -c 'echo "$FOO|$TEMP|$HOME|$PWD"' > "$T/amb"
FOO=/tmp/abc:/usr "$O" -tace bash -c 'echo "$FOO|$TEMP|$HOME|$PWD"' | cmp -s - "$T/amb"; credo $? "ambitus et directorium paria"
"$O" -tace nusquam_est 2>/dev/null; [ $? -eq 127 ]; credo $? "mandatum absens: 127"
"$O" -tace cat < "$T/oct" | cmp -s - /dev/null; credo $? "stdin vacuus, nihil pendet"

fi; if grex B; then
echo "II. ordo quinque vocantium"
: > "$ACTA"
MORA=1; export MORA
basis="$(cat "$ORDO_SEDES/numerus" 2>/dev/null || echo 0)"
for a in a b c d e; do
    ( in_arbore $a -tace ./compile_tests.sh; echo "$a $?" >> "$T/exitus5" ) &
    donec test -f "$ORDO_SEDES/cursus/$((basis + $(printf %d "'$a") - 96))/tessera"
done
wait
[ "$(sed -n 's/^initium arbor \(.\).*/\1/p' "$ACTA" | tr -d '\n')" = abcde ]; credo $? "ordine quo venerunt: $(sed -n 's/^initium arbor \(.\).*/\1/p' "$ACTA" | tr -d '\n')"
awk '/^initium/ {n++; if (n > 1) mala = 1} /^finis/ {n--} END {exit mala}' "$ACTA"; credo $? "numquam duo graves simul"
[ "$(grep -c ' 0$' "$T/exitus5")" -eq 5 ]; credo $? "exitus omnium"

fi; if grex C; then
echo "III. pondus"
export MORA=$LONGA
pondus () { local n; n="$(mittere "$@")"; "$O" -tace -sequi "$n" > /dev/null 2>&1; sed -n 's/^gravis=//p' "$ORDO_SEDES/cursus/$n/tessera"; }
L="$(MORA=0 pondus a ./compile_tests.sh una)"; [ "$L" = 0 ]; credo $? "cum nomine: levis"
L="$(MORA=0 pondus a bash compile_tests.sh una altera)"; [ "$L" = 0 ]; credo $? "per bash, duo nomina: levis"
L="$(MORA=0 pondus a ./compile_tests.sh --ignota una)"; [ "$L" = 1 ]; credo $? "optio ignota: gravis"
L="$(MORA=0 pondus a ./compile_tests.sh nusquam)"; [ "$L" = 1 ]; credo $? "nulla suita tacta: gravis"
L="$(pondus a -levis true)"; [ "$L" = 0 ]; credo $? "-levis declaratum"
"$O" -tace -levis bash -c 'echo $PROBATIONES_FILA' | grep -q '^[1-9]'; credo $? "levis operarios dimidiat"
n1="$(PORTA="$T/p1" mittere a ./compile_tests.sh una)"; n2="$(PORTA="$T/p1" mittere b ./compile_tests.sh una)"; n3="$(mittere c ./compile_tests.sh una)"
donec quis_habet "CURRIT    $n2 levis"; donec quis_habet "EXSPECTAT $n3 .*(currit "; "$O" -quis > "$T/q"
grep -q "CURRIT    $n1 " "$T/q" && grep -q "CURRIT    $n2 " "$T/q" && grep -q "EXSPECTAT $n3 " "$T/q"; credo $? "duo leves simul, tertius exspectat"
: > "$T/p1"; donec finitus "$n3"
n1="$(PORTA="$T/p2" mittere a ./compile_tests.sh una)"; n2="$(mittere a ./compile_tests.sh altera)"
donec quis_habet "CURRIT    $n1"; donec quis_habet "EXSPECTAT $n2 .*(currit $n1:"; credo $? "arbor una: numquam simul"
: > "$T/p2"; donec finitus "$n2"
n1="$(PORTA="$T/p3" mittere a ./compile_tests.sh fixa)"; n2="$(mittere b ./compile_tests.sh fixa)"
donec quis_habet "CURRIT    $n1"; donec quis_habet "EXSPECTAT $n2 .*(currit $n1:"; credo $? "suita eadem '/tmp/': numquam simul"
: > "$T/p3"
donec finitus "$n2"

fi; if grex B; then
export MORA=$LONGA
echo "IV. transitus"
: > "$ACTA"
n1="$(PORTA="$T/p4" mittere a -gravis ./compile_tests.sh prima)"; donec quis_habet "CURRIT    $n1"
MORA=1; n="$(mittere b -gravis ./compile_tests.sh GRAVIS)"
for a in c d e a b; do n="$(mittere $a ./compile_tests.sh una)"; done
donec quis_habet "EXSPECTAT $n "; quis_habet "CURRIT    $n1"; credo $? "omnes adsunt dum gravis prior currit"
: > "$T/p4"
donec finitus "$n"
s="$(sed -n -e 's/^initium arbor . GRAVIS/G/p' -e 's/^initium arbor \(.\) una/\1/p' "$ACTA" | tr -d '\n')"
[ "${#s}" -eq 6 ] && [ "${s:3:1}" = G ] && [ "${s:4}" = ab ] && [ "$(echo "${s:0:3}" | fold -w1 | sort | tr -d '\n')" = cde ]; credo $? "tres leves transeunt, deinde gravis, ceterae post eam: $s"
awk '/^initium/ {n++; g += /prima|GRAVIS/; if (n > 2 || (g && n > 1)) mala = 1} /^finis/ {n--; g -= /prima|GRAVIS/} END {exit mala || n}' "$ACTA"; credo $? "gravis semper sola, leves duae ad summum"
export MORA=$LONGA

fi; if grex D; then
echo "V. custos occisus"
n1="$(mittere a bash -c 'bash -c "while :; do echo x >> \"$1\"; sleep 0.2; done" _ "$1" & sleep 60' _ "$T/nepos")"
n2="$(mittere b -tace bash -c 'echo post')"
donec test -s "$T/nepos"
custodem_occidere "$n1"; credo $? "custos $n1 occisus"
donec finitus "$n2"; credo $? "sequens currit"
grep -q '^codex=137' "$ORDO_SEDES/cursus/$n1/exitus"; credo $? "exitus 137 notatus"
sleep 1; m1=$(wc -c < "$T/nepos"); sleep 1; m2=$(wc -c < "$T/nepos"); [ "$m1" = "$m2" ]; credo $? "nepos cum custode mortuus"

echo "VI. custos exspectans occisus"
n1="$(mittere a -gravis "$TENE" "$T/p6")"; n2="$(mittere b -gravis touch "$T/numquam")"; n3="$(mittere c -gravis echo tertius)"
donec quis_habet "EXSPECTAT $n3"
custodem_occidere "$n2"; credo $? "custos $n2 occisus"
: > "$T/p6"
donec finitus "$n3"; [ "$("$O" -tace -sequi "$n3")" = tertius ]; credo $? "ordo eum praeterit"
[ ! -e "$T/numquam" ]; credo $? "mandatum eius numquam cucurrit"

fi; if grex E; then
echo "VII. vocans occisus"
: > "$ACTA"
( cd "$T/arbor a" && exec "$O" -tace -gravis bash -c 'echo ante; sleep $1; echo post; exit 9' _ $((LONGA * 2)) ) > "$T/v1" 2>&1 & p1=$!
donec grep -q ante "$T/v1"; n1="$(ultimus)"
( cd "$T/arbor b" && exec "$O" -tace -gravis bash -c 'echo secundus; exit 8' ) > "$T/v2" 2>&1 & p2=$!
donec test -f "$ORDO_SEDES/cursus/$((n1 + 1))/tessera"
kill -9 $p1 $p2 2>/dev/null; wait $p1 $p2 2>/dev/null
out="$("$O" -tace -sequi "$n1")"; rc=$?
[ $rc -eq 9 ] && [ "$out" = "$(printf 'ante\npost')" ]; credo $? "currens pergit; -sequi totum et exitum reddit ($rc)"
out="$("$O" -tace -sequi "$((n1 + 1))" 2>/dev/null)"; rc=$?
[ $rc -eq 8 ] && [ "$out" = secundus ]; credo $? "exspectans pergit ($rc)"

echo "VIII. terminus, exspecta, tolle"
s=$SECONDS; "$O" -tace -terminus 1 bash -c 'sleep 30 & sleep 30'; [ $? -eq 124 ] && [ $((SECONDS - s)) -lt 28 ]; credo $? "-terminus: 124"
n1="$(mittere a -gravis bash -c 'sleep 60 & sleep 60')"; donec quis_habet "CURRIT    $n1"
"$O" -tace -exspecta 0 -gravis touch "$T/numquam" 2>/dev/null; [ $? -eq 2 ] && [ ! -e "$T/numquam" ]; credo $? "-exspecta 0: 2, nihil cucurrit"
in_arbore b -tolle "$n1" 2>/dev/null; [ $? -eq 2 ] && quis_habet "CURRIT    $n1"; credo $? "arbor aliena tollere non potest"
in_arbore a -tolle "$n1" > /dev/null; "$O" -tace -sequi "$n1"; [ $? -eq 143 ]; credo $? "-tolle: 143"

echo "VIII bis. -mensura et -quies"
# quies: exitus, mora (s), effusio in $T/q
quies () { local s=$SECONDS; "$O" -quies "$@" > "$T/q" 2>&1; echo "$? $((SECONDS - s))"; }
brevis () { [ "${1% *}" -eq 0 ] && [ "${1#* }" -le "${2:-60}" ] && [ ! -s "$T/q" ]; }
r="$(quies)"; brevis "$r"; credo $? "nihil currit: statim et tacite ($r)"
r="$(ORDO_SEDES="$T/nusquam" quies)"; brevis "$r" && [ ! -e "$T/nusquam" ]; credo $? "sedes absens: statim, nec creatur"
mkdir -p "$T/clausa/viva"; echo 'x' > "$T/clausa/viva/7"; [ $WINDOWS = 1 ] || chmod 000 "$T/clausa"
r="$(ORDO_SEDES="$T/clausa" quies)"; brevis "$r"; credo $? "sedes fracta aut clausa: statim ($r)"
chmod 700 "$T/clausa"
"$O" -quies x 2>/dev/null; [ $? -eq 2 ]; credo $? "numerus fractus: 2"
n1="$(mittere a -gravis "$TENE" "$T/p8")"; n2="$(mittere b -mensura -levis -scopus tempora "$TENE" "$T/p9")"
donec quis_habet "CURRIT    $n1 gravis "; quis_habet "EXSPECTAT $n2 gravis MENSURA "; credo $? "-mensura semper gravis; -quis: $("$O" -quis | grep "$n2 " | cut -d'(' -f1)"
r="$(quies)"; brevis "$r" && ! finitus "$n1"; credo $? "cursus sine signo currit, mensura exspectat: statim ($r)"
: > "$T/p8"; donec quis_habet "CURRIT    $n2 gravis MENSURA "; s=$SECONDS; "$O" -quies > "$T/q" 2>&1 & p1=$!
donec grep -q "mensura $n2 currit iam" "$T/q"; sleep 2; kill -0 $p1 2>/dev/null; tenetur=$?; : > "$T/p9"; wait $p1; r="$? $((SECONDS - s))"
[ "${r% *}" = 0 ] && [ $tenetur -eq 0 ] && finitus "$n2" && [ "$(wc -l < "$T/q")" -eq 1 ] && grep -q "mensura $n2 currit iam .*tempora.*ad summum 10m00s" "$T/q"; credo $? "mensura currente exspectat donec finitur (${r#* } s): $(cat "$T/q")"
n1="$(mittere a -mensura sleep 600)"; donec quis_habet "CURRIT    $n1 "
r="$("$O" -quies 2 2> "$T/q" && echo pergit)"; [ "$r" = pergit ] && ! finitus "$n1" && grep -q "mensura $n1 adhuc currit, sed limes exspectandi (2s)" "$T/q"; credo $? "limes: $(tail -1 "$T/q")"
"$O" -quies > "$T/q2" 2>&1 & p1=$!; donec grep -q "mensura $n1 currit" "$T/q2"
custodem_occidere "$n1"; s=$SECONDS; wait $p1; [ $? -eq 0 ] && [ $((SECONDS - s)) -lt 90 ] && [ "$(wc -l < "$T/q2")" -eq 1 ]; credo $? "mensura mortua (custos occisus) neminem tenet ($((SECONDS - s)) s)"
s=$SECONDS; [ "$("$O" -tace -mensura bash -c '"$1" -quies && echo struitur' _ "$O" 2>&1)" = struitur ] && [ $((SECONDS - s)) -lt 90 ]; credo $? "mensura quae ipsa aedificat se non exspectat ($((SECONDS - s)) s)"

fi; if grex A; then
echo "IX. proles relicta, cursus intra cursum"
"$O" bash -c 'sleep 60 & exit 3' 2> "$T/err"; [ $? -eq 3 ] && grep -q "relicti occisi" "$T/err"; credo $? "relicti nominantur, exitus manet"
s=$SECONDS; [ "$("$O" -tace "$O" -gravis echo intus 2>&1)" = intus ]; credo $? "intra cursum statim ($((SECONDS - s)) s)"

echo "X. -quis et finiti"
for k in $(seq 9001 9120); do mkdir -p "$T/ficti/$k"; echo "codex=0" > "$T/ficti/$k/exitus"; done
"$O" -quis | grep -q liber; credo $? "liber post omnia"
n1="$(mittere a -gravis -terminus 500 -scopus "opus longum" "$TENE" "$T/p10")"; donec quis_habet "CURRIT    $n1"; sleep 2
"$O" -quis > "$T/q"; [ $? -eq 1 ] && grep -qE "CURRIT    $n1 gravis [0-9m]+s, silet ([2-9]|[1-9][0-9]|[0-9]+m[0-9]+)s, terminus 8m20s \| .*arbor a \| opus longum" "$T/q"; credo $? "-quis: $(cat "$T/q")"
! grep -q MONITUM "$T/q"; credo $? "silentium breve: sine monito"
echo $(($(date +%s) - 2400)) > "$ORDO_SEDES/cursus/$n1/ultimum"; "$O" -quis | grep -qE "MONITUM: cursus $n1 diu silet \(40m"; credo $? "silentium XL minutorum monetur"
mv "$T"/ficti/* "$ORDO_SEDES/cursus/"
n2="$(mittere b -levis true)"; : > "$T/p10"; "$O" -tace -sequi "$n2"; [ -d "$ORDO_SEDES/cursus/$n1" ] && [ "$(ls "$ORDO_SEDES/cursus" | wc -l)" -le 103 ]; credo $? "finiti ad C, vivus manet ($(ls "$ORDO_SEDES/cursus" | wc -l | tr -d ' '))"
donec finitus "$n1"
g () { git -C "$T/repo" -c user.name=f -c user.email=f "$@" > /dev/null 2>&1; }
mkdir "$T/repo"; g init; echo 1 > "$T/repo/x"; g add x; g commit -m a; c1="$(git -C "$T/repo" rev-parse --short=9 HEAD)"
( cd "$T/repo" && "$O" true ) 2> "$T/err"; grep -q "probavit $c1$" "$T/err"; credo $? "commissum cum exitu: $(grep probavit "$T/err")"
n1="$(mittere a -gravis sleep $LONGA)"; n2="$(cd "$T/repo" && "$O" -tace -dimitte -gravis sleep 3)"; donec quis_habet "EXSPECTAT $n2 .* $c1$"; credo $? "-quis: commissum petitum"
echo 2 > "$T/repo/x"; donec quis_habet "CURRIT    $n2 .* $c1+[0-9]*, petitum $c1 (interim mutatum)"; credo $? "-quis: $("$O" -quis | sed 's/.*| //')"
donec finitus "$n2"; "$O" -sequi "$n2" 2>&1 | grep -q "petitum $c1 (interim"; credo $? "mutatum cum exitu"

fi; if grex B; then
echo "XI. sera vetus"
SM="$RADIX/tools/sera_machinae.sh"
if [ $WINDOWS = 1 ] || ! command -v python3 > /dev/null; then
    echo "  NON PROBATUM: sera vetus hic non currit"
else
    "$SM" -scopus antiquus sleep 3 & p1=$!
    donec grep -q antiquus "$SERA_MACHINAE_VIA"
    n1="$(mittere a -levis true)"; donec quis_habet "sera vetus"; credo $? "tenens vetus: novus exspectat"
    wait $p1; "$O" -tace -sequi "$n1"; credo $? "deinde currit"
    for g in gravis levis; do
        n1="$(mittere a -$g sleep 2)"; donec quis_habet "CURRIT    $n1"
        "$SM" -exspecta 0 true 2>/dev/null; [ $? -eq 2 ]; credo $? "novus $g: vetus exspectat"
        donec finitus "$n1"
    done
    n1="$(mittere a -levis sleep 2)"; n2="$(mittere b -levis sleep 2)"; donec quis_habet "CURRIT    $n2" && quis_habet "CURRIT    $n1"; credo $? "duo leves seram veterem communiter tenent"
    donec finitus "$n2"; donec finitus "$n1"
    "$SM" -exspecta 5 true 2>/dev/null; credo $? "postea vetus libera"
    [ "$("$O" -tace "$SM" -exspecta 0 echo INTUS 2>&1)" = INTUS ]; credo $? "vetus intra novum statim currit"
    [ "$("$SM" "$O" -tace echo INTUS 2>&1)" = INTUS ]; credo $? "novus intra veterem statim currit"
fi

fi; if grex F; then
echo "XII. ludus apertus"
if [ $WINDOWS != 1 ]; then
    n1="$(mittere a true)"; "$O" -tace -sequi "$n1"; [ $? -eq 0 ] && [ ! -e "$ORDO_SEDES/ludus" ]; credo $? "sine Windows: ludi non quaeruntur"
else
    # classis propria: ludus verus hominis hanc portam non tangit, nec
    # fenestra ficta ordinem verum
    export ORDO_LUDUS=1 ORDO_LUDUS_CLASSIS="fumus_ordinis_$$" ORDO_LUDUS_PAUSA_S=1
    mkdir -p "$T/lf"
    ( cd "$RADIX" && source tools/windows/ambitus.sh && msvc_ambitum_capere "$T/lf/ambitus.txt" \
        && MSYS2_ARG_CONV_EXCL='*' cl /nologo /TC /W3 /fp:precise /D_CRT_SECURE_NO_WARNINGS /Iinclude "/Fo$(cygpath -m "$T/lf")/" "/Fe$(cygpath -m "$T/lf")/ludus.exe" tools/windows/ludus_fictus.c ) < /dev/null > "$T/lf/cl.txt" 2>&1
    [ -x "$T/lf/ludus.exe" ]; credo $? "ludus fictus structus"
    # exitus N intra S secundas?
    intra () { local k=$((SECONDS + $2)); until finitus "$1"; do [ $SECONDS -ge $k ] && return 1; sleep 0.2; done; }
    ludere () { "$T/lf/ludus.exe" "$ORDO_LUDUS_CLASSIS" "$@" & ludus=$!; sleep 1; }
    desinere () { kill "$ludus" 2>/dev/null; wait "$ludus" 2>/dev/null; }

    ludere 900 occulta; n1="$(mittere a true)"; intra "$n1" 90; credo $? "fenestra occulta: cursus incipit"; desinere

    n1="$(mittere a -levis sleep 6)"; donec quis_habet "CURRIT    $n1"
    ludere 900; n2="$(mittere b -levis true)"; n3="$(mittere c -gravis true)"
    donec quis_habet "EXSPECTAT $n2 .*ludus apertus ab [0-9:]*: ludus.exe"; credo $? "cur exspectet: $("$O" -quis | grep "EXSPECTAT $n2" | cut -d'|' -f1)"
    quis_habet "LUDUS     ludus.exe apertus ab"; credo $? "-quis ludum nominat"
    intra "$n1" 90 && grep -q '^codex=0' "$ORDO_SEDES/cursus/$n1/exitus"; credo $? "cursus currens non interrumpitur"
    sleep 4; ! finitus "$n2" && ! finitus "$n3"; credo $? "nihil novi incipit dum ludus apertus est"
    n4="$(ORDO_LUDUS=0 mittere d -levis true)"; ORDO_LUDUS=0 intra "$n4" 1; [ $? -ne 0 ]; credo $? "ORDO_LUDUS=0: locum in ordine non rapit"
    desinere; intra "$n3" 90 && intra "$n2" 90 && intra "$n4" 90; credo $? "ludo clauso ordo sponte pergit"
    ! quis_habet LUDUS; credo $? "-quis tacet ludo clauso"

    ludere 900
    unset ORDO_LUDUS
    n1="$(mittere a true)"; intra "$n1" 90; credo $? "ordinarie non observatur: cursus incipit"
    : > "$ORDO_SEDES/ludus.observa"; n1="$(mittere a true)"; sleep 4; ! finitus "$n1"; credo $? "ludus.observa: exspectat"
    n2="$(ORDO_LUDUS=0 mittere b true)"; rm "$ORDO_SEDES/ludus.observa"; intra "$n1" 90; credo $? "ea sublata exspectans incipit"
    : > "$ORDO_SEDES/ludus.observa"; intra "$n2" 90; n1="$(ORDO_LUDUS=0 mittere a true)"; intra "$n1" 90; credo $? "ORDO_LUDUS=0 plagulae praestat"
    rm "$ORDO_SEDES/ludus.observa"; export ORDO_LUDUS=1
    n1="$(ORDO_LUDUS_OBLITUS_S=6 mittere a true)"; intra "$n1" 90; credo $? "ludus oblitus neminem tenet"
    desinere; n1="$(mittere a true)"; intra "$n1" 90

    n1="$(mittere a -levis "$T/lf/ludus.exe" "$ORDO_LUDUS_CLASSIS" 900)"; donec quis_habet "CURRIT    $n1"; sleep 2
    n2="$(mittere b -levis true)"; intra "$n2" 90 && ! finitus "$n1"; credo $? "fenestra cursus ipsius ordinem non tenet"
    in_arbore a -tolle "$n1" > /dev/null
    donec finitus "$n1"
fi

fi; if grex G; then
echo "XIII. loci aedificationum"
A="$RADIX/tools/aedifica.sh"
if [ $WINDOWS != 1 ]; then
    out="$(bash "$A" bash -c 'echo out; exit 7')"; [ $? -eq 7 ] && [ "$out" = out ]; credo $? "extra Windows: mandatum statim currit"
else
    # exemplar institutum, non fontes: arbor vetus illud solum videt
    export AEDIFICATIO_SEDES="$T/aedificatio"
    bash "$A" -institue "$T/aedifica.sh" > /dev/null; credo $? "institutum"
    bash "$A" -institue "$T/aedifica.sh" > /dev/null && [ "$(ls -d "$AEDIFICATIO_SEDES"/versio-* | wc -l)" -eq 1 ]; credo $? "iterum institutum: exemplar idem"
    A="$T/aedifica.sh"
    struere () { ( cd "$T/arbor $1" && shift && exec bash "$A" "$@" ); }
    locus () { bash "$A" -quis | grep -q -- "$1"; }
    vacui () { ! locus '^[CE]'; }

    out="$(struere a bash -c 'echo out; echo err >&2; exit 7' 2> "$T/err")"; rc=$?
    [ $rc -eq 7 ] && [ "$out" = out ] && grep -qx err "$T/err"; credo $? "exitus 7, stdout, stderr"
    printf '%s\0' 'a b' '/tmp/x' '' "q\"u'o" '*' > "$T/exspectata"
    struere a bash -c 'printf "%s\0" "$@"' _ 'a b' '/tmp/x' '' "q\"u'o" '*' 2>/dev/null | cmp -s - "$T/exspectata"; credo $? "argumenta octetim paria"
    [ "$(struere a bash -c 'echo "${ORDO_SEDES-}|${ORDO_INTUS-}|${ORDO_BINARIUM-}|${PROBATIONES_FILA-}"' 2>/dev/null)" = "$ORDO_SEDES|||" ]; credo $? "ordo probationum ex aedificatione idem"
    [ "$(struere a bash "$A" echo INTUS 2>/dev/null)" = INTUS ]; credo $? "aedificatio intra aedificationem statim"
    [ "$("$O" -tace bash "$A" echo INTUS 2>&1)" = INTUS ]; credo $? "intra cursum probationum statim"

    n1="$(mittere a -gravis "$TENE" "$T/g1")"; donec quis_habet "CURRIT    $n1"
    struere b "$TENE" "$T/g2" 2>/dev/null & p1=$!; struere c "$TENE" "$T/g2" 2>/dev/null & p2=$!
    donec locus 'CURRIT .*arbor b' && donec locus 'CURRIT .*arbor c' && ! finitus "$n1"; credo $? "duae simul, dum cursus gravis probationum currit"
    struere d true 2> "$T/err3" & p3=$!
    donec grep -q 'exspectat - currit' "$T/err3"; credo $? "tertia dicit quid exspectet: $(grep -m1 exspectat "$T/err3")"
    : > "$T/g2"; wait $p1; wait $p2; wait $p3; credo $? "deinde currit"; : > "$T/g1"
    donec finitus "$n1"

    struere b sleep 600 2>/dev/null & struere c sleep 600 2>/dev/null & donec locus 'CURRIT .*arbor b'; donec locus 'CURRIT .*arbor c'
    # vocans vi occisus: aedificatio perit, locus liber
    for p in $(ps -ef | awk '/aedifica.sh sleep 600/ && !/awk/ {print $2}') $(ps | awk 'NR > 1 {print $1}' | while read -r q; do { tr "\\0" " " < "/proc/$q/cmdline"; } 2>/dev/null | grep -q "aedificatio/versio-[0-9]*/tools/aedifica.sh sleep 600" && echo "$q"; done); do kill -9 "$p" 2>/dev/null; done
    struere d true 2>/dev/null; credo $? "vocantibus occisis locus liber est"
    donec vacui; credo $? "nihil relictum"

    # mensurae ceditur in ordine, non in loco
    n1="$(mittere a -mensura "$TENE" "$T/g3")"; donec quis_habet "CURRIT    $n1"
    struere b true 2> "$T/err6" & p1=$!
    donec locus "EXSPECTAT .*mensura $n1 currit.*arbor b" && ! locus '^CURRIT'; credo $? "mensura currit: aedificatio in ordine manet, locus vacuus"
    AEDIFICATIO_INTUS=1 "$O" -quies 2> "$T/q"; [ $? -eq 0 ] && [ ! -s "$T/q" ] && ! finitus "$n1"; credo $? "-quies intra locum: statim"
    : > "$T/g3"; wait $p1; [ $? -eq 0 ] && finitus "$n1"; credo $? "mensura finita: currit"
    n1="$(mittere a -mensura "$TENE" "$T/g4")"; donec quis_habet "CURRIT    $n1"
    ORDO_QUIES_S=3 struere b true 2> /dev/null; [ $? -eq 0 ] && ! finitus "$n1"; credo $? "limes cessionis: aedificatio pergit"
    : > "$T/g4"; donec finitus "$n1"

    # quid moneatur: otium (etiam cum identidem rogatur), circulus, opus sanum
    export ORDO_LABOR_FENESTRA_S=2 ORDO_OTIUM_S=6
    struere b "$TENE" "$T/g5" 2>/dev/null & p1=$!
    ORDO_SILENTIUM_S=6 struere c bash -c 'while [ ! -e "$1" ] && [ $SECONDS -lt 300 ]; do :; done' _ "$T/g5" 2>/dev/null & p2=$!
    donec locus 'MONITUM.*vix laborat.*arbor b'; credo $? "otium monetur: $(bash "$A" -quis | grep -m1 'vix laborat')"
    circulus () { ORDO_SILENTIUM_S=6 bash "$A" -quis > "$T/q"; grep -q 'MONITUM.*processor laborat.*arbor c' "$T/q"; }; donec circulus; credo $? "circulus tacitus monetur: $(grep -m1 'processor laborat' "$T/q")"
    ! locus 'MONITUM.*arbor c'; credo $? "laborans infra limitem silentii: sine monito"
    : > "$T/g5"; wait $p1 && wait $p2; credo $? "monitus nihil occidit"
    unset ORDO_LABOR_FENESTRA_S ORDO_OTIUM_S

    export ORDO_LUDUS_CLASSIS="fumus_aedificationis_$$" ORDO_LUDUS_PAUSA_S=1
    unset ORDO_LUDUS
    mkdir -p "$T/lg"
    ( cd "$RADIX" && source tools/windows/ambitus.sh && msvc_ambitum_capere "$T/lg/ambitus.txt" \
        && MSYS2_ARG_CONV_EXCL='*' cl /nologo /TC /W3 /fp:precise /D_CRT_SECURE_NO_WARNINGS /Iinclude "/Fo$(cygpath -m "$T/lg")/" "/Fe$(cygpath -m "$T/lg")/ludus.exe" tools/windows/ludus_fictus.c ) < /dev/null > "$T/lg/cl.txt" 2>&1
    n1="$(ORDO_LUDUS=0 mittere e -levis "$T/lg/ludus.exe" "$ORDO_LUDUS_CLASSIS" 900)"; donec quis_habet "CURRIT    $n1"; sleep 1
    struere b sleep 600 2>/dev/null & p1=$!; donec locus 'CURRIT .*arbor b'
    struere c true 2> "$T/err5"; ! finitus "$n1" && ! grep -q ludus "$T/err5"; credo $? "fenestra probationis ex ordine ludus non est"
    in_arbore e -tolle "$n1" > /dev/null; donec finitus "$n1"
    "$T/lg/ludus.exe" "$ORDO_LUDUS_CLASSIS" 900 & ludus=$!; sleep 1
    struere c true 2> "$T/err4" & p2=$!
    donec grep -q 'ludus apertus' "$T/err4"; credo $? "dum luditur altera exspectat"
    p="$(ps | awk 'NR > 1 {print $1}' | while read -r q; do { tr "\\0" " " < "/proc/$q/cmdline"; } 2>/dev/null | grep -q "versio-[0-9]*/tools/aedifica.sh sleep 600" && echo "$q"; done)"
    kill -TERM $p 2>/dev/null; wait $p1; credo "$([ $? -eq 143 ]; echo $?)" "vocans TERM: 143"
    wait $p2; credo $? "dum luditur una currit"
    kill "$ludus" 2>/dev/null; wait "$ludus" 2>/dev/null
    donec vacui; credo $? "loci vacui"
    AEDIFICATIO_SEDES=/dev/null/x bash "$A" echo SINE 2>/dev/null | grep -qx SINE; credo $? "ordo locorum fractus neminem tenet"
fi

fi
echo "GREX PERACTUS"
[ "$fracta" -eq 0 ]
