#!/bin/bash

# officina/cursor_windows.sh - 'cursor' in Windows nativo (officina M6
# II.7a, decretum D5; cursus plenus: M6 2b.5): suita quaeque ut PROLES
# interpretis currit, termino a parente tento (interpretare -cursus),
# clausura sua sola onerata. officina/cursor.sh huc in Windows transit;
# cursor.c POSIX immutatus manet.
#
# Usus:
#   ./officina/cursor.sh [-mora n] [-index via]
#       CURSUS PLENUS: omnis probationes/probatio_*.c (aut viae
#       indicis, una per lineam), OCTO simul, tum tabula
#       (tabula_cursus.sh: classes, causae primae). -mora: secundae
#       per suitam (ordinarie 60). Suitae quas terminus secat TEMPUS
#       nominantur; eas solas cum termino longiore currere:
#         awk -F'\t' '$2=="TEMPUS" {print "probationes/" $1 ".c"}' \
#             officina/build/cursus_windows/tabula.txt > tardae.txt
#         ./officina/cursor.sh -mora 300 -index tardae.txt -opus <dir>
#   ./officina/cursor.sh -transitus [-index via]
#       INDEX TRANSITUS: suitae indicis (ordinarie
#       officina/probationes/fixa/cursor_transitus_windows.txt)
#       currunt; quaeque PRAETERIIT cum effusione = nativa (PAR), aut
#       REGRESSA nominatur. Exitus 1 si qua regressa. Manu currit, non
#       est porta domus. Effusiones nativae ex -captare: post arborem
#       mutatam prius iterandae.
#   ./officina/cursor.sh -captare [-mora n]
#       effusiones NATIVAS capere (stdout solum, credo sine custode ut
#       sub interprete) ex programmatis quae tools/windows/
#       probationes.sh reliquit; quodque BIS currit (differunt =
#       NONDETERMINISTA), -mora secundae per cursum (ordinarie 120).
#       Suitas summae portae solas tangit: post arborem mutatam porta
#       tota et -captare iterum currendae sunt, aliter collatio cum
#       nativa sene fit.
#   ./officina/cursor.sh [-mora n] -plagula <via> [-plagula <via>...]
#       programmata nominata, versus interpretis nudi
#
# Directoria (optiones -opus, -nativa, -porta ea mutant):
#   officina/build/cursus_windows/        index, int/, tabula, causae
#   officina/build/transitus_windows/     idem, sub -transitus
#   officina/build/nativa_windows/        <suita>.stdout, <suita>.status
#   build/porta_windows/probationes/      summa.txt, exe/
#
# Exitus: 0 cursus peractus (suitae rubrae licent: MENSURA est, non
#         porta - decretum D6) | 1 sub -transitus: suita regressa |
#         2 apparatus aut optio non sustenta.
#         -plagula: exitus interpretis.
#
# Extra Windows cursus plenus per officina/build/interpretare currit
# (probatio_officina_tabula_cursus; tabula Mac et Linux collationis
# causa).

set -u
OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
cd "$RADIX_DIR" || exit 2

OPERARII=8
MORA=""
CAPTARE=0
TRANSITUS=0
INDEX=""
OPUS=""
NATIVA="officina/build/nativa_windows"
PORTA="build/porta_windows/probationes"
declare -a PLAGULAE=()
while [ $# -gt 0 ]; do
    case "$1" in
        -captare) CAPTARE=1; shift; continue ;;
        -transitus) TRANSITUS=1; shift; continue ;;
        -plagula|-mora|-index|-opus|-nativa|-porta) ;;
        *)
            echo "cursor: in Windows optio non sustinetur: $1" >&2
            echo "  (cursus plenus sine optionibus; -transitus, -captare," >&2
            echo "  -plagula <via>, -mora <n>, -index <via>)" >&2
            exit 2 ;;
    esac
    # '-porta' sine directorio est porta POSIX cursoris: hic nulla
    if [ -z "${2:-}" ]; then
        case "$1" in
            -mora)  echo "cursor: -mora numerum poscit" >&2 ;;
            -porta) echo "cursor: in Windows porta nulla est" \
                         "(-porta <dir> = porta nativa capturae)" >&2 ;;
            *)      echo "cursor: $1 viam poscit" >&2 ;;
        esac
        exit 2
    fi
    case "$1" in
        -plagula) PLAGULAE+=("$2") ;;
        -mora)    MORA="$2" ;;
        -index)   INDEX="$2" ;;
        -opus)    OPUS="$2" ;;
        -nativa)  NATIVA="$2" ;;
        -porta)   PORTA="$2" ;;
    esac
    shift 2
