#!/bin/bash
# tools/moderamen_fumus.sh - fumus bin/moderamen (moderamen-spec
# unitas 6): plagula manu scripta relecta lineas exspectatas dat,
# usus et recusationes; in macOS fons vivus per secundas duas
# aperitur (sine moderamine nihil imprimit). Nihil extra directorium
# temporarium scribit. Manu curritur post
# ./tools/moderamen_struere.sh.
#
# Usus: ./tools/moderamen_fumus.sh     Exitus: 0 omnia bona, 1 fracta.
set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
B=bin/moderamen
T="$(mktemp -d "${TMPDIR:-/tmp}/moderamen_fumus.XXXXXX")"
trap 'rm -rf "$T"' EXIT
fracta=0
proba() {  # proba <descriptio> <exitus speratus> <mandatum...>
    local d="$1" sp="$2"; shift 2
    "$@" >"$T/out" 2>"$T/err"; local rc=$?
    if [ "$rc" -ne "$sp" ]; then
        echo "FRACTA: $d (exitus $rc, speratus $sp)"; sed 's/^/    /' "$T/err"
        fracta=$((fracta + 1))
    fi
}
contine() {  # contine <descriptio> <plagula> <textus>
    grep -q -- "$3" "$2" || { echo "FRACTA: $1 ('$3' abest)"; fracta=$((fracta + 1)); }
}
[ -x "$B" ] || { echo "moderamen_fumus: $B abest (./tools/moderamen_struere.sh)"; exit 1; }

L='bullae="0" sinister_x="0" sinister_y="0" dexter_x="0" dexter_y="0" trahens_sinister="0" trahens_dexter="0"'
# duo moderamina: bulla; fluxus intra zonam mortuam (omittitur);
# conexio cum bulla pressa; trahens ultra limen; manubrium ignotum
# (non acceptum); seiunctio et reditus in sedem eandem
cat > "$T/duo.stml" <<EOF
<moderamen_index>
  <captum genus="conexa" tempus="100" manubrium="0" familia="xbox" titulus="Xbox One" $L/>
  <captum genus="mutata" tempus="116" manubrium="0" bullae="1" sinister_x="0" sinister_y="0" dexter_x="0" dexter_y="0" trahens_sinister="0" trahens_dexter="0"/>
  <captum genus="mutata" tempus="130" manubrium="0" bullae="1" sinister_x="900" sinister_y="-300" dexter_x="0" dexter_y="0" trahens_sinister="0" trahens_dexter="0"/>
  <captum genus="conexa" tempus="140" manubrium="3" familia="playstation" titulus="DualSense" bullae="2" sinister_x="0" sinister_y="0" dexter_x="0" dexter_y="0" trahens_sinister="0" trahens_dexter="0"/>
  <captum genus="mutata" tempus="150" manubrium="0" bullae="128" sinister_x="32767" sinister_y="0" dexter_x="0" dexter_y="0" trahens_sinister="0" trahens_dexter="66"/>
  <captum genus="mutata" tempus="155" manubrium="9" bullae="1" sinister_x="0" sinister_y="0" dexter_x="0" dexter_y="0" trahens_sinister="0" trahens_dexter="0"/>
  <captum genus="seiuncta" tempus="900" manubrium="0"/>
  <captum genus="conexa" tempus="1000" manubrium="5" familia="xbox" titulus="Xbox One" $L/>
</moderamen_index>
EOF
cat > "$T/exspectata" <<EOF
[     0] sedes 0 CONEXA xbox 'Xbox One'
[    16] sedes 0 A                 S      0      0  D      0      0  T   0   0
[    40] sedes 1 CONEXA playstation 'DualSense'
[    40] sedes 1 B                 S      0      0  D      0      0  T   0   0
[    50] sedes 0 TD                S  32767      0  D      0      0  T   0  66
[   800] sedes 0 SEIUNCTA
[   900] sedes 0 CONEXA xbox 'Xbox One'
finis: notitiae 7 (impressae 7), confusae 0, remotae 0, amissae 0, neglecta 0
lecta: 8 capta ex $T/duo.stml, 1 non accepta
EOF

