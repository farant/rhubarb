# identitates_fontes_generata.sh - GENERATUM AB AEDILE - NE MANU EDITES
# regeneratio: ./tools/silva_fontes_generare.sh
# principalia: silva/instrumenta/principalia/identitates.c
declare -a RADIX_FONTES=(
    "chorda"
    "chorda_aedificator"
    "excerptum"
    "fasti"
    "filum"
    "fortuita"
    "friatio"
    "internamentum"
    "iter_directoria"
    "lectiones"
    "moneta"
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
            "fenestra_tempus_macos"
        ) ;;
    linux|Linux)
        RADIX_FONTES+=(
            "fenestra_tempus_posix"
        ) ;;
    windows|MINGW*|MSYS*|CYGWIN*)
        RADIX_FONTES+=(
            "fenestra_tempus_windows"
        ) ;;
esac
