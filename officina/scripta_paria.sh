#!/bin/bash

# officina/scripta_paria.sh - SCRIPTA PARIA: programmata nominata quae
# bibliothecam C solam vocant, nativa et interpretata, effusione
# OCTETIM collata (officina M6 II.8, decretum D1 b)
#
# In omni hospite currit: macOS et Linux (clang), Windows nativum
# (cl, Git Bash). In Windows hoc est "programmata ab initio ad finem":
# ibi scripta sola interpretantur (decretum A), ergo index programmata
# sine bibliothecis domus tenet.
#
# Usus (ex radice repositorii):
#   ./officina/scripta_paria.sh                # index totus
#   ./officina/scripta_paria.sh demo_03        # pars viae
#   ./officina/scripta_paria.sh -mora 120      # terminus interpretis
#   ./officina/scripta_paria.sh -index VIA     # index alius
#
# Index (officina/probationes/fixa/scripta_paria.txt): via per lineam;
# '#' commentarium; '!via | causa' = EXCLUSUM nominatum (numeratur et
# dicitur, non curritur); 'via -- verba...' = eadem argumenta
# programmatis lateri utrique (verba spatiis divisa; M6 III.1).
#
# Per programma:
#   I.   nativum aedificatur (clang -std=c89 | cl /TC) et currit;
#        effusio (stdout) capitur. Programma quod capita domus
#        includit cum fontibus clausurae suae aedificatur (bin/aedilis
#        --partes, varians hospitis; M6 2b.1)
#   II.  interpretare -cursus idem programma currit; stdout capitur
#   III. PAR = effusio octetim eadem ET codex exitus idem; aliter
#        EFFUSIO DIFFERT | EXITUS DISPAR | NON PAR: <versus tabulae
#        interpretis> (SISTERE, DECIPULA, TEMPUS ...)
#
# Exitus: 0 omnia paria | 1 aliquid non par | 2 apparatus
# Summa: SCRIPTA PARIA (<hospes>): N paria, M non paria, K exclusa
#
# Porta domus NON est (decretum D6): manu curritur, fructus per
# commissum notatur.

set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

INDEX="officina/probationes/fixa/scripta_paria.txt"
# terminus interpretis per programma; index programmata tenet quae in
# Mac intra 60 s finiunt - triplum pro hospitibus tardioribus
MORA=180
FILTRUM=""
while [ $# -gt 0 ]; do
    case "$1" in
        -mora)  MORA="${2:-}"; shift 2 ;;
        -index) INDEX="${2:-}"; shift 2 ;;
        -*)     echo "scripta_paria: optio ignota: $1" >&2; exit 2 ;;
        *)      FILTRUM="$1"; shift ;;
    esac
done
[ -f "$INDEX" ] || { echo "scripta_paria: index deest: $INDEX" >&2; exit 2; }

OPUS="officina/build/scripta_paria"
mkdir -p "$OPUS"

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) HOSPES="windows" ;;
    Darwin)               HOSPES="macos" ;;
    *)                    HOSPES="linux" ;;
esac

# ---- interpres et aedificator nativus per hospitem ----
if [ "$HOSPES" = "windows" ]; then
    INTERPRES="officina/build/windows/interpretare.exe"
    ./officina/windows_struere.sh interpretare >&2 || {
        echo "scripta_paria: interpretare.exe strui nequit" >&2; exit 2; }
    source tools/windows/ambitus.sh
    msvc_ambitum_capere "$OPUS/ambitus.txt" || exit 2
    AEDILIS="bin/aedilis.exe"
    VARIANS="windows"
    nativum_aedificare () {
        # $1 fons, $2 basis effectus, $3 fontes clausurae (vacuum =
        # nulli); cl per plagulam responsi (Git Bash argumenta '/x'
        # in vias verteret). Obiecta in directorium proprium (fontes
        # plures: /Fo directorium poscit)
        mkdir -p "$2.obi"
        # radices inclusionum: eaedem quas vexilla_radices dat, forma cl
        echo "/nologo /TC /O2 /fp:precise /D_CRT_SECURE_NO_WARNINGS $RADICES_CL /Fe$2.exe /Fo$2.obi/ $1 $3" \
            > "$2.rsp"
        cl "@$2.rsp" < /dev/null > "$2.aed.txt" 2>&1
    }
    NATIVI_SUFFIXUM=".exe"
