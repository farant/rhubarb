#!/bin/bash

# tools/aedilis_porta.sh - PORTA CORPORIS aedilis (Phasis B)
#
# Quaeque probatio radicis: (1) derivatio + emissio scriptorum
# (bin/aedilis), (2) structura per scriptum emissum, (3)
# differentia-clausurae contra clang -MM (unio super TU clausurae).
# Porta per codicem exitus; summarium demum.
#
# CURSUS PROBATIONUM NON HIC (fabrica-7 T7): probationes ipsae membra
# 'probationes_radicis' sunt (porta radix per fabricam) - indices manu
# (GUI, reticulares, repositorium vivum) nunc annotationes facultatis
# in fontibus, scripta in build/ debita membrorum. Haec porta CORPUS
# aedilis probat: derivatio, scriptum emissum, clausura vera.
#
# Praesupponit: bin/aedilis paratum (./tools/aedilis_struere.sh)
# et artificia generata recentia (suite semel cursa - capsulae
# speculi, schemata, etc.).
# <porta titulus="aedilis" gradus="fusio" instrumentum="bin/aedilis" tegit="include/* lib/*.c lib/*.m probationes/probatio_*.c tools/aedilis_struere.sh" translatio="numquam"/>

set -u
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR/.."
mkdir -p build/aedilis


numerus=0
fracta=""
initium=$SECONDS

# MEMORIA ORACULI (2026-10-02): clang -MM effusio per fontem SEMEL per
# cursum (CCCCCCCXXIX invocationes pro CCI fontibus olim; differentia
# CLIII s -> LXXIV s, effusiones CXCIX probationum octetim eaedem).
# Directorium RECENS omni cursu, deletum in fine: arbor intra cursum
# gelata est, inter cursus non - memoria vetus capita falsa daret
# (planta: introitus fictus -> 'ORACULUM SOLUM' fictum).
MEMORIA_ORACULI="$(mktemp -d)"
# THESAURUS (fabrica plan 2 T3): cursus portae = generatio una
# (purgatio generationes ultimas servat, non processus aedilis)
export THESAURUS_GENERATIO="${THESAURUS_GENERATIO:-$(date -u +%Y%m%dT%H%M%S)-porta-aedilis-$$}"
trap 'rm -rf "$MEMORIA_ORACULI" "${CT:-}" "${VR:-}"' EXIT
# NEXUS SERVATUS (budget B1 E10): probatio cuius signum nexus (vexilla
# + identitas obiectorum et binarii) idem est non renectitur - nexus
# deterministicus; derivatio et compilatio tamen omni cursu currunt.
export AEDILIS_NEXUS_SERVARE=1
# COMMISSUM SEMEL (budget B2 J6): HEAD semel per portam (arbor gelata),
# non 'git rev-parse' bis per derivationem (~29 ex 39 ms). Derivatio
# una sine ambitu (aedilis git ipse vocat) in directorium temporarium;
# valor eius exportatur - git hic non vocatur (effectus scripti: .git
# legere = ignotum, transitus non servaretur)
CT="$(mktemp -d)"
_commissum_scripti () {
    sed -n 's/^# generatum: [0-9]* | commissum: //p' "$CT/struere.sh"
}
AEDILIS_COMMISSUM= ./bin/aedilis probationes/probatio_xar.c \
    --exitus "$CT" --thesaurus build/aedilis/obiecta > /dev/null 2>&1
COMMISSUM_PORTAE="$(_commissum_scripti)"
export AEDILIS_COMMISSUM="$COMMISSUM_PORTAE"

for f in probationes/probatio_*.c; do
    basis="$(basename "$f" .c)"
    case "$basis" in
        *_benchmark) continue ;;
    esac
    numerus=$((numerus + 1))

    # memoria oraculi etiam in derivatione (budget B1 E6, 2026-10-28):
    # fontes .m numquam in thesauro conduntur, ergo clang -MM eorum per
    # probationem iterum currebat (CXC vocationes pro VIII fontibus)
    if ! ./bin/aedilis "$f" --memoria-oraculi "$MEMORIA_ORACULI" \
            --thesaurus build/aedilis/obiecta > /dev/null 2>"build/aedilis/porta_$basis.err"; then
        echo "FRACTA (derivatio): $basis"
        head -3 "build/aedilis/porta_$basis.err"
        fracta="$fracta $basis(derivatio)"
        continue
    fi
    if ! bash "build/aedilis/$basis/struere.sh" > /dev/null 2>"build/aedilis/porta_$basis.err"; then
        echo "FRACTA (structura): $basis"
        tail -5 "build/aedilis/porta_$basis.err"
        fracta="$fracta $basis(structura)"
        continue
    fi
    if ! ./bin/aedilis "$f" --differentia --memoria-oraculi "$MEMORIA_ORACULI" \
            --thesaurus build/aedilis/obiecta \
            > "build/aedilis/porta_$basis.diff" 2>&1; then
        echo "DIFFERENTIA: $basis"
        grep -E "NOS SOLI|ORACULUM SOLUM|RECUSAT" \
            "build/aedilis/porta_$basis.diff" | head -5
        fracta="$fracta $basis(differentia)"
        continue
    fi
    echo "bona: $basis"
