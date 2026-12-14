#!/bin/bash

# officina/amalgamare.sh - Amalgama generare et verificare (dev-time)
#
# Usage:
#   ./amalgamare.sh          # generat amalgama/officina.c + verificat
#
# MECHANISMUS ex silva/instrumenta/silva_amalgama.{h,c} (tessera
# exemplar); MANIFESTUM in officina/instrumenta/principalia/
# amalgamator.c. Verificatio: compilatio standalone severitate plena
# (excludenda = custodia zero-inusitatorum), hospes (pollutio +
# aequivalentia aurea + vectis), intersectio nm = 0 contra objecta
# rhubarb propria.

set -u

OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
SILVA_DIR="$RADIX_DIR/silva"
BUILD_DIR="$OFF_DIR/build"
AMALGAMA_DIR="$OFF_DIR/amalgama"
mkdir -p "$BUILD_DIR" "$AMALGAMA_DIR"

# vexilla: tools/vexilla.sh (una sedes; LVII copiae olim, 2026-09-02)
source "$RADIX_DIR/tools/vexilla.sh"
# hospes: $HOSPES_MATHEMATICA (-lm extra macOS, in macOS vacuum)
source "$RADIX_DIR/tools/hospes.sh"
declare -a GCC_FLAGS=("${VEXILLA_C89[@]}")
declare -a INCLUDE_FLAGS=(
    "-I$RADIX_DIR/include"
    "-I$SILVA_DIR/fontes"
    "-I$RADIX_DIR/materia/fontes"
    "-I$SILVA_DIR/instrumenta"
)

# ---- 1. dependency objects (mechanism runtime) ----
declare -a MECHANISMI_FONTES=(
    "piscina" "chorda" "chorda_aedificator" "xar" "tabula_dispersa"
    "friatio" "lectiones"
)
# capita mutata sine recompilo = corruptio ABI (classis excubitoris;
# custos tesserae aequatus - desideratum 01KY2P5X)
source "$RADIX_DIR/tools/caput_recens.sh"
caput_recens_directoria "$RADIX_DIR/include" "$SILVA_DIR/fontes" "$RADIX_DIR/materia/fontes" "$SILVA_DIR/instrumenta"

obj_files=""
for f in "${MECHANISMI_FONTES[@]}"; do
    src="$RADIX_DIR/lib/$f.c"
    obj="$BUILD_DIR/mech_$f.o"
    if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || caput_recentius "$obj"; then
        echo "  [dep] $f.c"
        clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
    fi
    obj_files="$obj_files $obj"
done
for f in "silva_token" "silva_lexema"; do
    src="$SILVA_DIR/fontes/$f.c"
    obj="$BUILD_DIR/mech_$f.o"
    if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || caput_recentius "$obj"; then
        echo "  [silva] $f.c"
        clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
    fi
    obj_files="$obj_files $obj"
done
# lexema silvae = MateriaToken + cauda C89 (phasis V T7b): lexator
# mechanismi materia_token nectere debet
src="$RADIX_DIR/materia/fontes/materia_token.c"
obj="$BUILD_DIR/mech_materia_token.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || caput_recentius "$obj"; then
    echo "  [materia] materia_token.c"
    clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi
obj_files="$obj_files $obj"
# Mechanismus COMMUNIS ex lista communi - vide tools/
# mechanismus_fontes.sh (lista ter descripta divergit semel iam et
# amalgama huius proiecti per menses confici non potuit).
# shellcheck source=/dev/null
. "$RADIX_DIR/tools/mechanismus_fontes.sh"
for m in $(mechanismus_silvae_fontes); do
    src="$RADIX_DIR/$m"
    obj="$BUILD_DIR/mech_$(basename "$m" .c).o"
    if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ] || caput_recentius "$obj"; then
        echo "  [silva] $(basename "$m") (mechanismus)"
        clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
    fi
    obj_files="$obj_files $obj"
done

