#!/bin/bash

# Effusio cursus ultimi semper in build/test_logs/ludus_tessera.log
# radicis (stdout + stderr; codex exitus per PIPESTATUS servatus).
# Ratio plena: compile_tests.sh radicis.
# <porta titulus="ludus_tessera"/>
if [ -z "${LUDUS_TESSERA_PROBATIONES_EFFUSIO:-}" ]; then
    export LUDUS_TESSERA_PROBATIONES_EFFUSIO=1
    mkdir -p "$(dirname "$0")/../build/test_logs"
    "$0" "$@" 2>&1 | tee "$(dirname "$0")/../build/test_logs/ludus_tessera.log"
    exit "${PIPESTATUS[0]}"
fi

# ludus_tessera/compile_probationes.sh - Probationes glutini tesserae
# (modulus 013; project-specs/ludus-tessera-plan.md) compilare et
# currere
#
# Usage:
#   ./compile_probationes.sh            # omnes probationes
#   ./compile_probationes.sh fumus      # substring filter
#
# Exemplar saltuarii, sed tessera per FONTES (A2, 2026-10-03), ut
# musivum, folium, effigies: ludus_tessera cliens monorepositorii est,
# non hospes amalgamatis (saltuarius id probat). Pars pura musivi
# (musivum_pingere: cellulae tessellationis -> tessera) iterum
# adhibetur. API publica tesserae = mos, non clavus. ludus
# (dispensator, figurae, tessellatio, rivus, terminalis) ex lib/.
# Suita sine capite: pons memoriae; terminalis verus solum aspectu
# Frani probatur.

set -u

LT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$LT_DIR/.." && pwd)"
BUILD_DIR="$LT_DIR/build"
# SERA cursoris (tools/sera.sh): cursus duo eiusdem suitae obiecta
# eadem scriberent; exspectatio ad SERA_TECTUM, deinde exitus 2.
mkdir -p "$BUILD_DIR"
source "$RADIX_DIR/tools/sera.sh"
sera_capere "$BUILD_DIR/cursor.sera" || exit 2

# vexilla: tools/vexilla.sh (una sedes)
source "$RADIX_DIR/tools/vexilla.sh"
# HOSPES (tools/hospes.sh): variantes fontium, inodi, nuclei per hospitem
source "$RADIX_DIR/tools/hospes.sh"
declare -a GCC_FLAGS=("${VEXILLA_C89[@]}")

declare -a INCLUDE_FLAGS=(
    "-I$RADIX_DIR/include"
    "-I$RADIX_DIR/materia/fontes"
    "-I$RADIX_DIR/xml/fontes"
    "-I$RADIX_DIR/tessera/fontes"
    "-I$RADIX_DIR/tessera/instrumenta/musivum"
    "-I$LT_DIR/fontes"
    "-I$LT_DIR/probationes"
    "-I$RADIX_DIR/html/fontes"
    "-I$RADIX_DIR/materia/fontes"
    # A3: ludus_toy.h (applicatio ludicra probationum radicis)
    "-I$RADIX_DIR/probationes"
)

