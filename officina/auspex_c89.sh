#!/bin/bash

# officina/auspex_c89.sh - certificatio capitis C89 pro hospite
# (officina M6 II.2; exemplar auspex_posix.sh: compilator hospitis
# consentit aut dissentit)
#
# Duae TU eandem TABULAM assertionum compilant:
#   TU verum:    capita VERA hospitis (<stddef.h>, <stdio.h>, ...)
#   TU nostrum:  silva/fontes/systema_c89.h pro hospite COMPOSITUM
#                (./officina/lexicon.sh -c89: textus communis +
#                supplementum systema_c89_<hospes>.h)
# Ambae virides => typi et valores nostri = typi et valores hospitis.
#
# TABULA PRO HOSPITE: macos (clang), linux (gcc, et clang si adest),
# windows (cl; ambitus per tools/windows/ambitus.sh). In Windows haec
# porta domus NON est (decretum D6): per ssh curritur.
#
# NON certificata: ordinatio jmp_buf (in Windows vera XVI, nostra
# VIII - C89 eam petere nequit); magnitudo struct tm et struct lconv
# (nostrae campos normae solos ferunt - offsets eorum certificantur);
# FILE (opaca); MB_CUR_MAX, HUGE_VAL.
#
# Usus (ex radice repositorii):
#   ./officina/auspex_c89.sh                  # hospes nativus
#   ./officina/auspex_c89.sh -textus <via>    # textus compositus datus
#                                             # (planta; aut hospes ubi
#                                             # lexicon strui nequit)
# Exitus: 0 certificatum, 1 dissensus, 2 nihil cursum.

set -u
OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
cd "$RADIX_DIR" || exit 2

GEN_DIR="$OFF_DIR/build/auspex_c89"
mkdir -p "$GEN_DIR"

TEXTUS=""
if [ "${1:-}" = "-textus" ] && [ -n "${2:-}" ]; then
    TEXTUS="$2"
elif [ $# -gt 0 ]; then
    echo "usus: auspex_c89.sh [-textus <via>]" >&2
    exit 2
fi

# HOSPES: macos | linux | windows (tools/hospes.sh, una sedes)
source "$RADIX_DIR/tools/hospes.sh"

# TABULAE - fons veritatis assertionum, in machinis veris mensae
# (clang Darwin arm64, gcc Ubuntu x86-64, cl 19.52 Windows x64).
#   T|typus|magnitudo|signatus (1, 0, aut - si non integer)
#   M|macrum|valor
#   O|structura|campus|offset
TABULA_COMMUNIS="\
T|sig_atomic_t|4|1
T|div_t|8|-
M|EDOM|33
M|ERANGE|34
M|CHAR_BIT|8
M|SCHAR_MIN|(-128)
M|SCHAR_MAX|127
M|UCHAR_MAX|255
M|CHAR_MIN|(-128)
M|CHAR_MAX|127
M|SHRT_MIN|(-32768)
M|SHRT_MAX|32767
M|USHRT_MAX|65535
M|INT_MIN|(-2147483647 - 1)
M|INT_MAX|2147483647
M|UINT_MAX|4294967295U
M|EOF|(-1)
M|SEEK_SET|0
M|SEEK_CUR|1
M|SEEK_END|2
M|_IOFBF|0
M|EXIT_SUCCESS|0
M|EXIT_FAILURE|1
M|SIGFPE|8
M|SIGILL|4
M|SIGINT|2
M|SIGSEGV|11
M|SIGTERM|15
O|tm|tm_sec|0
O|tm|tm_min|4
O|tm|tm_hour|8
O|tm|tm_mday|12
O|tm|tm_mon|16
O|tm|tm_year|20
O|tm|tm_wday|24
O|tm|tm_yday|28
O|tm|tm_isdst|32
O|lconv|decimal_point|0
O|lconv|thousands_sep|8
O|lconv|grouping|16
O|lconv|int_curr_symbol|24
O|lconv|currency_symbol|32
O|lconv|mon_decimal_point|40
O|lconv|mon_thousands_sep|48
O|lconv|mon_grouping|56
O|lconv|positive_sign|64
O|lconv|negative_sign|72
O|lconv|int_frac_digits|80
O|lconv|frac_digits|81
O|lconv|p_cs_precedes|82
O|lconv|p_sep_by_space|83
O|lconv|n_cs_precedes|84
O|lconv|n_sep_by_space|85
O|lconv|p_sign_posn|86
O|lconv|n_sign_posn|87"

TABULA_LP64="\
T|size_t|8|0
T|ptrdiff_t|8|1
T|wchar_t|4|1
T|time_t|8|1
T|ldiv_t|16|-
M|LONG_MIN|(-9223372036854775807L - 1L)
M|LONG_MAX|9223372036854775807L
M|ULONG_MAX|18446744073709551615UL
M|_IOLBF|1
M|_IONBF|2
M|RAND_MAX|2147483647
M|CLOCKS_PER_SEC|1000000
M|SIGABRT|6"

TABULA_macos="$TABULA_COMMUNIS
$TABULA_LP64
T|clock_t|8|0
T|fpos_t|8|1
T|jmp_buf|192|-
M|BUFSIZ|1024
M|FILENAME_MAX|1024
M|FOPEN_MAX|20
M|L_tmpnam|1024
M|TMP_MAX|308915776
M|LC_ALL|0
M|LC_COLLATE|1
M|LC_CTYPE|2
M|LC_MONETARY|3
M|LC_NUMERIC|4
M|LC_TIME|5"

TABULA_linux="$TABULA_COMMUNIS
$TABULA_LP64
T|clock_t|8|1
T|fpos_t|16|-
T|jmp_buf|200|-
M|BUFSIZ|8192
M|FILENAME_MAX|4096
M|FOPEN_MAX|16
M|L_tmpnam|20
M|TMP_MAX|238328
M|LC_ALL|6
M|LC_COLLATE|3
M|LC_CTYPE|0
M|LC_MONETARY|4
M|LC_NUMERIC|1
M|LC_TIME|2"

TABULA_windows="$TABULA_COMMUNIS
T|size_t|8|0
T|ptrdiff_t|8|1
T|wchar_t|2|0
T|time_t|8|1
T|ldiv_t|8|-
T|clock_t|4|1
T|fpos_t|8|1
T|jmp_buf|256|-
M|LONG_MIN|(-2147483647L - 1L)
M|LONG_MAX|2147483647L
M|ULONG_MAX|4294967295UL
M|_IOLBF|64
M|_IONBF|4
M|RAND_MAX|32767
M|CLOCKS_PER_SEC|1000
M|SIGABRT|22
M|BUFSIZ|512
M|FILENAME_MAX|260
M|FOPEN_MAX|20
M|L_tmpnam|260
M|TMP_MAX|2147483647
M|LC_ALL|0
M|LC_COLLATE|1
M|LC_CTYPE|2
M|LC_MONETARY|3
M|LC_NUMERIC|4
M|LC_TIME|5"

case "$HOSPES" in
    macos)   TABULA="$TABULA_macos" ;;
    linux)   TABULA="$TABULA_linux" ;;
    windows) TABULA="$TABULA_windows" ;;
    *) echo "auspex_c89: hospiti $HOSPES tabula nulla" >&2; exit 2 ;;