done
case "$MORA" in
    *[!0-9]*) echo "cursor: -mora numerum poscit" >&2; exit 2 ;;
esac

# ---- -captare: effusiones nativae ------------------------------------

# terminus: timeout (Git Bash, Linux); ubi deest, alarm perl
sub_termino () {   # <secundae> <mandatum...>; terminus excessus = 124
    if command -v timeout > /dev/null 2>&1; then
        timeout "$@"
    else
        perl -e 'alarm shift; exec @ARGV or exit 127' "$@"
        local codex=$?
        [ "$codex" -eq 142 ] && codex=124   # SIGALRM
        return "$codex"
    fi
}

captare_unam () {   # <suita>
    local t="${1:?}" codex cursus
    local basis="${NATIVA:?}/$t" exe="$PORTA/exe/$1/$1.exe"
    for cursus in 1 2; do
        # somnus: semina time(NULL) in secundo eodem laterent
        [ "$cursus" -eq 2 ] && sleep 1
        CREDO_ISOLATIO=intra sub_termino "$MORA" "$exe" \
            > "$basis.$cursus" 2> /dev/null < /dev/null
        codex=$?
        [ "$codex" -eq 0 ] || break
    done
    if [ "$codex" -eq 124 ]; then
        echo "TEMPUS" > "$basis.status"
    elif [ "$codex" -ne 0 ]; then
        echo "FRACTA $codex" > "$basis.status"
    elif cmp -s "$basis.1" "$basis.2"; then
        cp "$basis.1" "$basis.stdout"
        echo "CAPTA" > "$basis.status"
    else
        echo "NONDETERMINISTA" > "$basis.status"
    fi
    rm -f "${NATIVA:?}/${t:?}.1" "${NATIVA:?}/${t:?}.2"
}

if [ "$CAPTARE" -eq 1 ]; then
    MORA="${MORA:-120}"
    [ -f "$PORTA/summa.txt" ] || {
        echo "cursor: $PORTA/summa.txt deest -" \
             "curre ./tools/windows/probationes.sh" >&2
        exit 2
    }
    mkdir -p "$NATIVA" || exit 2
    tr -d '\r' < "$PORTA/summa.txt" > "$NATIVA/_summa.txt"
    while read -r t status codex _; do
        rm -f "${NATIVA:?}/${t:?}.stdout" "${NATIVA:?}/${t:?}.status"
        case "$status" in
            VIRIDIS) ;;
            FRACTA)  echo "FRACTA $codex" > "$NATIVA/$t.status" ;;
            *)       echo "$status" > "$NATIVA/$t.status" ;;
        esac
    done < "$NATIVA/_summa.txt"
    export MORA NATIVA PORTA
    export -f captare_unam sub_termino
    awk '$2 == "VIRIDIS" {print $1}' "$NATIVA/_summa.txt" \
        | xargs -P "$OPERARII" -I{} bash -c 'captare_unam {}'
    while read -r t _; do
        [ -f "$NATIVA/$t.status" ] && head -1 "$NATIVA/$t.status"
    done < "$NATIVA/_summa.txt" | awk '
        { n[$1]++ }
        END {
            printf "CAPTARE: %d captae | %d nondeterministae | %d ultra terminum | %d fractae | %d non aedificatae\n",
                n["CAPTA"], n["NONDETERMINISTA"], n["TEMPUS"],
                n["FRACTA"], n["NON_AEDIFICATA"]
        }'
    exit 0
