# interpretare_fontes_generata.sh - GENERATUM AB AEDILE - NE MANU EDITES
# regeneratio: ./tools/fontes_generare.sh officina/interpretare_fontes_generata.sh officina/instrumenta/principalia/interpretare.c officina/fontes/officina_conexio.c officina/fontes/officina_demissio.c officina/fontes/officina_indicium.c officina/fontes/officina_machinula.c officina/fontes/officina_effugium.c officina/fontes/officina_dorsum.c officina/fontes/officina_medulla_fluxus.c officina/fontes/officina_medulla.c officina/fontes/officina_medulla_textus.c officina/fontes/officina_regio.c officina/instrumenta/bibliothecae.c officina/instrumenta/proles_custodita.c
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
            "memoria_processus_macos"
            "processus_posix"
        ) ;;
    linux|Linux)
        RADIX_FONTES+=(
            "memoria_exsecutabilis_posix"
            "memoria_processus_posix"
            "processus_posix"
        ) ;;
    windows|MINGW*|MSYS*|CYGWIN*)
        RADIX_FONTES+=(
            "memoria_exsecutabilis_windows"
            "memoria_processus_windows"
            "processus_windows"
        ) ;;
esac