proba "vexillum ignotum usus" 2 "$B" -magnus
proba "positivum usus" 2 "$B" "$T/duo.stml"
proba "-legere sine valore usus" 2 "$B" -legere
proba "-legere bis usus" 2 "$B" -legere "$T/duo.stml" -legere "$T/duo.stml"
proba "-legere cum -inscribere usus" 2 "$B" -legere "$T/duo.stml" -inscribere "$T/x.stml"
proba "-legere cum -secundae usus" 2 "$B" -legere "$T/duo.stml" -secundae 1
proba "-secundae 0 usus" 2 "$B" -secundae 0
proba "-secundae negativae usus" 2 "$B" -secundae -3
proba "-secundae non numerus usus" 2 "$B" -secundae 3x
proba "-secundae vacuae usus" 2 "$B" -secundae ""
proba "-secundae nimiae usus" 2 "$B" -secundae 86401
contine "usus nominatur" "$T/err" "^usus: moderamen "
[ ! -e "$T/x.stml" ] || { echo "FRACTA: usus plagulam scripsit"; fracta=$((fracta + 1)); }
proba "provenientia" 0 "$B" -provenientia

proba "relegere duo moderamina" 0 "$B" -legere "$T/duo.stml"
cmp -s "$T/out" "$T/exspectata" || {
    echo "FRACTA: lineae relectae aliae sunt"; diff "$T/exspectata" "$T/out" | sed 's/^/    /'
    fracta=$((fracta + 1)); }

proba "plagula absens" 1 "$B" -legere "$T/nulla.stml"
contine "plagula nominatur" "$T/err" "nulla.stml' legi non potest"
echo "<x/>" > "$T/mala.stml"
proba "plagula aliena recusatur" 1 "$B" -legere "$T/mala.stml"
contine "recusatio nominatur" "$T/err" "mala.stml' recusata"
[ ! -s "$T/out" ] || { echo "FRACTA: plagula recusata lineas dedit"; fracta=$((fracta + 1)); }

# plagula quae iam est non superscribitur (ante fontem apertum)
cp "$T/duo.stml" "$T/servata.stml"
proba "inscribere super plagulam recusat" 1 "$B" -secundae 1 -inscribere "$T/duo.stml"
contine "causa nominatur" "$T/err" "iam est; non superscribitur"
# secundae maximae (dies unus) accipiuntur: recusatio plagulae est,
# non usus
proba "-secundae 86400 licent" 1 "$B" -secundae 86400 -inscribere "$T/duo.stml"
cmp -s "$T/duo.stml" "$T/servata.stml" || { echo "FRACTA: plagula superscripta"; fracta=$((fracta + 1)); }

# fons vivus (macOS solum): secunda una, plagula nova scripta et
# relecta; moderamen conexum licet (lineae eius non iudicantur)
if [ "$(uname)" = "Darwin" ]; then
    SECONDS=0
    proba "vivus per secundas duas" 0 "$B" -secundae 2 -inscribere "$T/viva.stml"
    # -secundae finit: nec statim nec sero
    { [ "$SECONDS" -ge 2 ] && [ "$SECONDS" -le 4 ]; } || { echo "FRACTA: -secundae 2 duravit $SECONDS s"; fracta=$((fracta + 1)); }
    contine "fons apertus" "$T/out" "^moderamen: fons apertus"
    contine "summa" "$T/out" "^finis: notitiae "
    contine "inscripta nuntiatur" "$T/out" "^inscripta: [0-9]* capta in $T/viva.stml$"
    [ -s "$T/viva.stml" ] || { echo "FRACTA: plagula viva abest"; fracta=$((fracta + 1)); }
    [ "$(tail -c 1 "$T/viva.stml" | od -An -c | tr -d ' ')" = '\n' ] || { echo "FRACTA: plagula sine fine lineae"; fracta=$((fracta + 1)); }
    proba "plagula viva relegitur" 0 "$B" -legere "$T/viva.stml"
    contine "nulla non accepta" "$T/out" ", 0 non accepta$"
else
    proba "sine fonte recusat" 1 "$B" -secundae 1
    contine "fons nominatur" "$T/err" "fons moderaminum aperiri non"
fi

if [ "$fracta" -eq 0 ]; then
    echo "MODERAMEN FUMUS: omnia bona"; exit 0
fi
echo "MODERAMEN FUMUS: $fracta fracta"; exit 1