# -obiecta (fabrica 1b T5): SOLA obiecta passus 1 struuntur, exitus 0.
# Actio 'obiecta_mechanismi_officina' (strategia ignota) praecondicio est
# excludendorum et amalgamationis: generator excludendorum haec obiecta
# CAECE nectit, et stala (caput mutatum) amalgamatorem corrumpunt.
if [ "${1:-}" = "-obiecta" ]; then
    exit 0
fi

# ---- 1.5 PORTA VETUSTATIS: manifesta derivationi congruere ----
# POST obiecta, ANTE amalgamationem: probatio excludendorum
# amalgamatorem NECTIT, qui obiecta calefacta petit - porta
# vere-prima in arbore frigida se ipsam frangeret (mensuratum
# 2026-08-20). Ratio plena: tools/porta_vetustatis.sh
echo "  [porta 0] vetustas manifestorum"
# AMALGAMA_COMPARARE: porta generata IV manifesta IAM iudicavit (bis
# currere ~XXX s silvae constabat) - hic omittitur
# FABRICA_AGIT (bin/fabrica sanare, 1b T5 D3/D4): porta omittitur -
# fontes_generata.h et excludenda_generata.h actiones suae sunt, ante
# hanc ordine sanatae (porta eas in loco rescribebat, aedilem
# relinkabat)
if [ "${AMALGAMA_COMPARARE:-0}" != 1 ] && [ -z "${FABRICA_SCRIPTURA:-}" ] \
    && [ -z "${FABRICA_AGIT:-}" ]; then
    "$RADIX_DIR/tools/porta_vetustatis.sh" officina "$BUILD_DIR/vetustas" || exit 1
fi

# ---- 2. build + run the amalgamator (officina manifest) ----
echo "  [officina] amalgamator.c (manifestum)"
clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" \
    "$OFF_DIR/instrumenta/principalia/amalgamator.c" $obj_files \
    $HOSPES_MATHEMATICA -o "$BUILD_DIR/amalgamator" || exit 1

# AMALGAMA_COMPARARE=1: generare in build/, conferre cum COMMISSO, exire
# ANTE verificationes (porta generata VI; generatio ~0,2 s): amalgama
# commissa == regeneratio hodierna. Olim nulla porta id videbat -
# amalgamata_probare compilat tantum, generata I caput solum confert
# (quaestio ...G73P, quater icta). Exitus 0 recens, 1 rancida, 2 fracta.
# FABRICA_SCRIPTURA (bin/fabrica iudicare -plenus, plan 1a T4):
# generatio SOLA in directorium scripturae, via eadem ac commissa
# (officina/amalgama/officina.c); nihil in arbore scribitur, nulla
# verificatio - iudex octetos confert. Exitus 0 scriptum, 2 fractum.
if [ -n "${FABRICA_SCRIPTURA:-}" ]; then
    mkdir -p "$FABRICA_SCRIPTURA/officina/amalgama" || exit 2
    "$BUILD_DIR/amalgamator" "$RADIX_DIR" \
        "$FABRICA_SCRIPTURA/officina/amalgama/officina.c" \
        > "$BUILD_DIR/scriptura_officina.log" 2>&1 || exit 2
    exit 0
fi
if [ "${AMALGAMA_COMPARARE:-0}" = 1 ]; then
    "$BUILD_DIR/amalgamator" "$RADIX_DIR" "$BUILD_DIR/comparatio_officina.c" \
        > "$BUILD_DIR/comparatio_officina.log" 2>&1 || exit 2
    if cmp -s "$BUILD_DIR/comparatio_officina.c" "$AMALGAMA_DIR/officina.c"; then
        echo "amalgama officina: recens"
        exit 0
    fi
    echo "amalgama officina: RANCIDA ($(diff "$AMALGAMA_DIR/officina.c" \
        "$BUILD_DIR/comparatio_officina.c" | grep -c '^[<>]') lineae) -" \
        "./officina/amalgamare.sh regenerat"
    exit 1
