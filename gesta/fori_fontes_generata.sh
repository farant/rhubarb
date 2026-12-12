# fori_fontes_generata.sh - GENERATUM AB AEDILE - NE MANU EDITES
# regeneratio: ./tools/fontes_generare.sh gesta/fori_fontes_generata.sh gesta/instrumenta/fori_principale.c
declare -a RADIX_FONTES=(
    "chorda"
    "chorda_aedificator"
    "friatio"
    "internamentum"
    "json"
    "piscina"
    "tabellarius"
    "tabula_dispersa"
    "utf8"
    "xar"
)
case "${FONTES_HOSPES:-$(uname -s)}" in
    macos|Darwin)
        RADIX_FONTES+=(
            "tcp_posix"
        ) ;;
    linux|Linux)
        RADIX_FONTES+=(
            "tcp_posix"
        ) ;;
    windows|MINGW*|MSYS*|CYGWIN*)
        RADIX_FONTES+=(
            "tcp_windows"
        ) ;;
esac