# Bibliothecae radicis (lista manualis ut tessera et saltuarius):
# clausura tesserae (fontes) + tessellatio + terminalis (pons, A1)
declare -a RADIX_FONTES=(
    "piscina"
    "chorda"
    "chorda_aedificator"
    "credo"
    "memoria_processus_macos"   # credo memoria T2 (2026-10-19)
    "xar"
    "utf8"
    "runae"
    "runae_tabulae"
    "series_terminalis"
    "eventus_cauda"
    "claves_physicae"
    "interpres_terminalis"
    "rivus_terminalis"
    "stilus_terminalis"
    "terminalis_posix"
    "quadrans"
    "dithering"
    "dithering_exemplaria"
    "dithering_exemplaria_fontes"  # fontes communes (velox T2)
    "imago"
    "imago_opus"
    # imago T12 (2026-12-01): imago.c ad decodificatores domus mittit
    # (stb deletum)
    "imago_forma"
    "imago_jpeg"
    "imago_png_lector"
    "color"
    "delineare"
    "exemplaria"
    "delineare_mandata"
    "fenestra_textus"
    "fons"
    "friatio"
    "internamentum"
    "mandatum"
    "modulus"
    "selectio"
    "stml"
    "tabula_dispersa"
    "tessellatio"
    "thema"
    # A3: ludus (dispensator et clausura eius) + horologium
    "actio"
    "componens"
    "dispensator"
    "figura"
    "insula"
    "motus"
    "derivare"
    "destinatio"
    "fenestra_tempus_macos"
    "canon"
    "stml_macros"
    "similitudo"
    # A4: pictor (compositio communis + documentum in volumine) et
    # iteratio per terminalem (codificator, manus)
    "pictor_applicatio"
    "pictor_actiones"
    "pictor_componentia"
    "pictor_documentum"
    "flatura"          # pictor-strata L2: checkpoints deflati
    "organum"          # status S2: canon et domini ex manifesto
    "organum_canon"
    "conservatio"      # status S3: systema persistentiae
    "relatio"          # status S5b: systema relationum
    "dimissio"         # status S5c: systema dimissionis
    "organum_montatio" # status S6: organum in ramo montare
    "organa_infixa"    # status S7c-1: manifesta infixa (GENERATUM)
    "agenda"           # agenda-plan A1: documentum agendae
    "recursus"         # pensa K1: schedulae naturales
    "pensa"            # pensa K3: index cotidianus (calendarium)
    "rubrica"          # nomenclator-plan P1a: rubricae communes
    "personae"         # nomenclator-plan P1b: documentum contactuum
    "nomenclator"      # nomenclator-plan P2: index contactuum in vico
    "kalendarium"      # agenda-plan A2: calendarium in vico
    "conspectus"       # proiectiones D4a: exemplaria visus (calendarium)
    "conspectus_canon" # proiectiones D4a: canon declarationis infixus
    "conspectus_dies"  # proiectiones D4b: conspectus diei
    "conspectus_infixa" # proiectiones D4b: declarationes infixae
    "indagatio"        # genera-datorum D5: quaestio per textum plenum
    "indagatio_genera" # D5 S2: genera quaerenda domus
    "chronica_eventus" # chronica C1: eventa ex lineis paginae
    "chronica_nomina" # chronica C5a: declarationes personarum, locorum
    "chronica_fontes" # chronica C2: eventa librorum in tabulam
    "chronica"        # chronica C3: latus tabulae temporum
    "indagatio_visus"  # D5 S3b: latus indagationis in vico ($search)
    "elenchus"         # agenda-plan M2b: menu contextuale (calendarium)
    "membrum__album"   # nomenclator-plan U1: index paginatus (calendarium)
    "membrum__praecepta" # nomenclator-plan U2: tabula praeceptorum
    "membrum__prompta" # nomenclator-plan U3: linea promptae
    "membrum__elenchi" # nomenclator-plan U4: menu hospitis
    "membrum__charta"  # nomenclator-plan U5: charta notarum
    "fasti_fontes"     # nomenclator-plan P6: fontes dierum
    "calendarium_liturgicum" # A2b: figurae calendarii (dies liturgici)
    "sanctorale"
    # sancti-plan V1: bibliotheca sanctorum in vico ($saints)
    "sancti"
    "sancti_canon"
    "sancti_visus"
    # negotia-plan T3: negotia in vico ($projects)
    "negotia"
    "negotia_visus"
    "adumbratio"       # negotia-paginae T3: pagina adumbrationis
    "imago_png"        # adumbratio: PNG (bin/negotia png)
    # lector L3: liber EPUB in vico (bibliotheca, paginae)
    "lector"
    "lector_bibliotheca"
    "lector_paginae"
    "codex"
    "sarcina"
    "excerptum"         # codex -> xml/fontes (2026-10-30): materia_pictor
    "html_lexema"
    "entitates_html"
    "entitates_html_tabula"
    "sententia_fissio"
    "semita"
    "quaerere"
    "iter_directoria"
    "via"
    "paginarium"
    # colloquia-plan T4a: centrum admonitionum in vico
    "admonitiones_visus"
    "admonitiones_volantes"
    "colloquia_visus"
    "admonitiones"
    "praeconium"
    "colloquia"
    "multiplexor"
    "processus_posix"
    # colloquia-plan T10b: cursus currentes (linea CURRENS)
    "mensura_quaestio"
    # scriba H2: cauda documenti per historia
    "historia"
    "pictor_figurae"
    # B3: pictor_componere disponit per dispositio
    "dispositio"
    # scriba S3: applicatio scribae (pagina vim, documentum textus)
    "scriba_applicatio"
    "scriba_actiones"
    "scriba_componentia"
    "scriba_documentum"
    # vicus-latera S2b: liber paginarum scribae
    "scriba_liber"
    "iussum"
    "scriba_figurae"
    "vim"
    "tabula_characterum"
    "volumen"
    # genera-datorum D2: identitas actuum (hora, machina)
    "hora_hybrida"
    "machina_posix"
    "machina"
    "filum"
    "sigillum"
    "lectiones"
    "json"
    "fasti"
    "moneta"
    "fortuita"   # fons fortuitus systematis (moneta; 2026-12-10)
    "scrinium"
    "codificator_terminalis"
    "manus_ludus"
    # insula-rami T4: hospes (vicus) et compositio eius
    "vicus"
    "vicus_applicatio"
    "reactor"         # vicus quies T6: fossae laterum in reactore
    "fossa_posix"   # reactor per fossa.h (porta Windows, 2026-12-11)
    "specula_macos"   # vicus quies T6c: specula libri praeconii
    "aetherophonum"   # sonus S5c: latus theremin (sine sono: porta)
    "antiphonale"     # gabc pars II P6: latus cantus gabc
    "gabc_visus"      # psalterium T2: visus cantus ex antiphonale extractus
    "gabc"
    "gabc_compositio"
    "gabc_pictura"
    "neumae_ductae"    "gabc_carmen"     # gabc pars II P7: textus carminis (porta legit)
    # statuae-plan T9: latus statuarum ($models) et quae trahit
    "statuae"
    "statuae_quadrum"
    "statuae_repositorium"
    "statua"
    "statua_glb"
    "statua_mensura"      # origin/main 4d64e4a72
    "statua_pictura"
    "stereometria"
    "membrum__delectus"
    "dithering_ordinatum"
    "dithering_exemplaria_velox"
    "dithering_exemplaria_tabulae"
    # mundus-plan T10: latus mundi ($world) et quae trahit
    "mundus_latus"
    "tormentum"           # iactus (mundus_latus vocat; origin/main ddcf84bd5)
    "tormentum_lusor"     # origin/main 4d64e4a72: lusor et iactus extracti
    "mundus_lusor"
    "mundus_forma"
    "mundus_oculi_situs"
    "mundus_pictura"
    "mundus_oculus"
    "clavis_brevitatis"   # Ctrl pro Cmd (schirmata, pictor_actiones)
    "mundus"
    "mundus_solum"
    # ostium-plan T3: ostia loci (signum "[E]" lateris mundi)
    "mundus_ostia"
    # graphis-plan T8: latus scaenae ($scene) et quae trahit
    "scaena_latus"
    "scaena_repositorium"
    "scaena"
    "scaena_titulus"      # origin/main 4d64e4a72
    "graphis"
    "graphis_lumen"
    "psalterium"      # psalterium T7: latus psalmorum ($psalterium)
    "psalterium_infixum"
    "psalmodia"
    "psalmodia_tabula"
    "syllabae_latinae"
    "toni_psalmorum_infixum"
# aemulator A3: reditus (tessera -> octeti -> aemulator)
    "aemulator"
    "sors"
    # vicus-latera S1c: terminale genus vici (tabula t1 ordinaria)
    "terminale"
    "aemulator_hospes"
    "pseudoterminale"
    "pseudoterminale_posix"
    "glyphae_ductae"
    # navigator N3.2: latus navigatoris in vico ($nav) - bibliotheca,
    # paginae, adaptator Vicipaediae (arbor HTML: sectio 2c)
    "navigator"
    "navigator_bibliotheca"
    "navigator_paginae"
    "vicipaedia"
    "articulus"
    "uri"
    "url"
    "navigator_petitio" # N3.3: petitio in reactore vici
    # N3.3: clausura petitionis HTTPS (http_vocatio, nomina, tcp, TLS
    # 1.2/1.3 super BearSSL, fiducia) - variantes posix (C pura; ita
    # suitae TLS etiam sub Linux currunt)
    "fiducia_der"
    "fiducia_diffisa_tabula" # N3.3: tabula (data, non functio)
    "fiducia_diffisa"
    "tls13_clavis"
    "tls13_nuntii"
    "aead"           # arca-plan-1 T1: tls13_recordum eo utitur
    "tls13_recordum"
    "fiducia_posix"
    "fiducia_catena"
    "tls13"
    "tls_bearssl"
    "tls_securetransport_posix"
    "tls_tls13"
    "nomina"
    "nomina_posix"
    "tcp_posix"
    "tls"
    "http"
    "http_vocatio"
)
# Extra macOS: variantes posix. Variantes macOS capita Apple
# includunt; nomina solum mutantur (suffixum _macos -> _posix).
if [ "$HOSPES" != "macos" ]; then
    RADIX_FONTES=("${RADIX_FONTES[@]/%_macos/_posix}")