fi
"$BUILD_DIR/amalgamator" "$RADIX_DIR" "$AMALGAMA_DIR/officina.c" || exit 1

# ---- 3. VERIFICATIO: standalone compile under the FULL flag set ----
# (UNA exceptio includendi: silva/amalgama - officina a silva pendet
#  EX ARCHITECTURA; dependentia externa unica documentata)
echo "  [verificatio] amalgama/officina.c standalone (severitas plena)"
clang "${GCC_FLAGS[@]}" -I"$RADIX_DIR/silva/amalgama" \
    -c "$AMALGAMA_DIR/officina.c" -o "$BUILD_DIR/amalgama_verificatio.o" || exit 1

# ---- 3b. silva amalgam as object (hospes duplex) ----
src="$RADIX_DIR/silva/amalgama/silva.c"
obj="$BUILD_DIR/amalgama_silva.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ]; then
    echo "  [amalgama] silva.c (hospes duplex)"
    clang "${GCC_FLAGS[@]}" -c "$src" -o "$obj" || exit 1
fi

# ---- 4. VERIFICATIO: hospes (pollutio + aequivalentia + vectis) ----
echo "  [verificatio] hospes.c (pollutio + aequivalentia + demissio)"
clang "${GCC_FLAGS[@]}" -I"$AMALGAMA_DIR" -I"$RADIX_DIR/silva/amalgama" \
    "$OFF_DIR/instrumenta/principalia/hospes.c" \
    "$BUILD_DIR/amalgama_verificatio.o" \
    "$BUILD_DIR/amalgama_silva.o" $HOSPES_MATHEMATICA \
    -o "$BUILD_DIR/hospes" || exit 1
"$BUILD_DIR/hospes" || exit 1

# ---- 5. VERIFICATIO: intersectio nm (symbola communia = 0) ----
nm -gU "$BUILD_DIR/amalgama_verificatio.o" | awk '{print $3}' | sort > "$BUILD_DIR/syms_amalgama.txt"
: > "$BUILD_DIR/syms_rhubarb.txt"
for f in piscina chorda chorda_aedificator xar; do
    if [ -f "$BUILD_DIR/mech_$f.o" ]; then
        nm -gU "$BUILD_DIR/mech_$f.o" 2>/dev/null | awk '{print $3}' >> "$BUILD_DIR/syms_rhubarb.txt"
    fi
done
sort -o "$BUILD_DIR/syms_rhubarb.txt" "$BUILD_DIR/syms_rhubarb.txt"
COMMUNIA=$(comm -12 "$BUILD_DIR/syms_amalgama.txt" "$BUILD_DIR/syms_rhubarb.txt" | wc -l | tr -d ' ')
if [ "$COMMUNIA" != "0" ]; then
    echo "amalgamare: FRACTA - $COMMUNIA symbola communia cum rhubarb:"
    comm -12 "$BUILD_DIR/syms_amalgama.txt" "$BUILD_DIR/syms_rhubarb.txt" | head -10
    exit 1
fi

# ---- 6. CENSURA: censor latinae (instrumenta prima; DECISUS
# 2026-07-10: in portis compilationis a die primo; corpus
# regressionis censoris in porta SILVAE probatur - hic fontes
# officinae puri sunto) ----
if ! "$RADIX_DIR/silva/censor.sh" "$OFF_DIR"/fontes/*.c "$OFF_DIR"/fontes/*.h \
        "$OFF_DIR"/instrumenta/principalia/*.c \
        "$OFF_DIR"/probationes/probatio_*.c \
        > "$BUILD_DIR/censura.txt" 2>/dev/null; then
    echo "amalgamare: CENSURA LATINAE FRACTA:"
    grep '\[CENSURA\]\|\[SINE ARBORE\]' "$BUILD_DIR/censura.txt" | head -10
    exit 1
fi

echo "amalgamare: VERIFICATUM (standalone + hospes + nm-intersectio 0 + censura)"