fi

# ---- interpres per hospitem ------------------------------------------
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) BIN="officina/build/windows/interpretare.exe"
                          WINDOWS=1 ;;
    *)                    BIN="officina/build/interpretare"
                          WINDOWS=0 ;;
esac

if [ "${#PLAGULAE[@]}" -gt 0 ]; then
    if [ "$WINDOWS" -eq 1 ] && [ ! -x "$BIN" ]; then
        ./officina/windows_struere.sh interpretare >&2 || exit 2
    fi
    [ -x "$BIN" ] || { echo "cursor: $BIN deest" >&2; exit 2; }
    exec "$BIN" ${MORA:+-mora "$MORA"} -cursus "${PLAGULAE[@]}"
fi

# ---- cursus plenus ---------------------------------------------------
MORA="${MORA:-60}"
if [ "$TRANSITUS" -eq 1 ]; then
    INDEX="${INDEX:-officina/probationes/fixa/cursor_transitus_windows.txt}"
    OPUS="${OPUS:-officina/build/transitus_windows}"
fi
OPUS="${OPUS:-officina/build/cursus_windows}"
if [ -n "$INDEX" ] && [ ! -f "$INDEX" ]; then
    echo "cursor: index deest: $INDEX" >&2
    exit 2
fi
mkdir -p "$OPUS/int" || exit 2
if [ -n "$INDEX" ]; then
    # titulus nudus (forma indicum transitus) = probationes/<titulus>.c
    tr -d '\r' < "$INDEX" | awk '
        $0 == "" || /^#/ { next }
        /\//             { print; next }
                         { print "probationes/" $0 ".c" }' \
        > "$OPUS/index.novus"
else
    ls probationes/probatio_*.c > "$OPUS/index.novus"
fi
mv "$OPUS/index.novus" "$OPUS/index.txt"
[ -s "$OPUS/index.txt" ] || { echo "cursor: index vacuus" >&2; exit 2; }

# interpres SEMPER struitur: exe vetus arborem aliam metiretur
if [ "$WINDOWS" -eq 1 ]; then
    ./officina/windows_struere.sh interpretare >&2 || exit 2
else
    printf 'int main(void) { return 0; }\n' > "$OPUS/nihil.c"
    ./officina/interpretare.sh -cursus "$OPUS/nihil.c" \
        > "$OPUS/interpres.txt" 2>&1 || {
        tail -5 "$OPUS/interpres.txt" >&2
        echo "cursor: interpres strui nequit" >&2
        exit 2
    }
fi

# effusiones cursus prioris: suita hoc cursu cadens veterem non ostendat
find "${OPUS:?}/int" -maxdepth 1 -type f \
    \( -name '*.out' -o -name '*.err' \) -delete
suitam_currere () {   # <via>
    local t
    t="$(basename "$1" .c)"
    "$BIN" -mora "$MORA" -cursus "$1" \
        > "$OPUS/int/$t.out" 2> "$OPUS/int/$t.err" < /dev/null
    return 0
}
export BIN MORA OPUS
export -f suitam_currere
INITIUM="$(date +%s)"
xargs -P "$OPERARII" -I{} bash -c 'suitam_currere "{}"' < "$OPUS/index.txt"
echo "cursus: $(($(date +%s) - INITIUM)) s, terminus $MORA s per suitam"
[ "$TRANSITUS" -eq 1 ] || exec ./officina/tabula_cursus.sh "$OPUS" "$NATIVA"
./officina/tabula_cursus.sh "$OPUS" "$NATIVA" > /dev/null || exit 2
awk -F'\t' '
    $2 == "PRAETERIIT" && $3 == "PAR" { s++; next }
    { r++; causa = ($2 == "PRAETERIIT") ? $3 : $5
      print "REGRESSA " $1 ": " $2 (causa == "-" ? "" : " " causa) }
    END {
        printf "TRANSITUS WINDOWS: %d sanae | %d regressae / %d\n",
            s, r, NR
        exit (r > 0 || NR == 0)
    }' "$OPUS/tabula.txt"
