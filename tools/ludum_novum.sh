#!/bin/bash
# tools/ludum_novum.sh - ludum novum ex tirone transcribere
#
# Plagulas tironis (tools, include, lib, probationes) sub nomine novo
# scribit, et in strata.stml, aedificatio.stml, docs/ginger-ale.md
# partes eius iterat. Nihil obruit: si plagula ulla iam est, nihil
# facit. Idem in Mac, Linux et Windows (Git Bash).
#
# Usus: ./tools/ludum_novum.sh NOMEN
#   NOMEN: litterae minusculae, III .. XVI, ut 'piscator'
# Exitus: 0 factum | 1 vitium | 2 usus pravus
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 1

n="${1:-}"
if [ $# -ne 1 ] || ! printf '%s' "$n" | grep -Eq '^[a-z]{3,16}$'; then
    echo "usage: ./tools/ludum_novum.sh NAME" >&2
    echo "  NAME: 3 to 16 small letters, one Latin word, like piscator" >&2
    exit 2
fi
# verba quae latina.h aut C sibi tenent identificatores esse nequeunt
if grep -Eq "^#define[[:space:]]+$n([[:space:]]|\$)" include/latina.h \
    || printf '%s' "$n" | grep -Eq '^[ivxlcdm]+$' \
    || printf ' %s ' auto break case char const continue default do \
        double else enum extern float for goto if int long main register \
        return short signed sizeof static struct switch typedef union \
        unsigned void volatile while | grep -q " $n "; then
    echo "ludum_novum: '$n' is a word of C or latina.h; choose another" >&2
    exit 1
fi

M="$(printf '%s' "$n" | tr 'a-z' 'A-Z')"
T="$(printf '%s' "$n" | cut -c1 | tr 'a-z' 'A-Z')$(printf '%s' "$n" | cut -c2-)"

fontes="$(git ls-files -co --exclude-standard -- 'tools/tiro.c' \
    'tools/tiro_struere.sh' 'include/tiro_*.h' 'lib/tiro_*.c' \
    'probationes/probatio_tiro_*.c')"
[ -n "$fontes" ] || { echo "ludum_novum: tiro is missing" >&2; exit 1; }
iam="$(git ls-files -co --exclude-standard -- "tools/$n.c" \
    "tools/${n}_*" "include/$n.h" "include/${n}_*" "lib/$n.c" \
    "lib/${n}_*" "probationes/probatio_$n.c" "probationes/probatio_${n}_*")"
if [ -n "$iam" ] || grep -q "titulus=\"$n\"" strata.stml aedificatio.stml
then
    echo "ludum_novum: '$n' is taken:" >&2
    printf '%s\n' "$iam" >&2
    exit 1
fi

# 'tiro' solum ubi verbum aut pars identificatoris est (non 'tironis')
muta() {
    sed -E -e "s/(^|[^a-z])tiro([^a-z]|\$)/\\1$n\\2/g" \
        -e "s/(^|[^a-z])tiro([^a-z]|\$)/\\1$n\\2/g" \
        -e "s/TIRO/$M/g" -e "s/Tiro/$T/g" \
        -e '/^ \* EXEMPLAR:/,/^ \*$/d' \
        -e 's/ludus exemplaris: .*"$/ludus novus, ex tirone ortus"/' \
        -e 's/ludus exemplaris/ludus novus/' \
        -e '/^The starter: a tiny/,/^$/c\
A new game, begun as a copy of `tiro`. Say here what it is.\
'
}
# partem plagulae @1 inter lineas @2 et @3 sub nomine novo post ipsam
# iterat.
itera() {
    awk -v a="$2" -v b="$3" 'index($0, a) { intra = 1 }
        intra { print } intra && index($0, b) { exit }' "$1" \
        | muta > "$1.pars"
    [ -s "$1.pars" ] || { rm -f "$1.pars"; return 1; }
    awk -v a="$2" -v b="$3" -v pars="$1.pars" '{ print }
        index($0, a) { intra = 1 }
        intra && index($0, b) { intra = 0
            if (!facta) { facta = 1; print ""
                while ((getline l < pars) > 0) print l } }' \
        "$1" > "$1.nova" && mv "$1.nova" "$1"
    rm -f "$1.pars"
}

for f in $fontes; do
    g="$(printf '%s' "$f" | sed "s/tiro/$n/")"
    muta < "$f" > "$g" || exit 1
    git add -N "$g"
    echo "  $g"
done
chmod +x "tools/${n}_struere.sh"

itera strata.stml '<familia titulus="tiro"' 'plagulae="tools/tiro.c"/>' \
    && itera aedificatio.stml '<actio titulus="tiro"' '</actio>' \
    && itera docs/ginger-ale.md '### `tiro`' '| `tools/tiro` |' || {
    echo "ludum_novum: could not register $n; see git diff" >&2; exit 1; }

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        strue="./tools/windows/instrumentum_struere.sh $n" ;;
    *)
        strue="./tools/${n}_struere.sh" ;;
esac
echo
echo "Your game is $T. Build it, then play it:"
echo "  $strue"
echo "  bin/$n"
echo "Next: docs/new-game.md. Its rules are in lib/${n}_ludus.c."
echo "Describe it in strata.stml and docs/ginger-ale.md (search for $n)."