fi

FILTER="${1:-}"

# NORMALIZATIO FILTRI (exemplar radicis): 'x/probatio_y.c' -> 'probatio_y'
if [ -n "$FILTER" ]; then
    FILTRUM_DATUM="$FILTER"
    FILTER="${FILTER##*/}"
    FILTER="${FILTER%.c}"
    if [ "$FILTER" != "$FILTRUM_DATUM" ]; then
        echo "compile_probationes: filtrum '$FILTRUM_DATUM' -> '$FILTER'" >&2
    fi
fi

# PER COMPILATOREM (budget B1 E3, 2026-10-30): obiecta bibliothecarum,
# tesserae et fontium per bin/compilator --plures (thesaurus contenti:
# clavis = cwd + argumenta + octeti fontis et capitum quae depfile
# nominat). Olim clang per obiectum cum regula 'caput recentissimum':
# caput tactum sine mutatione ~CL obiecta recompilabat, caput mutatum
# quod regula non videbat obiectum stalum relinquebat. Obiectum
# identicum non rescribitur. Partes parallelae ut compile_tests.sh
# radicis (E8): lineae in gyrum per FILA partes.
source "$RADIX_DIR/tools/cursor_communis.sh"
cursor_instrumenta_parare || exit 1
VOCATIONES="$BUILD_DIR/bibliothecae.vocationes"
: > "$VOCATIONES"
_vocationem_addere () {   # <fons absolutus> <obiectum>
    echo "${GCC_FLAGS[*]} ${INCLUDE_FLAGS[*]} -c $1 -o $2" >> "$VOCATIONES"
}
_vocationes_compilare () {
    local fila numerus pars rc=0
    local -a natos=()
    fila="${LUDUS_TESSERA_FILA:-$(hospes_nuclei)}"
    numerus=$(grep -c . "$VOCATIONES")
    if [ "$fila" -gt 1 ] && [ "$numerus" -gt "$fila" ]; then
        rm -f "$VOCATIONES".pars.*
        awk -v n="$fila" -v f="$VOCATIONES.pars" \
            '{ print > (f "." (NR % n)) }' "$VOCATIONES"
        for pars in "$VOCATIONES".pars.*; do
            "$COMPILATOR" --plures "$pars" 2>&1 &
            natos+=($!)
        done
        for pars in "${natos[@]}"; do
            wait "$pars" || rc=1
        done
        rm -f "$VOCATIONES".pars.*
    else
        "$COMPILATOR" --plures "$VOCATIONES" 2>&1 || rc=1
    fi
    return $rc
}

