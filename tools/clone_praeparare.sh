#!/bin/bash
# tools/clone_praeparare.sh - clone NOVUM ad portas parare
#
# Portae (generata, interrogationes, ...) iudicant, non aedificant: in
# clone novo instrumenta localia (bin/, build/) desunt, ergo transitus
# primus ruber erat sine vitio ullo commisso (2026-12-29: bin/
# capsula_generare, bin/umbrator, bin/stml, build/fabrica/clausurae).
# Hoc scriptum omnia localia struit ordine quem bin/fabrica novit.
#
# NIHIL INSTALLAT: metae extra arborem (~/.bin) omittuntur et
# nominantur.
#
# NIHIL CELAT: si regeneratio plagulam COMMISSAM mutat, plagula commissa
# vetus est. Mutatio monstratur, plagula commissa restituitur (porta
# generata eam STALUM nominabit), exitus 1. Ideo arbor sine mutationibus
# poscitur - aliter restitutio opus alienum deleret.
#
# Usus:   ./tools/clone_praeparare.sh
# Exitus: 0 parata · 1 plagula commissa vetus aut meta non sanata
#         · 2 arbor mutata aut iudex non structus
set -u
RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$RADIX" || exit 2

if [ -n "$(git status --porcelain --untracked-files=no)" ]; then
    echo "clone_praeparare: arbor mutationes habet - commissum purum posco:" >&2
    git status --short --untracked-files=no | head -5 >&2
    exit 2
fi
# acta EXTRA arborem: fabrica scripturam omnem intra eam observat, et
# plagula quae dum sanat crescit 'scripsit extra vestigium' fit
ACTA="$(mktemp -d "${TMPDIR:-/tmp}/clone_praeparare.XXXXXX")" || exit 2
for instrumentum in ferramenta fabrica aedilis; do
    "./tools/${instrumentum}_struere.sh" > "$ACTA/$instrumentum.txt" 2>&1 || {
        echo "clone_praeparare: $instrumentum non structum ($ACTA/$instrumentum.txt)" >&2
        exit 2
    }
done

# metae sanandae: AGENDUM <actio> (<tempus>) - <artificium>: <causa>
_agenda () {
    bin/fabrica sanare -siccum 2> /dev/null \
        | sed -n 's/^AGENDUM  *[^ ]* .* - \([^ :]*\):.*/\1/p'
}
# sanatio metam novam detegere potest (FORTASSE -> AGENDUM): gyri
gyrus=0
AGENDA=""
while [ "$gyrus" -lt 8 ]; do
    AGENDA="$(_agenda | grep -v '^[~/]')"
    [ -z "$AGENDA" ] && break
    gyrus=$((gyrus + 1))
    echo "  gyrus $gyrus: $(printf '%s\n' "$AGENDA" | wc -l | tr -d ' ') metae"
    # shellcheck disable=SC2086
    bin/fabrica sanare $AGENDA > "$ACTA/gyrus_$gyrus.txt" 2>&1
    PRIOR="$AGENDA"
    AGENDA="$(_agenda | grep -v '^[~/]')"
    # nihil profectum: iterare idem inane est
    [ "$AGENDA" = "$PRIOR" ] && break
done

malae=0
if [ -n "$AGENDA" ]; then
    echo "  NON SANATAE (acta: $ACTA/gyrus_$gyrus.txt):"
    printf '%s\n' "$AGENDA" | sed 's/^/    /'
    malae=1
fi
_agenda | grep '^[~/]' | sed 's/^/  omissa (institutio): /'
MUTATAE="$(git diff --name-only)"
if [ -n "$MUTATAE" ]; then
    echo "  COMMISSAE VETERES (regeneratio differt; restitutae):"
    git diff --stat | sed 's/^/    /'
    git diff > "$ACTA/differentia.patch"
    printf '%s\n' "$MUTATAE" | while IFS= read -r via; do
        git checkout -q -- "$via"
    done
    malae=1
fi
if [ "$malae" -ne 0 ]; then
    echo "clone_praeparare: FRACTUM (acta: $ACTA)"
    exit 1
fi
rm -rf "$ACTA"
echo "clone_praeparare: paratum"
