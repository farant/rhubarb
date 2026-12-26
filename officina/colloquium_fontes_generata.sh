# colloquium_fontes_generata.sh - GENERATUM AB AEDILE - NE MANU EDITES
# regeneratio: ./tools/fontes_generare.sh officina/colloquium_fontes_generata.sh officina/instrumenta/principalia/colloquium.c officina/fontes/officina_conexio.c officina/fontes/officina_demissio.c officina/fontes/officina_indicium.c officina/fontes/officina_machinula.c officina/fontes/officina_effugium.c officina/fontes/officina_dorsum.c officina/fontes/officina_medulla_fluxus.c officina/fontes/officina_medulla.c officina/fontes/officina_medulla_textus.c officina/fontes/officina_regio.c officina/instrumenta/sessio.c officina/instrumenta/bibliothecae.c
declare -a RADIX_FONTES=(
    "aedilis"
    "aedilis_silva"
    "chorda"
    "chorda_aedificator"
    "codificator_a64"
    "filum"
    "friatio"
    "internamentum"
    "iter_directoria"
    "lectiones"
    "piscina"
    "selectio"
    "sigillum"
    "stml"
    "tabula_dispersa"
    "thesaurus"
    "via"
    "xar"
)
case "${FONTES_HOSPES:-$(uname -s)}" in
    macos|Darwin)
        RADIX_FONTES+=(
            "memoria_exsecutabilis_macos"
        ) ;;
    linux|Linux)
        RADIX_FONTES+=(
            "memoria_exsecutabilis_posix"
        ) ;;
    windows|MINGW*|MSYS*|CYGWIN*)
        RADIX_FONTES+=(
            "memoria_exsecutabilis_windows"
        ) ;;
esac