# ---- 1. dependency objects ----
obj_files=""
for f in "${RADIX_FONTES[@]}"; do
    _vocationem_addere "$RADIX_DIR/lib/$f.c" "$BUILD_DIR/$f.o"
    obj_files="$obj_files $BUILD_DIR/$f.o"
done

# ---- 1b. clientes materiae: codex legit per xml/fontes (2026-10-30;
#          clausura: bin/aedilis lib/codex.c --partes) ----
for src in materia/fontes/materia_lexicon materia/fontes/materia_token \
           materia/fontes/materia_nodus materia/fontes/materia_arbor \
           materia/fontes/materia_arbor_aequalitas \
           materia/fontes/materia_pictor materia/fontes/materia_diagnostica \
           materia/fontes/materia_annotationes \
           materia/fontes/materia_exemplaria materia/fontes/materia_excusatio \
           xml/fontes/xml_registrum_coctum xml/fontes/xml_lexicon \
           xml/fontes/xml_nomina xml/fontes/xml_lector xml/fontes/xml_arbor \
           xml/fontes/xml_coctum xml/fontes/xml_documentum; do
    base="${src##*/}"
    _vocationem_addere "$RADIX_DIR/$src.c" "$BUILD_DIR/$base.o"
    obj_files="$obj_files $BUILD_DIR/$base.o"
