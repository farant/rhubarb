#!/bin/bash
# porta_windows.sh - PORTA compilationis Windows (MSVC)
#
# Soror portae Linux (porta_linux.sh): percursus lib/*.c +
# gesta/fontes/*.c sub cl (syntaxis et typi soli, /Zs); fracturae
# contra pinnas exspectatas (tools/windows/exspectata_msvc.txt, forma
# via<TAB>causa) comparantur. In Windows IPSO currit (Git Bash) - cl
# in vase non habetur.
#
# Usus: ./porta_windows.sh            # percursus + comparatio
#       ./porta_windows.sh -pinnas    # tabulam pinnarum ex statu
#                                     #   praesenti in stdout scribit
# Exitus: 0 = frons tenet | 1 = fractura NOVA (nominata) | 2 = apparatus
#
# Decreta vexillorum (2026-12-09, prima lux):
#   /TC /W3: C, gradus monitorum ordinarius. Monita NONDUM porta sunt
#     (/W4 /WX = opus posterius); errores soli numerantur.
#   _CRT_SECURE_NO_WARNINGS: C4996 (sprintf, strcpy, getenv "non tuta")
#     querela MSVC de C norma ipso est, non vitium domus (CM monita).
#   /we4013: functio non declarata ERROR est, non monitum - aliter
#     vocatio POSIX (nanosleep, getpid) sub /Zs munda videretur et in
#     nexu demum caderet (inventum 2026-12-09: vates.c).
#   /fp:precise: ut in omnibus vexillis MSVC (issues/00650); hic codex
#     nullus gignitur, sed frons eadem vexilla videt.
#   radices inclusae: aedilis.stml <inclusa> (una sedes, ut vexilla_radices)
set -u
cd "$(dirname "${BASH_SOURCE[0]}")" || exit 2

SCRATCH="build/porta_windows"
PINNAE="tools/windows/exspectata_msvc.txt"
mkdir -p "$SCRATCH"

PINNAS_SCRIBERE=0
for a in "$@"; do
    case "$a" in
        -pinnas) PINNAS_SCRIBERE=1 ;;
        *) echo "porta_windows: argumentum ignotum $a" >&2; exit 2 ;;
    esac
done

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) ;;
    *) echo "porta_windows: in Windows solo currit (Git Bash)" >&2; exit 2 ;;
esac

# plagula responsi: vexilla, radices, fontes (viae cum '/')
RSP="$SCRATCH/responsum.rsp"
{
    echo "/TC /W3 /we4013 /fp:precise /D_CRT_SECURE_NO_WARNINGS"
    sed -n '/<inclusa>/,/<\/inclusa>/s/^ *<via (>\(.*\)$/\/I\1/p' aedilis.stml \
        | tr -d '\r'
    for f in lib/*.c gesta/fontes/*.c; do
        echo "$f"
    done
} > "$RSP"

rm -f "$SCRATCH/cl_effusio.txt" "$SCRATCH/percursus_summa.tsv"
cmd //c 'tools\windows\percursus.bat' || { echo "porta_windows: apparatus (percursus.bat)" >&2; exit 2; }
[ -s "$SCRATCH/cl_effusio.txt" ] || { echo "porta_windows: effusio cl vacua" >&2; exit 2; }

# errores per fontem: cl nominat aut fontem ipsum ('lib\x.c(12): error')
# aut caput cum '(compiling source file lib\x.c)'. Error sine fonte
# agnito = apparatus (numquam tacite omissus).
SUMMA="$SCRATCH/percursus_summa.tsv"
ERRORES="$SCRATCH/errores.txt"
tr -d '\r' < "$SCRATCH/cl_effusio.txt" | tr '\\' '/' \
    | grep -E '(: | )(fatal )?error [A-Z]+[0-9]+' > "$ERRORES"
awk '
    {
        via = ""
        if (match($0, /\(compiling source file [^)]*\)/)) {
            via = substr($0, RSTART + 23, RLENGTH - 24)
        } else if (match($0, /^[^(]*\(/)) {
            via = substr($0, 1, RLENGTH - 1)
        }
        sub(/^\.\//, "", via)
        if (via !~ /^(lib|gesta\/fontes)\/[^\/]*\.c$/) { via = "?" }
        n[via]++
    }
    END { for (v in n) printf "%s\t%d\n", v, n[v] }
' "$ERRORES" | sort > "$SCRATCH/fractae.tsv"

if grep -q '^?' "$SCRATCH/fractae.tsv"; then
    echo "porta_windows: errores sine fonte agnito (vide $ERRORES):" >&2
    grep -vE '\(compiling source file |^(lib|gesta/fontes)/[^/]*\.c\(' "$ERRORES" | head -3 >&2
    exit 2
fi

totalis=0
mundae=0
: > "$SUMMA"
for f in lib/*.c gesta/fontes/*.c; do
    totalis=$((totalis+1))
    ner=$(awk -F'\t' -v v="$f" '$1==v {print $2}' "$SCRATCH/fractae.tsv")
    if [ -z "$ner" ]; then
        printf '%s\t0\t0\n' "$f" >> "$SUMMA"
        mundae=$((mundae+1))
    else
        printf '%s\t1\t%s\n' "$f" "$ner" >> "$SUMMA"
    fi
done

# causa brevis fracturae: caput absens nominatum, aliter codex primus
causa_fracturae () {  # $1 = via
    local linea
    linea=$(grep -F -m1 "$1" "$ERRORES")
    case "$linea" in
        *"Cannot open include file"*)
            echo "caput abest: $(echo "$linea" | sed "s/.*include file: '\([^']*\)'.*/\1/")" ;;
        *vendor/bearssl_amalgama.h*)
            echo "bearssl_amalgama.h: limen inline (regenerandum)" ;;
        *)  echo "$linea" | sed 's/.*error \([A-Z]*[0-9]*\): \(.*\)/\1 \2/' \
                | sed 's/ (compiling source file.*//' | cut -c1-70 ;;
    esac
}

if [ "$PINNAS_SCRIBERE" = "1" ]; then
    grep '^#' "$PINNAE"
    while IFS=$'\t' read -r via exitus errores; do
        [ "$exitus" = "0" ] && continue
        printf '%s\t%s\n' "$via" "$(causa_fracturae "$via")"
    done < "$SUMMA"
    exit 0
fi

novae=0
vanae=0
while IFS=$'\t' read -r via exitus errores; do
    [ "$exitus" = "0" ] && continue
    if ! grep -q "^$via	" "$PINNAE"; then
        echo "PORTA (msvc): FRACTURA NOVA $via ($errores errores):" >&2
        grep -F -m3 "$via" "$ERRORES" | cut -c1-200 >&2
        novae=$((novae+1))
    fi
done < "$SUMMA"

while IFS=$'\t' read -r via causa; do
    case "$via" in \#*|'') continue ;; esac
    exitus=$(awk -F'\t' -v v="$via" '$1==v {print $2}' "$SUMMA")
    if [ "$exitus" = "0" ]; then
        echo "porta (msvc): pinna VANA $via (iam munda - remove causam: $causa)" >&2
        vanae=$((vanae+1))
    fi
done < <(tr -d '\r' < "$PINNAE")

echo "porta (msvc): $mundae/$totalis mundae - novae $novae, pinnae vanae $vanae ($(head -1 "$SCRATCH/versiones.txt" 2>/dev/null | tr -d '\r' | cut -c1-70))"
if [ "$novae" -gt 0 ]; then
    echo "PORTA WINDOWS: FRACTA" >&2
    exit 1
fi
echo "PORTA WINDOWS: TENET"
exit 0
