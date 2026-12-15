# legatus_fontes_generata.sh - GENERATUM AB AEDILE - NE MANU EDITES
# regeneratio: ./tools/fontes_generare.sh officina/legatus_fontes_generata.sh officina/instrumenta/principalia/legatus.c officina/instrumenta/praeparator.c officina/instrumenta/compendium.c officina/instrumenta/legatus.c silva/instrumenta/nexus_ordines.c silva/instrumenta/silva_lexicon.c
declare -a RADIX_FONTES=(
    "chorda"
    "chorda_aedificator"
    "fasti"
    "friatio"
    "internamentum"
    "iter_directoria"
    "json"
    "lectiones"
    "piscina"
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
            "memoria_processus_macos"
            "processus_posix"
        ) ;;
    linux|Linux)
        RADIX_FONTES+=(
            "filum"
            "memoria_processus_posix"
            "processus_posix"
        ) ;;
    windows|MINGW*|MSYS*|CYGWIN*)
        RADIX_FONTES+=(
            "memoria_processus_windows"
            "processus_windows"
        ) ;;
esac