else
    INTERPRES="officina/build/interpretare"
    # lanceator interpretem aedificat (aut recentem confirmat);
    # programma vacuum, ne garritus aedificationis effusionem tangat
    printf 'int main(void) { return 0; }\n' > "$OPUS/nihil.c"
    ./officina/interpretare.sh -cursus "$OPUS/nihil.c" \
        > "$OPUS/interpres.aed.txt" 2>&1 || {
        tail -5 "$OPUS/interpres.aed.txt" >&2
        echo "scripta_paria: interpres strui nequit" >&2; exit 2; }
    AEDILIS="bin/aedilis"
    VARIANS="posix"
    nativum_aedificare () {
        # $1 fons, $2 basis effectus, $3 fontes clausurae (vacuum =
        # nulli)
        # -ffp-contract=off: in arm64 clang 'a*b+c' in fmadd fundit
        # (rotundatio una); interpres bis rotundat - sine vexillo
        # effusiones fluitantes in ultimo bit differunt (mensum:
        # knotapel demo_11, demo_12)
        # $3 sine virgulis: verba plura (fontes clausurae)
        # <tolera codex="lint:vexilla-domus" (>clang ORACULUM est hic: programmata aliena (knotapel) sub vexillis domus (-Werror, -Wconversion) non aedificantur; nativum comparationis latus est, non aedificatio domus
        clang -std=c89 -O2 -w -ffp-contract=off \
            ${RADICES_C89[@]+"${RADICES_C89[@]}"} \
            "$1" $3 -o "$2" -lm > "$2.aed.txt" 2>&1
    }
    NATIVI_SUFFIXUM=""
fi
[ -x "$INTERPRES" ] || { echo "scripta_paria: $INTERPRES deest" >&2; exit 2; }

# vexilla_radices solum (radices inclusionum pro programmatis quae
# capita domus includunt); vexilla compilationis huius scripti sua
# sunt - vide 'tolera' supra
source tools/vexilla.sh
RADICES_C89=()

paria=0
imparia=0
exclusa=0

