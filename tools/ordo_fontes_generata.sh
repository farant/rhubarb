# ordo_fontes_generata.sh - GENERATUM AB AEDILE - NE MANU EDITES
# regeneratio: ./tools/fontes_generare.sh tools/ordo_fontes_generata.sh tools/ordo.c
declare -a RADIX_FONTES=(
    "chorda"
    "chorda_aedificator"
    "filum"
    "iter_directoria"
    "lectiones"
    "ordo_cursuum"
    "piscina"
    "via"
)
case "${FONTES_HOSPES:-$(uname -s)}" in
    macos|Darwin)
        RADIX_FONTES+=(
            "fenestra_tempus_macos"
            "ordo_hospes_posix"
        ) ;;
    linux|Linux)
        RADIX_FONTES+=(
            "fenestra_tempus_posix"
            "ordo_hospes_posix"
        ) ;;
    windows|MINGW*|MSYS*|CYGWIN*)
        RADIX_FONTES+=(
            "fenestra_tempus_windows"
            "ordo_hospes_windows"
        ) ;;
esac
