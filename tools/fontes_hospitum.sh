#!/bin/bash
# fontes_hospitum.sh - indices fontium generati: pars COMMUNIS + additamenta
#   cuiusque hospitis. Ex hoc scripto generatores hauriunt (source), numquam
#   solum curritur.
#
# CUR: clausura fontium ex hospite pendet, non nominibus solis -
#   memoria_processus_posix.c filum trahit, varians macOS non; fontes .m
#   solum in macOS sunt. Index commissus qui varians unum nominat in uno
#   systemate solo recens esse potest. Hic index omnibus communia semel
#   tenet et reliqua cuiusque hospitis sub 'case'. Index sine differentiis
#   forma vetere manet, octetum pro octeto.
#
# QUIS COMPUTAT: clausurae linux et windows ex fontibus .c solis
#   derivantur, ergo in omni hospite computari possunt. Clausura macos
#   fontes .m habet, quorum capita oraculum clang cum SDK macOS dat: solum
#   in macOS computatur; alibi pars macos ex indice EXSTANTE servatur.
#   Ergo macOS omnia scribit; hospes alius partem suam verificat.
#
# Praelationes variantium ex aedilis.stml leguntur (<variantes .../>),
#   non hic iterantur.

FONTES_HOSPITES="macos linux windows"

fontes_hospes_praesens () {
    case "$(uname -s)" in
        Darwin) echo macos ;;
        MINGW*|MSYS*|CYGWIN*) echo windows ;;
        *) echo linux ;;
    esac
}

# hospes -> valor --varians ("macos,posix"); vacuum + rc 1 si deest
fontes_varians () {
    local hospes="$1" linea attributum valor
    linea="$(grep -m1 '<variantes ' aedilis.stml)" || return 1
    attributum="$hospes"
    [ "$hospes" = macos ] && attributum="praelatio"
    valor="$(printf '%s\n' "$linea" \
        | sed -n "s/.* $attributum=\"\([^\"]*\)\".*/\1/p")"
    [ -n "$valor" ] || return 1
    printf '%s\n' "$valor" | tr ' ' ','
}

# VERUM si clausura hospitis HIC computari potest
fontes_computabilis () {
    [ "$1" != macos ] || [ "$(fontes_hospes_praesens)" = macos ]
}

# index hospitis ex plagula exstante: plagula nomen_tabulae hospes
#   (forma vetus, sine 'case': index totus pro quoque hospite)
fontes_ex_plagula () {
    [ -f "$1" ] || return 1
    (
        FONTES_HOSPES="$3"
        . "$1" > /dev/null 2>&1 || exit 1
        eval 'printf "%s\n" ${'"$2"'[@]+"${'"$2"'[@]}"}'
    ) | sed '/^$/d' | LC_ALL=C sort -u
}

# tabulam scribere: nomen_tabulae directorium
#   directorium/<hospes> = index cuiusque hospitis, LC_ALL=C sort -u
fontes_tabulam_scribere () {
    local nomen="$1" dir="$2" hospes forma aliquid=0 f
    cp "$dir/macos" "$dir/commune"
    for hospes in $FONTES_HOSPITES; do
        LC_ALL=C comm -12 "$dir/commune" "$dir/$hospes" > "$dir/commune.n"
        mv "$dir/commune.n" "$dir/commune"
    done
    echo "declare -a $nomen=("
    while IFS= read -r f; do
        [ -n "$f" ] && echo "    \"$f\""
    done < "$dir/commune"
    echo ")"
    for hospes in $FONTES_HOSPITES; do
        LC_ALL=C comm -13 "$dir/commune" "$dir/$hospes" > "$dir/$hospes.add"
        [ -s "$dir/$hospes.add" ] && aliquid=1
    done
    [ "$aliquid" -eq 1 ] || return 0
    echo "case \"\${FONTES_HOSPES:-\$(uname -s)}\" in"
    for hospes in $FONTES_HOSPITES; do
        [ -s "$dir/$hospes.add" ] || continue
        case "$hospes" in
            macos)   forma="macos|Darwin" ;;
            linux)   forma="linux|Linux" ;;
            windows) forma="windows|MINGW*|MSYS*|CYGWIN*" ;;
        esac
        echo "    $forma)"
        echo "        $nomen+=("
        while IFS= read -r f; do
            echo "            \"$f\""
        done < "$dir/$hospes.add"
        echo "        ) ;;"
    done
    echo "esac"
}
