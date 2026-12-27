#!/bin/bash

# tools/silex_struere.sh - bin/silex aedificare
#
# Cur non compile_tools.sh: silex capsulam frontis fert
# (tools/silex_assets/capsula_silex_frons.c) quam ille nesciret.
# Obiecta bibliothecarum e build/ (suite ea servat recentia);
# si build/ vacuum, suite prima currenda.
#
# Usus: ./tools/silex_struere.sh

set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR/.."

# vexilla: tools/vexilla.sh (una sedes; LVII copiae olim, 2026-09-02)
source "$SCRIPT_DIR/vexilla.sh"
declare -a GCC_FLAGS=("${VEXILLA_C89[@]}")

if [ -z "$(ls -A build/*.o 2>/dev/null)" ]; then
    echo "silex_struere: build/ vacuum - suite prima curre" \
        "(./compile_tests.sh)" >&2
    exit 1
fi

# mensa.js glomerandum si fontes recentiores (ordo = ordo oneris:
# thema ante scidam, scida ante scidulam quae eam extendit)
MENSA_FONTES=(
    lib/mensa_assets/fontes/logica.js
    lib/mensa_assets/fontes/thema.js
    lib/mensa_assets/fontes/scida.js
    lib/mensa_assets/fontes/scidula.js
    lib/mensa_assets/fontes/theca.js
    lib/mensa_assets/fontes/imago.js
    lib/mensa_assets/fontes/orbis.js
    lib/mensa_assets/fontes/planum.js
    lib/mensa_assets/fontes/persistentia.js
)
MENSA_EXITUS=tools/silex_assets/mensa.js
for fons in "${MENSA_FONTES[@]}"; do
    if [ ! -f "$MENSA_EXITUS" ] || ! [ "$MENSA_EXITUS" -nt "$fons" ]; then
        ./tools/glomerare.sh "$MENSA_EXITUS" "${MENSA_FONTES[@]}" \
            || exit 1
        break
    fi
done

# capsula frontis regeneranda si assetum quodvis recentior
if ! [ tools/silex_assets/capsula_silex_frons.c -nt \
       tools/silex_assets/index.html ] || \
   ! [ tools/silex_assets/capsula_silex_frons.c -nt \
       tools/silex_assets/repositorium.js ] || \
   ! [ tools/silex_assets/capsula_silex_frons.c -nt \
       "$MENSA_EXITUS" ]; then
    echo "  [capsula] silex_frons (assetum recentior)"
    if [ ! -x bin/capsula_generare ]; then
        ./compile_tools.sh capsula_generare >/dev/null || exit 1
    fi
    ./bin/capsula_generare tools/silex_assets/silex.toml || exit 1
fi

# corpus bibliothecarum: capsula infixa - bloccus COMMUNIS cum
# tools/briar_struere.sh (tools/corpus_infixum.sh)
# capsulae: actiones fabricae suae (1b T6) - sub executore
# (FABRICA_AGIT) hoc scriptum SOLUM nectit (sanare eas ante ordinat);
# manu vocatum eas, si recentiores fontes, regenerat
if [ -z "${FABRICA_AGIT:-}" ]; then
    source "$SCRIPT_DIR/corpus_infixum.sh"
    corpus_infixum_regenerare || exit 1
fi

# obiecta silvae (machina differentiae unitatum --unitates) -
# lacus idem quo differre.sh (silva/build), vexillae eaedem
# (fontes silvae -Wno-overlength-strings poscunt)
declare -a SILVA_FLAGS=("${GCC_FLAGS[@]}" "-Wno-overlength-strings")
declare -a SILVA_INCLUDA=("-Iinclude" "-Isilva/fontes"
    "-Isilva/instrumenta" "-Imateria/fontes")
mkdir -p silva/build
silva_recentior () {
    find include silva/fontes silva/instrumenta materia/fontes -name '*.h' \
        -newer "$1" 2>/dev/null | head -1
}
silva_obiecta=""
for src in silva/fontes/*.c; do
    base="${src##*/}"; base="${base%.c}"
    obj="silva/build/fons_$base.o"
    if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || \
       [ -n "$(silva_recentior "$obj")" ]; then
        echo "  [silva] $base.c"
        clang "${SILVA_FLAGS[@]}" "${SILVA_INCLUDA[@]}" -c "$src" \
            -o "$obj" || exit 1
    fi
    silva_obiecta="$silva_obiecta $obj"
done
for base in silva_unitates silva_differre; do
    src="silva/instrumenta/$base.c"
    obj="silva/build/instr_$base.o"
    if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || \
       [ -n "$(silva_recentior "$obj")" ]; then
        echo "  [instr] $base.c"
        clang "${SILVA_FLAGS[@]}" "${SILVA_INCLUDA[@]}" -c "$src" \
            -o "$obj" || exit 1
    fi
    silva_obiecta="$silva_obiecta $obj"
done

# substratum materiae (phasis V T6a: silva materiam nectit)
source "silva/materia_substratum.sh"
materia_substratum_struere "silva/build" "${SILVA_FLAGS[@]}" || exit 1
silva_obiecta="$silva_obiecta $MATERIA_OBIECTA"

# obiecta bibliothecarum: build/*.o SINE obiectis probationum
# (probatio_*.o - reliquiae cursoris radicis ante 2026-09-04, cum
# obiecta probationum in build/ cadebant; unum eorum symbolum capsulae
# speculi poscit quod sola probatio nectit - globus nudus nexum frangit)
bibliothecae_obiecta=""
for o in build/*.o; do
    case "$(basename "$o")" in probatio_*) continue ;; esac
    # obiectum quod supra ipsi struimus (materia in silva/build) non
    # iterum nectendum: ab 74642c4f (toml Q12, 2026-09-28) cursor
    # radicis materia_*.o in build/ quoque ponit -> symbola duplicata,
    # nexus silicis FRACTUS usque ad T7 fabricae (ubi inventum)
    case " $silva_obiecta " in *"/$(basename "$o") "*) continue ;; esac
    bibliothecae_obiecta="$bibliothecae_obiecta $o"
done

mkdir -p bin
# provenientia (fabrica T7); lib/provenientia.o venit per build/*.o
PROV_OBJ="$(./tools/provenientia_obiectum.sh silex bin/silex tools/silex.c)" || exit 1
echo "  [silex] tools/silex.c + capsula_silex_frons.c + corpus"
clang "${GCC_FLAGS[@]}" -Iinclude -Isilva/fontes \
    -Isilva/instrumenta \
    tools/silex.c tools/silex_assets/capsula_silex_frons.c "$PROV_OBJ" \
    build/capsula_corpus_silicis.c \
    $bibliothecae_obiecta \
    $silva_obiecta \
    -framework Cocoa -framework Security -framework WebKit -framework IOKit \
    -framework Metal -framework QuartzCore \
    -framework AudioToolbox -framework CoreAudio \
    -framework GameController \
    -o bin/silex || exit 1
echo "aedificatum: bin/silex"

# institutio: exemplum in ~/.bin (in PATH) - proiecta silicetum
# silicem sine via fabricae vocant; rm ante cp (macOS binarium
# superscriptum SIGKILL dat - inodus recens obligatorius)
# institutio in ~/.bin: actio fabricae sua ('institutio_silex', 1b T5) -
# sub executore (FABRICA_AGIT) hoc scriptum SOLUM nectit; manu vocatum
# etiam instituit - in main solo (arbor secundaria: omissum, -si-licet)
if [ -z "${FABRICA_AGIT:-}" ]; then
    ./tools/instituere.sh -si-licet bin/silex || exit 1
fi
