#!/bin/bash
# tools/ambulator_scaenae.sh - IMAGINES CERTAE ambulatoris: scaenae
# fixae passu fixo (ambulator -passus) capiuntur; imagines duarum
# structurarum deinde conferuntur, ut mutatio codicis quae nihil
# mutare debuit id probet.
#
# Usus:
#   ./tools/ambulator_scaenae.sh capere NOMEN [-binarium VIA]
#                                [-volumen VIA] [-simul N]
#                                [-visibilis] [SCAENA...]
#   ./tools/ambulator_scaenae.sh conferre [-semel] NOMEN ALTER
#   ./tools/ambulator_scaenae.sh enumerare
#
#   capere      scaenas (sine titulo: omnes) currit; imagines, acta et
#               index summarum (summae.txt) in
#               build/ambulator_scaenae/NOMEN/ eunt. Directorium iam
#               exsistens recusatur (nihil umquam deletur)
#   conferre    imagines nominat quae differunt aut in altero desunt.
#               NOMEN = referentia. Si scaenae II ad summum differunt,
#               eae ex binario copiae ALTER bis iterum capiuntur
#               (ALTER.iterumN): MUTATA = omnes tres cursus consentiunt,
#               mutatio certa; INSTABILIS = cursus dissentiunt. Neutra
#               praeterit; imagines omnes servantur
#   -semel      sine iteratione
#   enumerare   titulos scaenarum imprimit
#   -binarium   ambulator probandus (ordinarius bin/ambulator)
#   -volumen    fons statuarum (ordinarium build/mundus.volumen); copia
#               eius legitur, cui statua "sheep" additur si deest
#               (fungus vice ovis: greges ita probantur)
#   -simul N    quot scaenae simul currant (ordinarie I). Supra I
#               celerius sed NON CERTUM: processor graphicus inter
#               cursus partitus pixela pauca gradu uno (I ex CCLV)
#               interdum aliter rotundat, quamvis data eadem sint
#   -visibilis  fenestra monstratur. Sine hoc imagines OCCULTE capiuntur
#               (ambulator -occulta 1920x1080): copia referentiae semper
#               ita. Fenestra visa pixela pauca aliter rotundat, semper
#               eadem (mensum 2026-12-28: 18 ex 32, gradu uno)
#
# MODUS cuiusque copiae in modus.txt scribitur. Copias modo diverso
# captas aut sine modus.txt 'conferre' RECUSAT (exitus 2). cursus.txt
# binarium et volumen nominat, unde iteratur.
#
# Exitus: 0 bene, eaedem | 1 imagines differunt | 2 usus, structura aut
#         cursus fractus | 3 imago INSTABILIS
#
# Imagines in HAC machina solum valent (processor graphicus, eius
# rector, densitas schirmi): in repositorium non committuntur.
# Schirmus idem per utrumque cursum maneat.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2

SEDES=build/ambulator_scaenae
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) E=.exe ;;
    *)                    E= ;;
esac

usum_imprimere () {
    sed -n '/^# Usus:/,/^# Exitus:/p' tools/ambulator_scaenae.sh \
        | sed '$d; s/^# \{0,1\}//' >&2
    exit 2
}

summam_dare () {
    if command -v sha256sum > /dev/null 2>&1; then
        sha256sum < "$1" | cut -d' ' -f1
    else
        shasum -a 256 < "$1" | cut -d' ' -f1
    fi
}

via_absoluta () {
    echo "$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"
}

MODUS="occulta 1920x1080"

# conferre tot scaenas diversas ad summum iterat, bis quamque
ITERANDAE_MAXIMAE=2

SCAENAE="castellum palus locus nox imber nix tempora nubes"