done

# ---- 2. tessera (fontes) + pars pura musivi ----
for src in "$RADIX_DIR"/tessera/fontes/*.c \
           "$RADIX_DIR/tessera/instrumenta/musivum/musivum_pictura.c"; do
    base="${src##*/}"; base="${base%.c}"
    _vocationem_addere "$src" "$BUILD_DIR/tessera_$base.o"
    obj_files="$obj_files $BUILD_DIR/tessera_$base.o"
done

# ---- 2c. arbor HTML (navigator N3.2: vicipaedia) + materia quae 1b
#          non tenet (coctor, scribere, sedes) ----
for src in "$RADIX_DIR"/html/fontes/*.c \
           "$RADIX_DIR/materia/fontes/materia_coctor.c" \
           "$RADIX_DIR/materia/fontes/materia_scribere.c" \
           "$RADIX_DIR/materia/fontes/materia_sedes.c"; do
    base="${src##*/}"; base="${base%.c}"
    _vocationem_addere "$src" "$BUILD_DIR/arbor_$base.o"
    obj_files="$obj_files $BUILD_DIR/arbor_$base.o"
done
# VENDICATA PER THESAURUM (budget B1 E7, 2026-10-28): fontes magni
# communes (vendor/sqlite3.c ~IX.V MB, silva/amalgama/silva.c ~V MB) per
# bin/compilator EX RADICE, argumentis iisdem ac compile_tests.sh: clavis
# (cwd + argumenta sine -o + octeti fontis et capitum) congruit, ergo
# obiectum radicis (aut suitae prioris) ex thesauro sumitur - in frigida
# compilatio una pro IV. Compilator absens -> clang ipse.
_vendicatum_compilare () {   # <obiectum> <argumenta clang, fons RADICI relativus>
    local obiectum="$1"
    shift
    if [ -x "$RADIX_DIR/bin/compilator" ]; then
        ( cd "$RADIX_DIR" && bin/compilator "$@" -o "$obiectum" )
    else
        ( cd "$RADIX_DIR" && clang "$@" -o "$obiectum" )
    fi
}