esac

# assertio statica: acies magnitudinis negativae = error compilationis
emittere_asserta () {
    local n=0
    local genus a b c
    while IFS='|' read -r genus a b c; do
        [ -n "$genus" ] || continue
        n=$((n + 1))
        case "$genus" in
            T)
                echo "typedef char assertum_${n}_magnitudo_${a}[(sizeof(${a}) == ${b}) ? 1 : -1];"
                if [ "$c" != "-" ]; then
                    echo "typedef char assertum_${n}_signum_${a}[((((${a})-1) < ((${a})0)) == ${c}) ? 1 : -1];"
                fi
                ;;
            M)
                echo "typedef char assertum_${n}_valor_${a}[((${a}) == (${b})) ? 1 : -1];"
                ;;
            O)
                echo "typedef char assertum_${n}_offset_${a}_${b}[(((char*)&(((struct ${a}*)0)->${b})) - (char*)0 == ${c}) ? 1 : -1];"
                ;;
        esac
    done <<< "$TABULA"
}

# TU verum
{
    for caput in stddef.h stdio.h stdlib.h limits.h errno.h time.h \
                 setjmp.h signal.h locale.h; do
        echo "#include <$caput>"
    done
    emittere_asserta
} > "$GEN_DIR/verum.c"

# TU nostrum: textus compositus
if [ -z "$TEXTUS" ]; then
    TEXTUS="$GEN_DIR/systema_c89_compositum.h"
    if ! "$OFF_DIR/lexicon.sh" -c89 > "$TEXTUS" 2> "$GEN_DIR/lexicon.error"; then
        echo "auspex_c89: textus compositus strui nequit (aut -textus <via> da):"
        head -5 "$GEN_DIR/lexicon.error"
        exit 2
    fi
fi
[ -s "$TEXTUS" ] || { echo "auspex_c89: textus vacuus aut absens: $TEXTUS" >&2; exit 2; }
{
    cat "$TEXTUS"
    echo
    emittere_asserta
} > "$GEN_DIR/nostrum.c"

# compilatores hospitis. Compilator ORACULUM est hic: vexilla
# EXPERIMENTI sunt, non aedificationis domus.
declare -a COMPILATORES
case "$HOSPES" in
    macos) COMPILATORES=(clang) ;;
    linux)
        COMPILATORES=(gcc)
        command -v clang > /dev/null 2>&1 && COMPILATORES=(clang gcc)
        ;;
    windows)
        COMPILATORES=(cl)
        source "$RADIX_DIR/tools/windows/ambitus.sh"
        msvc_ambitum_capere "$GEN_DIR/ambitus.txt" || exit 2
        ;;
esac

compilare () {
    local compilator="$1" tu="$2"
    if [ "$compilator" = cl ]; then
        # lineae: vexilla cum '-' (Git Bash '/Zs' in viam mutat)
        ( cd "$GEN_DIR" && cl -nologo -TC -Zs -W3 -wd4117 "$tu.c" ) \
            > "$GEN_DIR/$tu.error" 2>&1
        ! grep -a -q -E "error C[0-9]+" "$GEN_DIR/$tu.error"
    else
        "$compilator" -x c -fsyntax-only -w "$GEN_DIR/$tu.c" \
            2> "$GEN_DIR/$tu.error"
    fi
}

BENE=1
for compilator in "${COMPILATORES[@]}"; do
    for tu in verum nostrum; do
        if compilare "$compilator" "$tu"; then
            echo "auspex_c89: TU $tu ($compilator) CONSENTIT"
        else
            echo "auspex_c89: TU $tu ($compilator) DISSENTIT:"
            grep -a -E "error|assertum" "$GEN_DIR/$tu.error" | head -12
            BENE=0
        fi
    done
done

NUMERUS=$(printf '%s\n' "$TABULA" | grep -c '|')
if [ $BENE -eq 1 ]; then
    echo "auspex_c89: CAPUT C89 CERTIFICATUM ($HOSPES; ${COMPILATORES[*]}; $NUMERUS lineae tabulae)"
    exit 0
fi
echo "auspex_c89: DISSENSUS ($HOSPES)"
exit 1