done

# NEXUS PURUS (eventus A1b, 2026-10-01): capita <aedilis nexus="purus"/>
# clausuram sine regula nexus (frameworks) servant; catena fracta
# nominatur. Nullum promittens = porta mortua -> fracta quoque.
# PLURES (2026-10-22): --enumerare --plures = concatenatio vocationum
# singularum, manifesta eadem (praeter 'generatum') - fontes varii:
# simplex, cum Objective-C (vicus), instrumentum, duplex intra listam
PLURES_D="$(mktemp -d)"
printf '%s\n' probationes/probatio_piscina.c probationes/probatio_vicus_saltus.c \
    tools/generare.c probationes/probatio_stml.c probationes/probatio_piscina.c \
    > "$PLURES_D/lista"
mkdir -p "$PLURES_D/singula" "$PLURES_D/plures"
: > "$PLURES_D/singula.txt"
while IFS= read -r f; do
    ./bin/aedilis "$f" --enumerare --thesaurus build/aedilis/obiecta \
        --manifestum "$PLURES_D/singula/$(echo "$f" | sed 's|/|__|g').stml" \
        >> "$PLURES_D/singula.txt" 2>/dev/null
done < "$PLURES_D/lista"
: > "$PLURES_D/partes_singula.tsv"
: > "$PLURES_D/aristae_singula.tsv"
while IFS= read -r f; do
    ./bin/aedilis "$f" --partes >> "$PLURES_D/partes_singula.tsv" 2>/dev/null
    ./bin/aedilis "$f" --aristae >> "$PLURES_D/aristae_singula.tsv" 2>/dev/null
done < "$PLURES_D/lista"
./bin/aedilis --plures "$PLURES_D/lista" \
    --partes --partes-ad "$PLURES_D/partes_plures.tsv" \
    --aristae --aristae-ad "$PLURES_D/aristae_plures.tsv" > /dev/null 2>&1
if    cmp -s "$PLURES_D/partes_singula.tsv" "$PLURES_D/partes_plures.tsv" \
   && cmp -s "$PLURES_D/aristae_singula.tsv" "$PLURES_D/aristae_plures.tsv"; then
    echo "bona: --plures --partes/--aristae = singula"
else
    echo "FRACTA (plures partes/aristae): a vocationibus singulis differt"
    fracta="$fracta plures_partes"
fi
if    ./bin/aedilis --enumerare --plures "$PLURES_D/lista" \
          --thesaurus build/aedilis/obiecta --manifesta "$PLURES_D/plures" \
          > "$PLURES_D/plures.txt" 2>/dev/null \
   && cmp -s "$PLURES_D/singula.txt" "$PLURES_D/plures.txt" \
   && diff -r -I 'generatum="[0-9]*"' "$PLURES_D/singula" "$PLURES_D/plures" > /dev/null; then
    echo "bona: --plures = singula ($(wc -l < "$PLURES_D/plures.txt" | tr -d ' ') lineae)"
else
    echo "FRACTA (plures): --plures a vocationibus singulis differt"
    fracta="$fracta plures"
fi
rm -rf "$PLURES_D"
if ! ./bin/aedilis --nexus-purus 2>&1; then
    echo "FRACTA (nexus purus)"
    fracta="$fracta nexus_purus"
fi

# NEXUS SERVATUS (budget B1 E10): scriptum probatio_xar (supra structum,
# signum scriptum) iterum -> servatus; obiectum per copiam cum mtime
# EODEM substitutum (inode novum, ut thesaurus restituit) -> renectitur;
# sine AEDILIS_NEXUS_SERVARE -> semper nectit
NS="build/aedilis/probatio_xar/struere.sh"
NO="build/aedilis/obiecta/lib__xar.o"
ns1=$(bash "$NS" 2>&1 | grep -c "nexus servatus")
cp -p "$NO" "$NO.tmp" && mv "$NO.tmp" "$NO"
ns2=$(bash "$NS" 2>&1 | grep -c "nexus servatus")
ns3=$(bash "$NS" 2>&1 | grep -c "nexus servatus")
ns4=$(AEDILIS_NEXUS_SERVARE= bash "$NS" 2>&1 | grep -c "nexus servatus")
if [ "$ns1$ns2$ns3$ns4" = "1010" ]; then
    echo "bona: nexus servatus (idem servatur; obiectum mtime eodem renectit; sine variabili nectit)"