# optiones scaenae in ARG ponit. Series -ficta: "sx sy dx dy bullae
# secundae", bullae in hexadecimali (1 salit, 4 tempus anni, 80 currit)
scaenam_describere () {
    case "$1" in
    locus)      # locus manu factus: ambulat, bis salit, vertitur
        ARG=(-liber -capturae 1,60,85,200,300
             -ficta "0 1 0 0 0 1.2;0 1 0 0 1 0.2;0.7 0.7 0.3 0 0 1.6;0 1 0 0 1 0.2;0 1 0 0 80 1;0 0 0 0 0 9")
        ;;
    palus)      # terra infinita: currit, tesserae adveniunt et
                # dimittuntur, greges fugiunt; passus non ordinarius
        ARG=(-terrenum 7 -plaga palus -radius 2 -longinqua 2 -oves 2
             -aura 0 -hora 11 -passus 50 -ficta "1 0 0 0 80 60"
             -capturae 1,60,180,300,400)
        ;;
    castellum)  # situs castelli, terra longinqua tota
        ARG=(-terrenum 7 -ad-castellum -aura 0 -hora 15
             -ficta "0 1 0.1 0 0 60" -capturae 1,60,150,240)
        ;;
    nox)        # nox ad auroram: horologium currit, aura e semine
        ARG=(-terrenum 7 -longinqua 2 -suspicere 20 -hora 3 -dies 60
             -ficta "0 1 0 0 0 60" -capturae 1,120,360,600)
        ;;
    imber)      # guttae, nubes, solum madidum, ventus
        ARG=(-terrenum 7 -longinqua 2 -aura 3 -hora 11
             -ficta "0 1 0.3 0 0 60" -capturae 1,90,240)
        ;;
    nix)        # hiems: nix iacens et cadens
        ARG=(-terrenum 7 -longinqua 2 -aura 4 -tempus-anni 3 -hora 11
             -ficta "0 1 0.3 0 0 60" -capturae 1,90,240)
        ;;
    tempora)    # velum: aestas in autumnum, folia cadunt
        ARG=(-terrenum 7 -longinqua 2 -aura 0 -hora 11
             -ficta "0 0 0 0 0 0.5;0 0 0 0 4 0.2;0 0 0 0 0 60"
             -capturae 50,90,180,300)
        ;;
    nubes)      # dies semitectus: nubes caeli picti et umbrae earum in
                # terra; passus longior ut vento ferantur
        ARG=(-terrenum 7 -longinqua 2 -aura 0 -nubes 50 -hora 13
             -suspicere 10 -passus 50 -ficta "0 1 0.1 0 0 60"
             -capturae 1,90,240,400)
        ;;
    *)
        return 1 ;;
    esac
}

scaenam_currere () {
    # $1 = scaena, $2 = directorium
    scaenam_describere "$1" || return 2
    # -passus ordinarius prior: scaena suum postea ponere potest
    "$BINARIUM" -passus 16 -$MODUS -machina \
        -volumen "$2/scaenae.volumen" "${ARG[@]}" \
        -capturae-via "$2/$1" > "$2/$1.acta.txt" 2>&1
    echo $? > "$2/$1.exitus"
}

volumen_parare () {
    # $1 = fons, $2 = copia
    cp "$1" "$2" || return 2
    if [ ! -x "bin/statuae$E" ]; then
        echo "ambulator_scaenae: bin/statuae deest, struitur"
        if [ -n "$E" ]; then
            ./tools/windows/instrumentum_struere.sh statuae
        else
            ./tools/statuae_struere.sh
        fi || return 2
    fi
    "bin/statuae$E" enumerare -volumen "$2" | grep -q '^sheep' && return 0
    "bin/statuae$E" addere probationes/fixa/statuae/fungus.glb \
        -volumen "$2" -titulus sheep > /dev/null
}

