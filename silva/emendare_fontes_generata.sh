# emendare_fontes_generata.sh - GENERATUM AB AEDILE - NE MANU EDITES
# regeneratio: ./tools/silva_fontes_generare.sh
# principalia: silva/instrumenta/principalia/emendare.c silva/instrumenta/silva_iudicium.c
declare -a RADIX_FONTES=(
    "chorda"
    "chorda_aedificator"
    "excerptum"
    "filum"
    "friatio"
    "internamentum"
    "iter_directoria"
    "lectiones"
    "piscina"
    "runae"
    "runae_tabulae"
    "selectio"
    "stml"
    "stml_macros"
    "tabula_dispersa"
    "tabula_monstratorum"
    "utf8"
    "via"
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
            "memoria_processus_posix"
            "processus_posix"
        ) ;;
    windows|MINGW*|MSYS*|CYGWIN*)
        RADIX_FONTES+=(
            "memoria_processus_windows"
            "processus_windows"
        ) ;;
esac
