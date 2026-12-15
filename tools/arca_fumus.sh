#!/bin/bash
# tools/arca_fumus.sh - fumus VIVUS arcae contra situlam veram
# (arca-plan-2 T10). NON CURRITUR NISI FRANUS IUBET.
#
# Arcam NOVAM condit (identitas eius fortuita radix omnium obiectorum
# est: nihil alienum tangitur), volumen temptaminis sigillat, statum
# et verificationem petit, in directorium temporarium restituit et
# comparat, deinde rotationem et phrasim novam probat.
#
# SITULA NUMQUAM PURGATUR: arca nihil delet (situla serata esse
# potest). In fine enumerat quid reliquerit - obiecta sigillata sub
# identitate arcae temptaminis, cuius anulus cum directorio temporario
# perit (ergo nemo ea umquam aperit).
#
# Nihil secreti scribit: phrasis in filum 0600 directorii temporarii
# it, numquam in terminale; directorium in exitu deletur.
#
# Usus:   tools/arca_fumus.sh PROFILUM_HORREI SITULA
#         (ARCA=via binarii, ordinarium bin/arca; HORREUM=via binarii
#         horrei, ordinarium build/aedilis/horreum/horreum; PLASTICA=
#         via binarii plasticae, ordinarium bin/plastica - volumen
#         temptaminis ex plastica/res condit)
# Exitus: 0 omnia bene; 1 gradus defecit (nominatur); 2 usus.
set -u
[ $# -eq 2 ] || { echo "usus: tools/arca_fumus.sh PROFILUM_HORREI SITULA" >&2; exit 2; }
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$RADIX_DIR"
PROFILUM_HORREI="$1"
SITULA="$2"
A="${ARCA:-bin/arca}"
H="${HORREUM:-build/aedilis/horreum/horreum}"
PL="${PLASTICA:-bin/plastica}"
for b in "$A" "$H" "$PL"; do
    [ -x "$b" ] || { echo "arca_fumus: $b deest" >&2; exit 2; }
done
umask 077
D="$(mktemp -d "${TMPDIR:-/tmp}/arca-fumus.XXXXXX")"
trap 'rm -rf "$D"' EXIT
mkdir "$D/opus"

fractum () { echo "ARCA FUMUS FRACTUS ($PROFILUM_HORREI): $*" >&2; [ -s "$D/err" ] && cat "$D/err" >&2; exit 1; }
a () { "$A" -profilum "$D/profilum.stml" "$@" 2>"$D/err"; }

cat > "$D/profilum.stml" <<PROFILUM
<arca horreum="$PROFILUM_HORREI" situla="$SITULA"
      anulus="$D/anulus" opus="$D/opus">
  <volumen via="$D/vivum.volumen"/>
</arca>
PROFILUM

# volumen temptaminis: res plasticae (acta et massae verae)
"$PL" condere -volumen "$D/vivum.volumen" >/dev/null 2>"$D/err" || fractum "volumen temptaminis (plastica condere)"

# init: linea prima relatio, linea altera phrasis (in filum, non in terminale)
a init > "$D/init" || fractum "init"
ARCA_ID="$(sed -n 's/^arca init \([0-9A-Z]\{26\}\): claves 1$/\1/p' "$D/init")"
[ -n "$ARCA_ID" ] || fractum "init: linea relationis"
sed -n 's/^phrasis //p' "$D/init" > "$D/phrasis"
[ -s "$D/phrasis" ] || fractum "init: phrasis non monstrata"
sed -i '' '/^phrasis /d' "$D/init" 2>/dev/null || sed -i '/^phrasis /d' "$D/init"
[ "$(stat -f %Lp "$D/anulus" 2>/dev/null || stat -c %a "$D/anulus")" = "600" ] || fractum "anulus non 0600"
echo "arca temptaminis: $ARCA_ID"

a seal > "$D/seal1" || fractum "seal primus"
grep -q "^arca seal [0-9A-Z]\{26\}: segmenta [1-9]" "$D/seal1" || fractum "seal primus: nullum segmentum"
REPLICA="$(sed -n 's/^arca seal \([0-9A-Z]\{26\}\): .*/\1/p' "$D/seal1")"
a seal > "$D/seal2" || fractum "seal alter"
grep -q ": segmenta 0 acta 0 massae 0 (iam 0) octeti 0 imago 0 " "$D/seal2" || fractum "seal alter aliquid scripsit"
# cursus primus imaginem primam iam posuit: snapshot sine actis novis
# eandem invenit ("imago 0") - imagines in linea verify numerantur
a snapshot > "$D/imago" || fractum "snapshot"

a status > "$D/status" || fractum "status"
grep -q "^arca status $REPLICA: incarnatio $REPLICA finis 00000001-.* claves 1$" "$D/status" || fractum "status: linea"
a status "$REPLICA" > "$D/status2" || fractum "status REPLICA"

a verify -specimen 5 -acta > "$D/verify" || fractum "verify"
grep -q " specimen 5 .* vitia 0 " "$D/verify" || fractum "verify: linea"
grep -q " imagines [1-9]" "$D/verify" || fractum "verify: nulla imago enumerata"

# restitutio cum anulo; comparatio per verify -acta voluminis restituti
# contra rivum incarnationis SUAE non valet (rivus eius nondum est):
# acta et manifestum per sqlite3 comparantur si adest
a restore "$REPLICA" "$D/restitutum.volumen" > "$D/restore" || fractum "restore (anulus)"
grep -q "^arca restore $REPLICA: " "$D/restore" || fractum "restore: linea"
[ -f "$D/restitutum.volumen" ] || fractum "restore: volumen abest"
a restore "$REPLICA" "$D/restitutum.volumen" >/dev/null && fractum "restore in viam exsistentem non recusavit"
if command -v sqlite3 >/dev/null 2>&1; then
    Q="SELECT seq, genus, datum FROM acta ORDER BY seq"
    sqlite3 "$D/vivum.volumen" "$Q" > "$D/acta.viva" || fractum "sqlite3 vivum"
    sqlite3 "$D/restitutum.volumen" "$Q" > "$D/acta.restituta" || fractum "sqlite3 restitutum"
    cmp -s "$D/acta.viva" "$D/acta.restituta" || fractum "acta restituta differunt"
    Q="SELECT sigillum, length(contentum) FROM massae ORDER BY rowid"
    sqlite3 "$D/vivum.volumen" "$Q" > "$D/massae.vivae" || fractum "sqlite3 massae"
    sqlite3 "$D/restitutum.volumen" "$Q" > "$D/massae.restitutae" || fractum "sqlite3 massae restitutae"
    cmp -s "$D/massae.vivae" "$D/massae.restitutae" || fractum "massae restitutae differunt"
else
    echo "arca_fumus: sqlite3 abest - comparatio actorum omissa" >&2
fi

# rotatio et phrasis nova; deinde restitutio SINE anulo cum phrasi nova
a rotate < "$D/phrasis" > "$D/rotate" || fractum "rotate"
grep -q "^arca rotate $ARCA_ID: claves 2$" "$D/rotate" || fractum "rotate: linea"
a seal >/dev/null || fractum "seal post rotationem"
a phrase > "$D/phrase" || fractum "phrase"
sed -n 's/^phrasis //p' "$D/phrase" > "$D/phrasis.nova"
[ -s "$D/phrasis.nova" ] || fractum "phrase: phrasis non monstrata"
cat > "$D/novum.stml" <<PROFILUM
<arca horreum="$PROFILUM_HORREI" situla="$SITULA" arca="$ARCA_ID"
      anulus="$D/anulus.novus" opus="$D/opus"/>
PROFILUM
"$A" -profilum "$D/novum.stml" restore "$REPLICA" "$D/ex-phrasi.volumen" < "$D/phrasis.nova" > "$D/restore2" 2>"$D/err" || fractum "restore (phrasis)"
[ -f "$D/ex-phrasi.volumen" ] || fractum "restore (phrasis): volumen abest"
cmp -s "$D/anulus" "$D/anulus.novus" || fractum "anulus ex situla non idem"

# nihil secreti in exitibus servatis
for f in "$D/init" "$D/seal1" "$D/status" "$D/verify" "$D/restore" "$D/rotate" "$D/restore2"; do
    grep -qF -f "$D/phrasis" "$f" && fractum "phrasis in exitu ($f)"
done

echo "RELICTA in situla $SITULA sub $ARCA_ID/ (nihil deletur):"
"$H" -profilum "$PROFILUM_HORREI" enumerare "$ARCA_ID/" | awk '{ n++; o += $1 } END { printf "  %d obiecta, %d octeti\n", n, o }'
echo "ARCA FUMUS BONUS ($PROFILUM_HORREI): init seal snapshot status verify restore rotate phrase restore-ex-phrasi"