while IFS= read -r linea || [ -n "$linea" ]; do
    linea="${linea%$'\r'}"
    case "$linea" in
        ''|'#'*) continue ;;
    esac
    if [ "${linea:0:1}" = "!" ]; then
        via="$(printf '%s' "${linea:1}" | cut -d'|' -f1 | sed 's/ *$//')"
        causa="$(printf '%s' "$linea" | cut -s -d'|' -f2- | sed 's/^ *//')"
        if [ -n "$FILTRUM" ] && [[ "$via" != *"$FILTRUM"* ]]; then
            continue
        fi
        echo "EXCLUSUM: $via (${causa:-causa non data})"
        exclusa=$((exclusa + 1))
        continue
    fi
    via="${linea%% -- *}"
    declare -a VERBA=()
    if [ "$via" != "$linea" ]; then
        read -r -a VERBA <<< "${linea#* -- }"
    fi
    if [ -n "$FILTRUM" ] && [[ "$via" != *"$FILTRUM"* ]]; then
        continue
    fi
    basis="$OPUS/$(printf '%s' "${via%.c}" | tr '/' '_')"
    if [ ! -f "$via" ]; then
        printf '%-58s FONS DEEST\n' "$via"
        imparia=$((imparia + 1))
        continue
    fi
    # fontes clausurae: solum si programma capita citata includit
    # (programma libc solius aedilem non poscit)
    fontes_clausurae=""
    RADICES_C89=()
    RADICES_CL=""
    if grep -a -q '^#include "' "$via"; then
        # radices inclusionum ex aedilis.stml (fons unus domus), non
        # manu scriptae
        vexilla_radices "" 2> /dev/null
        RADICES_CL="${RADICES_C89[*]/#-I//I}"
        if [ ! -x "$AEDILIS" ]; then
            printf '%-58s NATIVUM NON AEDIFICATUM (%s deest)\n' "$via" "$AEDILIS"
            imparia=$((imparia + 1))
            continue
        fi
        fontes_clausurae="$("$AEDILIS" "$via" --varians "$VARIANS" --partes \
            2> "$basis.clausura.err" | tr -d '\r' | grep -a '^O' | cut -f2 | tr '\n' ' ')"
    fi
    if ! nativum_aedificare "$via" "$basis" "$fontes_clausurae"; then
        printf '%-58s NATIVUM NON AEDIFICATUM (%s)\n' "$via" \
            "$(grep -a -m1 -E 'error' "$basis.aed.txt" | tr -d '\r' | cut -c1-90)"
        imparia=$((imparia + 1))
        continue
    fi
    "./$basis$NATIVI_SUFFIXUM" ${VERBA[@]+"${VERBA[@]}"} > "$basis.nat.txt" 2> "$basis.nat.err" < /dev/null
    codex_nativus=$?
    "$INTERPRES" -mora "$MORA" -cursus "$via" \
        ${VERBA[@]+-- "${VERBA[@]}"} > "$basis.int.txt" 2> "$basis.int.err" < /dev/null
    # versus TABULAE: via in initio lineae (lineae vestigii eam in
    # medio ferunt)
    versus="$(tr -d '\r' < "$basis.int.err" | grep -a -F "$via" \
        | grep -a -m1 "^$via " | sed "s|^$via *||" \
        | sed 's/  *[0-9][0-9]* ms.*//' | cut -c1-70)"
    # codex exitus interpretati ex versu tabulae: PRAETERIIT = 0,
    # 'EXITUS n' = n; alius versus (SISTERE, TEMPUS ...) numquam par
    case "$versus" in
        PRAETERIIT*) codex_interpretati=0 ;;
        EXITUS\ *)   codex_interpretati="$(printf '%s' "$versus" \
                         | sed 's/^EXITUS *\([0-9-]*\).*/\1/')" ;;
        *)           codex_interpretati="" ;;
    esac
    octeti="$(wc -c < "$basis.nat.txt" | tr -d ' ') / $(wc -c < "$basis.int.txt" | tr -d ' ')"
    if [ -z "$codex_interpretati" ]; then
        printf '%-58s NON PAR: %s (octeti %s)\n' "$via" \
            "${versus:-versus deest}" "$octeti"
        imparia=$((imparia + 1))
    elif ! cmp -s "$basis.nat.txt" "$basis.int.txt"; then
        printf '%-58s EFFUSIO DIFFERT (octeti %s)\n' "$via" "$octeti"
        imparia=$((imparia + 1))
    elif [ "$codex_interpretati" != "$codex_nativus" ]; then
        printf '%-58s EXITUS DISPAR (nativum %s, interpretatum %s)\n' \
            "$via" "$codex_nativus" "$codex_interpretati"
        imparia=$((imparia + 1))
    else
        printf '%-58s PAR (%s octeti, exitus %s)\n' "$via" \
            "$(wc -c < "$basis.nat.txt" | tr -d ' ')" "$codex_nativus"
        paria=$((paria + 1))
    fi
done < "$INDEX"

echo "SCRIPTA PARIA ($HOSPES): $paria paria, $imparia non paria, $exclusa exclusa"
if [ $((paria + imparia + exclusa)) -eq 0 ]; then
    echo "scripta_paria: nihil electum" >&2
    exit 2
fi
[ "$imparia" -eq 0 ]
