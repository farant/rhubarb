#!/bin/bash
# tools/ambulator_rami.sh - quid ramus in tools/ambulator.c mutet, per
# functionem, et in quam plagulam functio divisione migret
# (project-specs/ambulator-divisio.tabula)
#
# Usus:   ./tools/ambulator_rami.sh RAMUS [BASIS]
#         ./tools/ambulator_rami.sh -probare
#         BASIS ordinarie: basis communis RAMI et HEAD
#
# Linea: PLAGULA TAB FUNCTIO TAB +ADDITAE -DELETAE TAB LINEAE, ut
#   'git show RAMUS:tools/ambulator.c' ibi legatur. (caput): ante
#   functionem primam aut inter functiones (inclusiones, structurae,
#   commentaria). NOVA: functio quam tabula nescit.
# -probare: omnis functio plagulae praesentis in tabula semel est.
#
# Exitus: 0 bene · 1 tabula non congruit · 2 usus
set -u
RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$RADIX" || exit 2
TABULA=project-specs/ambulator-divisio.tabula
FONS=tools/ambulator.c

# functiones cum lineis: TITULUS PRIMA ULTIMA. Forma domus: titulus in
# columna prima cum ' (', corpus inter '{' et '}' columnae primae
functiones () {
    awk '
        /^[a-z_][A-Za-z0-9_]* \($/ { titulus = $1; prima = FNR }
        /^\{/ && titulus != "" { intus = 1 }
        /^\}/ { if (intus) print titulus, prima, FNR
                intus = 0; titulus = "" }'
}
tabulam () {
    awk '!/^#/ && NF { plagula = $2; if ($2 == "manet:") plagula = "manet:"
        sub(/:$/, "", plagula)
        for (k = 3; k <= NF; k++) print $k, plagula }' "$TABULA"
}

if [ "${1:-}" = "-probare" ]; then
    vitia="$( { functiones < "$FONS" | awk '{ print $1, "F" }'; tabulam | awk '{ print $1, "T" }'; } |
        awk '{ n[$1 " " $2]++; t[$1] = 1 }
             END { for (k in t) {
                 if (!n[k " T"]) print "deest in tabula: " k
                 else if (n[k " T"] > 1) print "bis in tabula: " k
                 if (!n[k " F"]) print "deest in fonte: " k } }' | sort)"
    if [ -n "$vitia" ]; then printf '%s\n' "$vitia"; exit 1; fi
    echo "ambulator_rami: tabula $(tabulam | wc -l | tr -d ' ') functiones, omnes congruunt"
    exit 0
fi
[ $# -ge 1 ] && [ $# -le 2 ] || { sed -n '6,9p' "$0" >&2; exit 2; }
git rev-parse -q --verify "$1^{commit}" >/dev/null || { echo "ambulator_rami: '$1' ignotus" >&2; exit 2; }
BASIS="${2:-$(git merge-base "$1" HEAD)}"
T="$(mktemp -d)" || exit 2
trap 'rm -rf "$T"' EXIT
git show "$BASIS:$FONS" | functiones > "$T/a" || exit 2
git show "$1:$FONS" | functiones > "$T/b" || exit 2
tabulam > "$T/t"
git diff -U0 "$BASIS" "$1" -- "$FONS" | awk -v A="$T/a" -v B="$T/b" -v P="$T/t" '
    function lege(via, f, p, u,   n, l, s) {
        while ((getline l < via) > 0) { split(l, s, " "); n++
            f[n] = s[1]; p[n] = s[2]; u[n] = s[3] }
        return n }
    function quae(l, n, f, p, u,   k) {
        for (k = 1; k <= n; k++) if (l >= p[k] && l <= u[k]) return f[k]
        return "(caput)" }
    BEGIN { na = lege(A, fa, pa, ua); nb = lege(B, fb, pb, ub)
        while ((getline l < P) > 0) { split(l, s, " "); plagula[s[1]] = s[2] } }
    /^@@/ { split($2, m, ","); a = -m[1]; split($3, m, ","); b = m[1] + 0; next }
    /^---|^\+\+\+/ { next }
    /^-/ { f = quae(a, na, fa, pa, ua); a++; del[f]++; omnes[f] = 1 }
    /^\+/ { f = quae(b, nb, fb, pb, ub); add[f]++; omnes[f] = 1
        if (loci[f] == "") loci[f] = b
        b++ }
    END { for (f in omnes) printf "%s\t%s\t+%d -%d\t%s\n",
            f == "(caput)" ? "(caput)" : (f in plagula ? plagula[f] : "NOVA"),
            f, add[f], del[f], loci[f] == "" ? "-" : loci[f] }' | sort