else
    echo "FRACTA (nexus servatus): servatus per gradus $ns1$ns2$ns3$ns4, exspectatum 1010"
    fracta="$fracta nexus_servatus"
fi

# COMMISSUM (budget B2 J6): valor ex ambitu in commentum it (planta:
# ambitus neglectus aut corruptus -> FRACTA); sine ambitu valor ex git
# (supra) forma hex brevis
AEDILIS_COMMISSUM=feedface ./bin/aedilis probationes/probatio_xar.c \
    --exitus "$CT" --thesaurus build/aedilis/obiecta > /dev/null 2>&1
cs1="$(_commissum_scripti)"
rm -rf "$CT"
case "$COMMISSUM_PORTAE" in
    ""|*[!0-9a-f]*) cs2="" ;;
    *) cs2="$COMMISSUM_PORTAE" ;;
esac
if [ "$cs1" = "feedface" ] && [ "${#cs2}" -ge 7 ]; then
    echo "bona: commissum (ambitus feedface; sine ambitu HEAD $cs2)"
else
    echo "FRACTA (commissum): ambitus '$cs1' (feedface), git '$COMMISSUM_PORTAE'"
    fracta="$fracta commissum"
fi

# CAPUT RECENTISSIMUM (budget B2 J7): vetustum() caput recentissimum
# semel computat. Scriptum probatio_xar in directorio temporario
# (obiecta clausurae per 'cp -p', mtime servato): (1) nihil mutatum ->
# nulla recompilatio; (2) caput absens in principio CAPITA et caput
# RECENS in fine -> omnia obiecta recompilantur. Olim nulla porta caput
# scriptorum aedilis tangebat.
VR="$(mktemp -d)"
mkdir -p "$VR/obiecta"
./bin/aedilis probationes/probatio_xar.c --exitus "$VR" \
    --obiecta "$VR/obiecta" --thesaurus build/aedilis/obiecta \
    > /dev/null 2>&1
for o in $(sed -n 's/^compilare "[^"]*" "\([^"]*\)".*/\1/p' "$VR/struere.sh"); do
    cp -p "build/aedilis/obiecta/$o" "$VR/obiecta/$o"
done
vr_n=$(grep -c '^compilare "' "$VR/struere.sh")
vr1=$(bash "$VR/struere.sh" 2>&1 | grep -c '\[obiectum\]')
# aequalitas (secunda eadem): recompilat, ergo fons mutatus statim post
# compilationem numquam cum obiecto vetere nectitur. Fons solum (CAPITA
# vacua, ne caput recentius causa sit): obiectum tempus fontis accipit
vr_f="$(sed -n 's/^compilare "\([^"]*\)" "\([^"]*\)".*/\1 \2/p' "$VR/struere.sh" | head -1)"
touch -r "${vr_f% *}" "$VR/obiecta/${vr_f#* }"
sed 's|^CAPITA=.*|CAPITA=""|' "$VR/struere.sh" > "$VR/sine_capitibus.sh"
vr3=$(bash "$VR/sine_capitibus.sh" 2>&1 | grep -c '\[obiectum\]')
touch "$VR/recens.h"
# sine 'sed -i': BSD argumentum poscit, GNU non
sed -e "s|^CAPITA=\"|CAPITA=\"$VR/absens.h |" \
    -e "/^CAPITA=/s|\"\$| $VR/recens.h\"|" "$VR/struere.sh" \
    > "$VR/struere.sh.novum" && mv "$VR/struere.sh.novum" "$VR/struere.sh"
vr2=$(bash "$VR/struere.sh" 2>&1 | grep -c '\[obiectum\]')
# caput et obiecta temporis eiusdem: omnia
touch -r "$VR/recens.h" "$VR"/obiecta/*
vr4=$(bash "$VR/struere.sh" 2>&1 | grep -c '\[obiectum\]')
rm -rf "$VR"
if [ "$vr_n" -gt 0 ] && [ "$vr1" = 0 ] && [ "$vr2" = "$vr_n" ] \
    && [ "$vr3" = 1 ] && [ "$vr4" = "$vr_n" ]; then
    echo "bona: caput recentissimum (recens 0/$vr_n; caput tactum $vr2/$vr_n; aequalitas fontis $vr3, capitis $vr4/$vr_n)"
else
    echo "FRACTA (caput recentissimum): recens $vr1 (0), caput tactum $vr2 ($vr_n), aequalitas fontis $vr3 (1), capitis $vr4 ($vr_n)"
    fracta="$fracta caput_recentissimum"
fi

finis=$SECONDS
echo ""
echo "PORTA AEDILIS: $numerus probationes, $((finis - initium))s"
if [ -n "$fracta" ]; then
    echo "FRACTAE:$fracta"
    exit 1
fi
echo "OMNES BONAE"
exit 0
