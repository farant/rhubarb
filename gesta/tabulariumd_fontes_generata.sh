# tabulariumd_fontes_generata.sh - GENERATUM AB AEDILE - NE MANU EDITES
# regeneratio: ./tools/fontes_generare.sh gesta/tabulariumd_fontes_generata.sh gesta/instrumenta/tabulariumd_principale.c gesta/fontes/gesta.c gesta/fontes/tabularium.c
declare -a RADIX_FONTES=(
    "chorda"
    "chorda_aedificator"
    "fasti"
    "filum"
    "fortuita"
    "friatio"
    "internamentum"
    "iter_directoria"
    "json"
    "lectiones"
    "moneta"
    "numerus_romanus"
    "paginatio"
    "piscina"
    "scrinium"
    "sigillum"
    "similitudo"
    "tabellarius"
    "tabula_dispersa"
    "utf8"
    "via"
    "vigilia"
    "xar"
)
case "${FONTES_HOSPES:-$(uname -s)}" in
    macos|Darwin)
        RADIX_FONTES+=(
            "fenestra_tempus_macos"
            "memoria_processus_macos"
            "processus_posix"
            "tcp_posix"
        ) ;;
    linux|Linux)
        RADIX_FONTES+=(
            "fenestra_tempus_posix"
            "memoria_processus_posix"
            "processus_posix"
            "tcp_posix"
        ) ;;
    windows|MINGW*|MSYS*|CYGWIN*)
        RADIX_FONTES+=(
            "fenestra_tempus_windows"
            "memoria_processus_windows"
            "processus_windows"
            "tcp_windows"
        ) ;;
esac
