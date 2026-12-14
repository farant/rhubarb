# gesta/fontes_generata.sh - GENERATUM AB AEDILE - NE MANU EDITES
# regeneratio: ./gesta/fontes_generare.sh
# fons veritatis: clausurae probationum gestarum (bin/aedilis --enumerare)
declare -a RADIX_FONTES=(
    "chorda"
    "chorda_aedificator"
    "credo"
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
