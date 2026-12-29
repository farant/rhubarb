#!/bin/bash
# tools/ambulator_scaenae_probare.sh - ambulator_scaenae.sh ipsum
# probat, sine ambulatore et sine schirmo: ambulator FICTUS "imagines"
# scribit quarum contentum cursus numerus regit.
#
# Usus: ./tools/ambulator_scaenae_probare.sh
# Exitus: 0 omnia bona | 1 aliquid fractum
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 1
T="$(mktemp -d)" || exit 1
trap 'rm -rf "$T"' EXIT
case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) E=.exe ;; *) E= ;; esac
mkdir -p "$T/tools" "$T/bin" "$T/build"
cp tools/ambulator_scaenae.sh "$T/tools/"
printf '#!/bin/sh\necho sheep\n' > "$T/bin/statuae$E"
echo volumen > "$T/build/mundus.volumen"
# ambulator fictus: series contentorum ex plagula 'series' (linea per
# cursum scaenae mutabilis; ultima manet). MUTABILES = scaenae
cat > "$T/bin/fictus" <<'F'
#!/bin/sh
R="$(cd "$(dirname "$0")/.." && pwd)"
while [ $# -gt 0 ]; do
    [ "$1" = -capturae-via ] && via="$2"
    shift
done
s="$(basename "$via")"
echo idem > "${via}_000001.png"
c=idem
if grep -qw "$s" "$R/mutabiles" 2> /dev/null; then
    n=$(($(cat "$R/numerus_$s" 2> /dev/null || echo 0) + 1))
    echo $n > "$R/numerus_$s"
    c="$(sed -n "${n}p" "$R/series")"
    [ -n "$c" ] || c="$(tail -1 "$R/series")"
fi
echo "$c" > "${via}_000002.png"
F
chmod +x "$T/bin/fictus" "$T/bin/statuae$E"
S="$T/tools/ambulator_scaenae.sh"
C="$T/build/ambulator_scaenae"
fractae=0 omnes=0
# proba TITULUS exitus_speratus exemplar ("" = nullum) ; effusio in $T/e
iudica () {
    omnes=$((omnes + 1))
    if [ "$rc" -eq "$2" ] && { [ -z "$3" ] || grep -q "$3" "$T/e"; }; then
        echo "  bene    $1"
    else
        echo "  FRACTA  $1: exitus $rc (speratus $2), exemplar '$3'"
        sed 's/^/          /' "$T/e"
        fractae=$((fractae + 1))
    fi
}
# para MUTABILES SERIES...: copia 'copia' nova
para () {
    rm -rf "$C"/copia* "$T"/numerus_*
    printf '%s\n' "$1" > "$T/mutabiles"
    shift
    printf '%s\n' "$@" > "$T/series"
    "$S" capere copia -binarium "$T/bin/fictus" > "$T/e" 2>&1
}
confer () { "$S" conferre "$@" > "$T/e" 2>&1; rc=$?; }
iterationes () { ls -d "$C"/copia.iterum* 2> /dev/null | grep -c .; }
numerum_iudica () {
    n="$(iterationes)"
    rc=$([ "$n" -eq "$2" ] && echo 0 || echo 1)
    echo "iterationes $n, speratae $2" > "$T/e"
    iudica "$1" 0 ""
}

para "" idem
mv "$C/copia" "$C/referentia"

para "" idem
confer referentia copia
iudica "eaedem" 0 "OMNES EAEDEM: eaedem 16"
numerum_iudica "eaedem: nihil iteratur" 0

para "nubes" novum
confer referentia copia
iudica "mutatio certa: MUTATA, exitus 1" 1 "^MUTATA: nubes_000002"
numerum_iudica "mutatio certa: bis iteratur" 2

para "nubes" semel idem
confer referentia copia
iudica "copia sola aliena: INSTABILIS, exitus 3" 3 \
    "^INSTABILIS: nubes_000002"
[ -f "$C/copia/nubes_000002.png" ] \
    && [ "$(cat "$C/copia/nubes_000002.png")" = semel ]
rc=$?
iudica "imago aliena servatur" 0 ""

para "nubes" unum duo tria
confer referentia copia
iudica "cursus omnes dissentiunt: INSTABILIS" 3 "^INSTABILIS: nubes"

para "nubes" unum duo duo
confer referentia copia
iudica "iterationes consentiunt sed copia non redit" 3 \
    "^INSTABILIS: nubes"

para "castellum palus nubes" novum
confer referentia copia
iudica "tres scaenae: mutatio lata, exitus 1" 1 "NON ITERATUR: scaenae 3"
numerum_iudica "tres scaenae: nihil iteratur" 0

para "nubes" novum
confer -semel referentia copia
iudica "-semel" 1 "^DIFFERT: nubes_000002"
numerum_iudica "-semel: nihil iteratur" 0

para "nubes" novum
echo "# alia" >> "$T/bin/fictus"
confer referentia copia
iudica "binarium interim mutatum" 1 "NON ITERATUR: binarium"

para "" idem
rm -f "$C/copia/modus.txt"
confer referentia copia
iudica "copia sine modus.txt recusatur" 2 "modus.txt deest"
confer copia referentia
iudica "referentia sine modus.txt recusatur" 2 "modus.txt deest"

para "nubes" novum
echo fenestra > "$C/copia/modus.txt"
confer referentia copia
iudica "modi diversi recusantur" 2 "modi capiendi diversi"
cp -r "$C/referentia" "$C/visa"
echo fenestra > "$C/visa/modus.txt"
confer visa copia
iudica "fenestra visa non sponte iteratur" 1 "NON ITERATUR: copia in fen"
numerum_iudica "fenestra visa: nihil iteratur" 0

echo "AMBULATOR SCAENAE: $((omnes - fractae))/$omnes bonae"
[ $fractae -eq 0 ]