# ---- 2b. vendicata (A4: volumen -> scrinium -> sqlite): obiectum
#          RELAXATUM, vexilla eadem ac compile_tests.sh radicis ----
src="$RADIX_DIR/vendor/sqlite3.c"
obj="$BUILD_DIR/vendor_sqlite3.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ]; then
    echo "  [vendicatum] sqlite3.c"
    if ! _vendicatum_compilare "$obj" -O2 -DSQLITE_ENABLE_FTS5 -DSQLITE_THREADSAFE=0 \
            -DSQLITE_DQS=0 -DSQLITE_DEFAULT_MEMSTATUS=0 \
            -DSQLITE_OMIT_LOAD_EXTENSION -DSQLITE_OMIT_DEPRECATED \
            -DSQLITE_DEFAULT_WAL_SYNCHRONOUS=1 -c vendor/sqlite3.c; then
        echo "FRACTA: sqlite3.c" ; exit 1
    fi
fi
obj_files="$obj_files $obj"

# ---- 2d. BearSSL vendicata (navigator N3.3: petitio HTTPS in vico) -
#          RELAXATUM ut compile_tests.sh radicis ----
src="$RADIX_DIR/vendor/bearssl_amalgama.c"
obj="$BUILD_DIR/vendor_bearssl_amalgama.o"
if [ ! -f "$obj" ] || ! [ "$obj" -nt "$src" ]; then
    echo "  [vendicatum] bearssl_amalgama.c"
    if ! clang -O2 -I"$RADIX_DIR/vendor" -c "$src" -o "$obj"; then
        echo "FRACTA: bearssl_amalgama.c" ; exit 1
    fi
fi
obj_files="$obj_files $obj"

# ---- 3. fontes ludus_tessera ----
shopt -s nullglob
for src in "$LT_DIR"/fontes/*.c; do
    base="${src##*/}"; base="${base%.c}"
    _vocationem_addere "$src" "$BUILD_DIR/$base.o"
    obj_files="$obj_files $BUILD_DIR/$base.o"
done
shopt -u nullglob
ante="$(hospes_inodi "$BUILD_DIR"/*.o)"
if ! _vocationes_compilare; then
    echo "FRACTA: bibliothecae (fons a clang supra nominatus)" ; exit 1
fi
post="$(hospes_inodi "$BUILD_DIR"/*.o)"
echo "  obiecta: $(grep -c . "$VOCATIONES") per bin/compilator, $(comm -13 <(echo "$ante" | sort) <(echo "$post" | sort) | grep -c .) mutata"
shopt -s nullglob

# ---- 4. discover, compile, run probationes ----
total=0 ; passed=0 ; failed_names=""
for test_file in "$LT_DIR"/probationes/probatio_*.c; do
    name="$(basename "$test_file" .c)"
    if [ -n "$FILTER" ] && [[ "$name" != *"$FILTER"* ]]; then
        continue
    fi
    total=$((total + 1))
    bin="$BUILD_DIR/$name"
    echo ""
    echo "=== $name ==="
    # shellcheck disable=SC2086
    # HOSPES_MATHEMATICA: -lm extra macOS, in macOS vacuum
    if ! clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "$test_file" $obj_files $HOSPES_MATHEMATICA -o "$bin"; then
        echo "FRACTA (compilatio): $name"
        failed_names="$failed_names $name"
        continue
    fi
    if RHUBARB_RADIX="$RADIX_DIR" "$bin"; then
        passed=$((passed + 1))
    else
        failed_names="$failed_names $name"
    fi
done
shopt -u nullglob

echo ""
echo "========================================"
echo "LUDUS_TESSERA PROBATIONES: $passed/$total praeteritae"
if [ -n "$failed_names" ]; then
    echo "FRACTAE:$failed_names"
    exit 1
fi

# NULLA probatio cursa = error operantis, NON successus - exitus II
# (contractus 0/1/2, vide compile_tests.sh radicis).
if [ "$total" -eq 0 ]; then
    echo "NULLA PROBATIO CURSA (filtrum sine paribus?) - exitus II"
    exit 2
fi

# canalis excubitoris remotus (budget B1 E3): obiecta per compilatorem
# (clavis contenti) - mtime iudicium excubitoris superfluum et mendax
# (obiectum identicum non rescribitur, ergo post caput tactum 'STALA'
# falso clamabat et graphum ~XL s renovabat), ut in compile_tests.sh
exit 0