capere () {
    [ $# -ge 1 ] || usum_imprimere
    local dir="$SEDES/$1" simul=1 volumen=build/mundus.volumen
    local electae="" fracta=0 n=0 s
    shift
    BINARIUM="bin/ambulator$E"
    while [ $# -gt 0 ]; do
        case "$1" in
        -binarium) BINARIUM="${2:?}"; shift 2 ;;
        -volumen)  volumen="${2:?}"; shift 2 ;;
        -simul)    simul="${2:?}"; shift 2 ;;
        -visibilis) MODUS="fenestra"; shift ;;
        *)         scaenam_describere "$1" || usum_imprimere
                   electae="$electae $1"; shift ;;
        esac
    done
    [ "$simul" -ge 1 ] 2> /dev/null || usum_imprimere
    [ -x "$BINARIUM" ] || {
        echo "ambulator_scaenae: $BINARIUM deest" >&2; exit 2; }
    [ -f "$volumen" ] || {
        echo "ambulator_scaenae: $volumen deest" \
             "(./tools/mundus_volumen.sh)" >&2; exit 2; }
    [ -e "$dir" ] && {
        echo "ambulator_scaenae: $dir iam exsistit; nomen aliud da" >&2
        exit 2; }
    mkdir -p "$dir" || exit 2
    volumen_parare "$volumen" "$dir/scaenae.volumen" || {
        echo "ambulator_scaenae: volumen parari non potest" >&2; exit 2; }
    for s in ${electae:-$SCAENAE}; do
        scaenam_currere "$s" "$dir" &
        n=$((n + 1))
        [ $((n % simul)) -eq 0 ] && wait
    done
    wait
    for s in ${electae:-$SCAENAE}; do
        [ "$(cat "$dir/$s.exitus" 2> /dev/null)" = 0 ] || {
            echo "FRACTA: $s ($dir/$s.acta.txt)" >&2
            tail -3 "$dir/$s.acta.txt" >&2
            fracta=1
        }
    done
    [ $fracta -eq 0 ] || exit 2
    summam_dare "$volumen" > "$dir/volumen.summa"
    printf '%s\n' "$MODUS" > "$dir/modus.txt"
    { echo "binarium $(via_absoluta "$BINARIUM")"
      echo "binarii_summa $(summam_dare "$BINARIUM")"
      echo "volumen $(via_absoluta "$volumen")"; } > "$dir/cursus.txt"
    for s in "$dir"/*.png; do
        printf '%s  %s\n' "$(summam_dare "$s")" "$(basename "$s")"
    done > "$dir/summae.txt"
    echo "captae: $(grep -c . "$dir/summae.txt") imagines in $dir"
}

# lineae 'DIFFERT/DEEST' et summa ultima; $1 $2 = plagulae summarum
summas_conferre () {
    awk -v a="$3" -v b="$4" '
        NR == FNR { prior[$2] = $1; next }
        { altera[$2] = $1
          if (!($2 in prior)) { print "DEEST in " a ": " $2; n++ }
          else if (prior[$2] != $1) { print "DIFFERT: " $2; n++ }
          else eaedem++ }
        END {
          for (f in prior) if (!(f in altera)) {
              print "DEEST in " b ": " f; n++ }
          printf "%s: eaedem %d, diversae %d\n",
              n ? "DIVERSAE" : "OMNES EAEDEM", eaedem, n
          exit n ? 1 : 0
        }' "$1" "$2"
}

# valor in cursus.txt: $1 = directorium, $2 = clavis
cursus_valor () {
    sed -n "s/^$2 //p" "$1/cursus.txt" 2> /dev/null | head -1
}

# nomen liberum: NOMEN.iterumN (nihil umquam deletur)
nomen_iterum () {
    local n=1
    while [ -e "$SEDES/$1.iterum$n" ]; do n=$((n + 1)); done
    echo "$1.iterum$n"
}

# Scaenas $4... copiae $2 bis iterum capit et iudicat contra $1.
# Redde: 1 mutatio certa aut iterari non potest, 3 aliquid INSTABILE
iterare () {
    local a="$SEDES/$1" b="$SEDES/$2" nomen="$2" modus="$3" i binarium
    local volumen iterum
    shift 3
    if [ "$modus" = fenestra ]; then
        echo "NON ITERATUR: copia in fenestra visa capta est"
        return 1
    fi
    if [ $# -gt "$ITERANDAE_MAXIMAE" ]; then
        echo "NON ITERATUR: scaenae $# differunt, plus quam" \
             "$ITERANDAE_MAXIMAE (mutatio lata)"
        return 1
    fi
    binarium="$(cursus_valor "$b" binarium)"
    volumen="$(cursus_valor "$b" volumen)"
    if [ ! -x "$binarium" ] || [ ! -f "$volumen" ] \
        || [ "$(summam_dare "$binarium")" \
             != "$(cursus_valor "$b" binarii_summa)" ] \
        || [ "$(summam_dare "$volumen")" \
             != "$(cat "$b/volumen.summa" 2> /dev/null)" ]; then
        echo "NON ITERATUR: binarium aut volumen copiae $nomen deest," \
             "ignotum aut mutatum est (cursus.txt)"
        return 1
    fi
    iterum=""
    for i in 1 2; do
        local novum
        novum="$(nomen_iterum "$nomen")"
        echo "ITERATUR ($i ex 2): $* in $SEDES/$novum"
        ( MODUS="$modus"
          capere "$novum" -binarium "$binarium" \
              -volumen "$volumen" "$@" ) > /dev/null || {
            echo "NON ITERATUR: cursus iteratus fractus ($novum)"
            return 1; }
        iterum="$iterum $SEDES/$novum/summae.txt"
    done
    # imagines OMNES scaenarum iteratarum, non solum diversae: r =
    # referentia, b = copia, u v = iterationes
    # shellcheck disable=SC2086
    awk -v scaenae="$*" '
        FNR == 1 { p++ }
        { s[p, $2] = $1; nomina[$2] = 1 }
        END {
          k = split(scaenae, q, " ")
          for (i = 1; i <= k; i++) electa[q[i]] = 1
          for (f in nomina) {
              t = f; sub(/_[0-9]+\.png$/, "", t)
              if (!(t in electa)) continue
              r = s[1, f]; b = s[2, f]; u = s[3, f]; v = s[4, f]
              if (b == u && u == v) {
                  if (b != r) { print "MUTATA: " f; m++ }
              } else {
                  print "INSTABILIS: " f \
                      " (referentia " substr(r, 1, 8) ", copia " \
                      substr(b, 1, 8) ", iterum " substr(u, 1, 8) \
                      " " substr(v, 1, 8) ")"; n++ }
          }
          printf "ITERATIO: mutatae %d, instabiles %d\n", m, n
          exit n ? 3 : 1
        }' "$a/summae.txt" "$b/summae.txt" $iterum
}

conferre () {
    local iteratio=1 a b d scaenae effusio rc
    if [ "${1:-}" = -semel ]; then iteratio=0; shift; fi
    [ $# -eq 2 ] || usum_imprimere
    a="$SEDES/$1" b="$SEDES/$2"
    for d in "$a" "$b"; do
        [ -s "$d/summae.txt" ] || {
            echo "ambulator_scaenae: $d/summae.txt deest aut vacua" >&2
            exit 2; }
        [ -s "$d/modus.txt" ] || {
            echo "ambulator_scaenae: $d/modus.txt deest: modus capiendi" \
                 "ignotus, collatio nihil probat. Copiam iterum cape" >&2
            exit 2; }
    done
    if ! cmp -s "$a/modus.txt" "$b/modus.txt"; then
        echo "ambulator_scaenae: modi capiendi diversi, collatio nihil" \
             "probat: $1: $(cat "$a/modus.txt")," \
             "$2: $(cat "$b/modus.txt")" >&2
        exit 2
    fi
    cmp -s "$a/volumen.summa" "$b/volumen.summa" \
        || echo "NOTA: volumina fontis differunt (statuae aut loci)"
    effusio="$(summas_conferre "$a/summae.txt" "$b/summae.txt" \
        "$1" "$2")"
    rc=$?
    printf '%s\n' "$effusio"
    [ $rc -ne 0 ] || return 0
    [ $iteratio -eq 1 ] || return 1
    # imagines desunt: non rotundatio, nihil iterandum
    printf '%s\n' "$effusio" | grep -q '^DEEST' && return 1
    scaenae="$(printf '%s\n' "$effusio" \
        | sed -n 's/^DIFFERT: \(.*\)_[0-9]*\.png$/\1/p' | sort -u)"
    # shellcheck disable=SC2086
    iterare "$1" "$2" "$(cat "$b/modus.txt")" $scaenae
    rc=$?
    if [ $rc -eq 3 ]; then
        echo "INSTABILE: imago quae non redit etiam vitium verum esse" \
             "potest (valor numquam positus). Copiae servantur: $b" \
             "$SEDES/$2.iterum*"
    fi
    return $rc
}

case "${1:-}" in
capere)    shift; capere "$@" ;;
conferre)  shift; conferre "$@" ;;
enumerare) for s in $SCAENAE; do echo "$s"; done ;;
*)         usum_imprimere ;;
esac
