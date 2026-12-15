#!/bin/bash

# Effusio cursus ULTIMI semper in plagulam scripta (stdout +
# stderr ambo) - visibilis etiam si fistulam paravimus male.
# Involucrum se-ipsum-exsequens: cursus verus filius per tee
# fluit, ergo plagula INTEGRA est cum promptum redit (nulla
# certatio effusionis), et codex exitus per PIPESTATUS servatur
# (contractus 0/1/2 intactus: 2 = NIHIL cucurrit). Invocatio
# quaevis plagulam obruit - cursus ultimus vincit. Schema:
# build/test_logs/<cursor>.log, cursor quisque suam (radix,
# silva, officina, gesta, saltuarius, tessera, linux).
# <porta titulus="radix" tegit="aedificatio.stml probationes/* tools/compile_tests_fontes_generare.sh" currit="tools/compilator.c tools/fabrica.c" translatio="numquam"/>
if [ -z "${COMPILE_TESTS_EFFUSIO:-}" ]; then
    export COMPILE_TESTS_EFFUSIO=1
    mkdir -p "$(dirname "$0")/build/test_logs"
    "$0" "$@" 2>&1 | tee "$(dirname "$0")/build/test_logs/radix.log"
    exit "${PIPESTATUS[0]}"
fi

# Compiler flags (same strict settings as compile_chorda.sh)
# vexilla: tools/vexilla.sh (una sedes; LVII copiae olim, 2026-09-02)
source "$(dirname "$0")/tools/vexilla.sh"
declare -a GCC_FLAGS=("${VEXILLA_C89[@]}")

# Include paths: aedilis.stml <inclusa> per vexilla_radices (cursores ad
# gradus T6) - EAEDEM ac gradus probationes_radicis. Olim SUBSET manu
# (VIII ex XXXII; radix quaeque nova manu addenda - crusta/fontes
# 2026-10-10, toml/fontes 2026-09-28).
vexilla_radices "" || { echo "FRACTA: radices inclusae (bin/aedilis --radices)"; exit 1; }
declare -a INCLUDE_FLAGS=("${RADICES_C89[@]}")
# operariis (bash -c): tabula non exportatur - linea
export INCLUDE_LINEA="${INCLUDE_FLAGS[*]}"

# Fontes obiectorum (SOURCE_FILES + OBJC_SOURCES): GENERATI ab
# aedile - unio clausurarum omnium principalium suite. Via media:
# structura necte-omnia intacta, listae solae derivatae.
# Regeneratio: ./tools/compile_tests_fontes_generare.sh
source "$(dirname "$0")/compile_tests_fontes_generata.sh"

# Vendored sources (compiled RELAXED in their own objects - treat
# like libc; tabularium-gradus.md phase A). Flags decided at vendor
# time: FTS5 ON (full-text search), THREADSAFE=0 (single-writer
# house law), DQS=0 (no double-quoted strings), no loadable
# extensions, no deprecated API.
declare -a VENDOR_SOURCES=(
    "vendor/sqlite3.c"
    "vendor/bearssl_amalgama.c"
)
declare -a VENDOR_FLAGS=(
    "-O2"
    "-DSQLITE_ENABLE_FTS5"
    "-DSQLITE_THREADSAFE=0"
    "-DSQLITE_DQS=0"
    "-DSQLITE_DEFAULT_MEMSTATUS=0"
    "-DSQLITE_OMIT_LOAD_EXTENSION"
    "-DSQLITE_OMIT_DEPRECATED"
    "-DSQLITE_DEFAULT_WAL_SYNCHRONOUS=1"
)

# Apps quae fontem proprium portant (speculum): "titulus:plagula".
# Generatio in build/speculum/<titulus>/ - regeneratur per fabricam,
# numquam commissa (spec: project-specs/speculum-spec-v2.md).
declare -a SPECULUM_APPS=(
    "hospes:probationes/probatio_vitrea_hospes.c"
)

# Build directory for object files
BUILD_DIR="build"
# CURSOR COMMUNIS (tools/cursor_communis.sh): bin/compilator, thesaurus,
# mandata compilationis in build/clausurae/mandata.tsv (oraculum
# tools/cursoris_oraculum.sh compile_tests.sh). Viae RELATIVAE manent
# (cwd = radix): -g eas infigit, obiecta cursori veteri octetim aequalia.
RADIX_DIR="$(cd "$(dirname "$0")" && pwd)"
source "$RADIX_DIR/tools/cursor_communis.sh"
# tempus et intervalla: bin/ferramenta horologium (instrumentum
# domus; olim perl -MTime::HiRes et bc). Functiones hor_* exportantur, ergo operarii
# (bash -c) eas vident.
source "$RADIX_DIR/tools/horologium.sh"
# HOSPES (tools/hospes.sh): vexilla nexus systematis, forma archivi,
# nuclei, inodi - quae olim hic ut macOS directe scripta erant.
# Gradus qui instrumenta Apple vocant (osascript, CoreImage) et
# applicationes GUI extra macOS NOMINATIM praetermittuntur.
source "$RADIX_DIR/tools/hospes.sh"
# SERA cursoris (tools/sera.sh, 2026-09-07): vide sub-cursores; via
# absoluta ut involucra et pythonica (SERA_TENTA) eandem videant.
mkdir -p "$BUILD_DIR"
source "$(dirname "$0")/tools/sera.sh"
sera_capere "$(pwd)/$BUILD_DIR/cursor.sera" || exit 2

# Color codes
RED="\033[31m"
GREEN="\033[32m"
BLUE="\033[34m"
YELLOW="\033[33m"
RESET="\033[0m"

# Filter pattern (e.g., "stml" to run only probatio_stml.c)
FILTER=""

# Test results
TESTS_TOTAL=0
TESTS_PASSED=0
TESTS_FAILED=0
FAILED_TESTS=""

# Timing
START_TIME=0
TOTAL_START_TIME=$(hor_nunc)
TEST_TIMES_FILE=$(mktemp)
COMPILE_TIMES_FILE=$(mktemp)

# ==================================================
# MENSURA (metra) - OPTIONALIA, suitam numquam frangunt
# ==================================================
# Porta probationum verdictum suum servat: instrumentum metiens quod
# suitam frangere posset peius est quam nullum. Ergo omnis vocatio
# mensoris '|| true' fert et defectus tacet.
# MENSOR_TACET=1 metra omnino claudit.
MENSOR=""
# in arbore FRIGIDA (clone recenti) bin/mensor nondum structum:
# MENSOR_BINARIUM a vocante datum (tools/frigida_probare.sh, 2026-10-22)
_MENSOR_VIA="./bin/mensor"
if [ ! -x "$_MENSOR_VIA" ] && [ -x "${MENSOR_BINARIUM:-}" ]; then
    _MENSOR_VIA="$MENSOR_BINARIUM"
fi
if [ -z "${MENSOR_TACET:-}" ] && [ -x "$_MENSOR_VIA" ]; then
    if eval "$("$_MENSOR_VIA" sessio 2>/dev/null)" 2>/dev/null; then
        MENSOR="$_MENSOR_VIA"
    fi
fi

# mensura_addere <titulus> <valor> <unitas> [parens]
mensura_addere() {
    [ -n "$MENSOR" ] || return 0
    if [ -n "${4:-}" ]; then
        "$MENSOR" addere -titulus "$1" -valor "$2" -unitas "$3" \
            -parens "$4" >/dev/null 2>&1 || true
    else
        "$MENSOR" addere -titulus "$1" -valor "$2" -unitas "$3" \
            >/dev/null 2>&1 || true
    fi
}

# mensura_nodus <titulus> <valor> <unitas> [parens] -> clavem imprimit
# (nodus qui filias habebit; clavis eius parens earum fit)
mensura_nodus() {
    [ -n "$MENSOR" ] || { echo ""; return 0; }
    if [ -n "${4:-}" ]; then
        "$MENSOR" addere -titulus "$1" -valor "$2" -unitas "$3" \
            -parens "$4" -id 2>/dev/null || echo ""
    else
        "$MENSOR" addere -titulus "$1" -valor "$2" -unitas "$3" \
            -id 2>/dev/null || echo ""
    fi
}

# GUI app results
GUI_APPS_BUILT=0
GUI_APPS_FAILED=0
FAILED_GUI_APPS=""

# obiecta bibliothecarum hoc cursu mutata? (compile_libraries)
LIBS_COMPILED=0

# Compile all library source files to object files
compile_libraries() {
    local mutata
    local src_file
    local obj_file
    local obj_name

    # Create build directory
    mkdir -p "$BUILD_DIR"

    # AMALGAMATA COMMISSA: adhuc compilant? (< I sec.)
    # Amalgamata artificia GENERATA et COMMISSA sunt quae suite
    # ordinaria numquam tangebat - unde per menses rumpi poterant
    # tacite. Haec porta putredinem ARTIFICII capit (corruptio
    # manualis, fructus fractus commissus, caput manu scriptum a
    # corpore divergens). Semitam REGENERATIONIS NON capit: vide
    # tools/amalgamata_probare.sh pro discrimine, quod momenti est.
    # Extra macOS PRAETERMISSA: amalgamata commissa variantes macOS
    # continent (indices eorum nondum per hospitem scripti).
    if [ "$HOSPES" != "macos" ]; then
        echo -e "${YELLOW}amalgamata commissa: PRAETERMISSA ($HOSPES; artificia macOS)${RESET}"
    elif [ -x tools/amalgamata_probare.sh ]; then
        if ! tools/amalgamata_probare.sh > "$BUILD_DIR/amalgamata.txt" 2>&1; then
            echo -e "${RED}AMALGAMATA FRACTA:${RESET}"
            head -12 "$BUILD_DIR/amalgamata.txt"
            exit 1
        fi
    fi

    # PER THESAURUM (migratio ad compilatorem W0ZBW, gradus IV): omne
    # obiectum per bin/compilator - clavis = argumenta + octeti fontis
    # et capitum quae depfile nominat, ergo regulae mtime (fons
    # recentior, caput recentissimum) et canalis excubitoris superflua
    # fiunt. Olim caput tactum sine mutatione omnia recompilabat, et
    # caput mutatum quod regula non videbat obiectum stalum relinquebat.
    # Obiectum identicum NON rescribitur: inodi ante et post comparati
    # = obiecta hoc cursu mutata (LIBS_COMPILED, metrum frigidi).
    #
    # PROCESSU UNO (bin/compilator --plures, 2026-10-23): linea quaeque
    # vocatio integra (viae et vexilla sine spatiis); thesaurus,
    # identitas clang et capita communia SEMEL per processum. Olim xargs
    # -P FILA, processus per vocationem (~XXII ms): CCCLII hits 1.8-2.2 s
    # parallele, nunc ~0.3 s seriatim. Fractum: clang ipse fontem
    # nominat; lineae omnes curruntur, exitus I si qua fracta.
    cursor_instrumenta_parare || return 1
    : > "$CLAUSURAE_DIR/mandata.tsv"
    local ante post numerus vocationes
    vocationes="$CLAUSURAE_DIR/bibliothecae.vocationes"
    : > "$vocationes"
    ante="$(hospes_inodi "$BUILD_DIR"/*.o)"

    for src_file in "${SOURCE_FILES[@]}" "${OBJC_SOURCES[@]}"; do
        obj_name="${src_file##*/}"
        obj_file="$BUILD_DIR/${obj_name%.*}.o"
        printf '%s\t%s\n' "$obj_file" "${GCC_FLAGS[*]} ${INCLUDE_FLAGS[*]} -c $src_file" \
            >> "$CLAUSURAE_DIR/mandata.tsv"
        echo "${GCC_FLAGS[*]} ${INCLUDE_FLAGS[*]} -c $src_file -o $obj_file" >> "$vocationes"
    done
    # vendored: vexilla laxa (VENDOR_FLAGS), sine GCC_FLAGS et -I
    for vend_file in "${VENDOR_SOURCES[@]}"; do
        obj_name="${vend_file##*/}"
        obj_file="$BUILD_DIR/${obj_name%.c}.o"
        printf '%s\t%s\n' "$obj_file" "${VENDOR_FLAGS[*]} -c $vend_file" \
            >> "$CLAUSURAE_DIR/mandata.tsv"
        echo "${VENDOR_FLAGS[*]} -c $vend_file -o $obj_file" >> "$vocationes"
    done
    numerus=$(grep -c . "$vocationes")

    # PARTES PARALLELAE (budget B1 E8, 2026-10-29): --plures unum
    # processum missas SERIATIM compilat (regressio frigida post
    # 2026-10-23: CDXIV missae ~LXX s). Lineae per FILA partes in
    # gyrum distributae, processus unus per partem (thesaurus communis
    # - ut olim xargs -P). Mensura: frigide 70.5 s -> 29.2 s, calide
    # 0.49 -> 0.29 s (IV fila), obiecta eadem. FILA 1 = processus unus.
    local fila_bib="${FILA:-1}" pars rc_bib=0
    local -a natos=()
    if [ "$fila_bib" -gt 1 ] && [ "$numerus" -gt "$fila_bib" ]; then
        rm -f "$vocationes".pars.*
        awk -v n="$fila_bib" -v f="$vocationes.pars" \
            '{ print > (f "." (NR % n)) }' "$vocationes"
        for pars in "$vocationes".pars.*; do
            "$COMPILATOR" --plures "$pars" 2>&1 &
            natos+=($!)
        done
        for pars in "${natos[@]}"; do
            wait "$pars" || rc_bib=1
        done
        rm -f "$vocationes".pars.*
    else
        "$COMPILATOR" --plures "$vocationes" 2>&1 || rc_bib=1
    fi
    if [ "$rc_bib" -ne 0 ]; then
        echo -e "${RED}✗ FAILED: bibliothecae (fons a clang supra nominatus)${RESET}"
        return 1
    fi

    post="$(hospes_inodi "$BUILD_DIR"/*.o)"
    mutata=$(comm -13 <(echo "$ante" | sort) <(echo "$post" | sort) | grep -c .)
    [ "$mutata" -gt 0 ] && LIBS_COMPILED=1
    echo -e "${BLUE}Bibliothecae: $numerus obiecta per bin/compilator, $mutata mutata${RESET}"
    return 0
}

# Get all object files for linking
# SINE FURCIS (mensura 2026-09-02): vocatur SEMEL PER PROBATIONEM
# (et per instrumentum, per applicationem) et $(basename) per fontem
# CLXV furcas iaciebat = 0.19s per vocationem, ~XXX secunda per
# cursum plenum - morbus idem ac praevolatus retiratus 2026-08-25
# (expansio parametrorum 0.003s, effusum octetim idem).
get_object_files() {
    local obj_files=""
    local src_file
    local obj_name

    for src_file in "${SOURCE_FILES[@]}"; do
        obj_name="${src_file##*/}"
        obj_files="$obj_files $BUILD_DIR/${obj_name%.c}.o"
    done

    # Add Objective-C objects
    for objc_file in "${OBJC_SOURCES[@]}"; do
        obj_name="${objc_file##*/}"
        obj_files="$obj_files $BUILD_DIR/${obj_name%.m}.o"
    done

    # Add vendored objects
    for vend_file in "${VENDOR_SOURCES[@]}"; do
        obj_name="${vend_file##*/}"
        obj_files="$obj_files $BUILD_DIR/${obj_name%.c}.o"
    done

    echo "$obj_files"
}

# NEXUS PER ARCHIVUM (budget B2 G6/J5b, decretum Frani 01M6FQ3GYV,
# 2026-11-02): probatio quaeque olim omnia obiecta (CDXIX) nectebat -
# binarium XVIII MB, ~VIII GB scripti per frigidam. Nunc archivum
# build/probationes/libradix.a semel per cursum; probatio membra sola
# quae vocat trahit (-ObjC: membra Objective-C omnia - categoriae
# hodie nullae, cautio pro futuris). Proprietates bibliothecae TOTIUS
# (nulla globalia duplicata, nulla externa irresoluta), quas nexus
# per probationem obiter probabat, NEXU PLENO UNO servantur:
# principale vacuum cum -Wl,-all_load contra idem archivum. Archivum
# vacuum nexum plenum falso sanum faceret - numerus membrorum contra
# listam obiectorum probatur.
ARCHIVUM_RADICIS="build/probationes/libradix.a"
export ARCHIVUM_RADICIS
nexus_radicis_parare() {
    local obj_files numerus membra
    obj_files="$(get_object_files)"
    mkdir -p build/probationes
    rm -f "$ARCHIVUM_RADICIS"
    # shellcheck disable=SC2086 (obj_files: verba consulto scissa)
    if ! ar rcs "$ARCHIVUM_RADICIS" $obj_files; then
        echo -e "${RED}✗ ARCHIVUM RADICIS FRACTUM (ar)${RESET}"
        return 1
    fi
    numerus=$(echo $obj_files | wc -w | tr -d ' ')
    membra=$(ar t "$ARCHIVUM_RADICIS" | grep -cv '^__\.SYMDEF')
    if [ "$membra" -ne "$numerus" ]; then
        echo -e "${RED}✗ ARCHIVUM RADICIS: $membra membra pro $numerus obiectis${RESET}"
        return 1
    fi
    printf 'int main(void) { return 0; }\n' > build/probationes/nexus_plenus.c
    # Extra macOS nexus plenus NON IUDICAT: bibliothecae quae fenestram
    # et similia vocant ibi symbola irresoluta habent (tergum deest),
    # ergo proprietas bibliothecae totius ibi probari nondum potest.
    # Numerus nominatur, acta servantur; cursus pergit.
    if [ "$HOSPES" != "macos" ]; then
        if clang "${VEXILLA_C89[@]}" -c build/probationes/nexus_plenus.c \
                -o build/probationes/nexus_plenus.o \
           && clang "${VEXILLA_C89[@]}" build/probationes/nexus_plenus.o \
                $(hospes_nexus_totus "$ARCHIVUM_RADICIS") $HOSPES_NEXUS \
                -o build/probationes/nexus_plenus \
                > build/probationes/nexus_plenus.log 2>&1; then
            echo -e "${BLUE}nexus plenus: $numerus obiecta simul nexa (archivum radicis)${RESET}"
        else
            echo -e "${YELLOW}nexus plenus: NON IUDICATUS ($HOSPES): $(grep -c "undefined reference" build/probationes/nexus_plenus.log) relationes irresolutae (build/probationes/nexus_plenus.log)${RESET}"
        fi
        return 0
    fi
    if ! clang "${VEXILLA_C89[@]}" -c build/probationes/nexus_plenus.c \
            -o build/probationes/nexus_plenus.o \
       || ! clang "${VEXILLA_C89[@]}" build/probationes/nexus_plenus.o \
            $(hospes_nexus_totus "$ARCHIVUM_RADICIS") \
            $HOSPES_NEXUS \
            -o build/probationes/nexus_plenus; then
        echo -e "${RED}✗ NEXUS PLENUS FRACTUS: bibliothecae omnes simul non nectuntur (symbola duplicata aut irresoluta supra)${RESET}"
        return 1
    fi
    echo -e "${BLUE}nexus plenus: $numerus obiecta simul nexa (archivum radicis)${RESET}"
    return 0
}

compile_gui_app() {
    local app_file="$1"
    local app_name=$(basename "$app_file" .c)
    local output_binary="bin/$app_name"
    local obj_files

    echo -e "${BLUE}────────────────────────────────────────${RESET}"
    echo -e "${BLUE}Building GUI: $app_name${RESET}"
    echo -e "${BLUE}────────────────────────────────────────${RESET}"

    # Create bin directory if it doesn't exist
    mkdir -p bin

    obj_files=$(get_object_files)

    # Obiecta extra per-app (capsulae speculi non globales)
    case "$app_name" in
        probatio_vitrea_hospes)
            obj_files="$obj_files build/speculum/hospes/capsula_speculi_hospes.o"
            ;;
    esac

    # Compile test file and link with object files
    # -Wno-overlength-strings: GUI apps may have long STML layout strings
    # seorsum ut probationes (dsymutil vitatur)
    if ! clang ${GCC_FLAGS[@]} -Wno-overlength-strings ${INCLUDE_FLAGS[@]} -c "$app_file" -o "build/$app_name.o" 2>&1 \
       || ! clang ${GCC_FLAGS[@]} "build/$app_name.o" $obj_files $HOSPES_NEXUS -o "$output_binary" 2>&1; then
        echo -e "${RED}✗ BUILD FAILED: $app_name${RESET}"
        GUI_APPS_FAILED=$((GUI_APPS_FAILED + 1))
        FAILED_GUI_APPS="$FAILED_GUI_APPS $app_name"
        echo ""
        return 1
    fi

    echo -e "${GREEN}✓ GUI APP BUILT: $app_name (run with: ./$output_binary)${RESET}"
    GUI_APPS_BUILT=$((GUI_APPS_BUILT + 1))

    # Auto-append assets for capsula_caudae tests
    # Look for matching config: probationes/<name>_caudae_assets.toml
    local caudae_config="probationes/${app_name}_caudae_assets.toml"
    if [[ -f "$caudae_config" ]] && [[ -f "bin/capsula_caudae_adiungere" ]]; then
        echo -e "${YELLOW}Appending assets from $caudae_config${RESET}"
        # TEMPORATUR ambo (2026-09-02): appensio et cursus in residuo
        # suitae latebant - LXXIII s invisibilia cum librarium totum
        # appendebatur. Appensio = gradus aedificationis (compilatio),
        # cursus = probatio (cursus): utrumque in compendio et mensura.
        local start_time=$(hor_nunc)
        if ./bin/capsula_caudae_adiungere "$caudae_config" "$output_binary" 2>&1; then
            local end_time=$(hor_nunc)
            local duration=$(hor_differentia "$end_time" "$start_time")
            echo "$duration ${app_name}_caudae_adiungere" >> "$COMPILE_TIMES_FILE"
            echo -e "${GREEN}✓ Assets appended (${duration}s)${RESET}"
            # Run the test after appending
            echo -e "${BLUE}Running $app_name...${RESET}"
            start_time=$(hor_nunc)
            if $output_binary 2>&1; then
                end_time=$(hor_nunc)
                duration=$(hor_differentia "$end_time" "$start_time")
                echo "$duration $app_name" >> "$TEST_TIMES_FILE"
                echo -e "${GREEN}✓ TEST PASSED: $app_name ${YELLOW}(${duration}s)${RESET}"
                TESTS_PASSED=$((TESTS_PASSED + 1))
                TESTS_TOTAL=$((TESTS_TOTAL + 1))
            else
                echo -e "${RED}✗ TEST FAILED: $app_name${RESET}"
                TESTS_FAILED=$((TESTS_FAILED + 1))
                TESTS_TOTAL=$((TESTS_TOTAL + 1))
                FAILED_TESTS="$FAILED_TESTS $app_name"
            fi
        else
            echo -e "${RED}✗ Failed to append assets${RESET}"
        fi
    fi

    echo ""
    return 0
}

compile_and_run_test() {
    local test_file="$1"
    local test_name=$(basename "$test_file" .c)
    # build/probationes/ per arborem (et per clonem umbrae) - olim /tmp/
    # <nomen> FIXUM per usorem: arbores duae aut arbor + clone umbrae
    # eadem binaria superscribebant (01M1JEEZEM, 2026-09-04)
    local output_binary="build/probationes/$test_name"
    local obj_files
    local test_start_time
    local test_end_time
    local test_duration

    TESTS_TOTAL=$((TESTS_TOTAL + 1))

    echo -e "${BLUE}────────────────────────────────────────${RESET}"
    echo -e "${BLUE}Testing: $test_name${RESET}"
    echo -e "${BLUE}────────────────────────────────────────${RESET}"

    # bibliothecae per archivum (nexus_radicis_parare, G6/J5b)
    obj_files=""

    # Obiecta extra per-probatione (capsulae speculi non globales)
    case "$test_name" in
        probatio_speculum_fontium|probatio_speculum)
            obj_files="$obj_files build/speculum/hospes/capsula_speculi_hospes.o"
            ;;
    esac

    # Compile test file and link with object files.
    # COMPILATIO SEORSUM METITUR: test_start_time infra POST
    # compilationem ponitur, ergo sine hoc tempus compilandi -
    # pars maxima suitae - omnino invisibile manet.
    local compilatio_initium
    local compilatio_finis
    mkdir -p build/probationes
    compilatio_initium=$(hor_nunc)
    # COMPILATIO ET NEXUS SEORSUM (2026-09-02): fons + nexus uno
    # vocamine cum -g = clang dsymutil post nexum currit (~0.2 s per
    # probationem, CXLI probationes = XXV s); ex obiecto nexus eum
    # omittit, et lldb per tabulam depurationis obiecta tamen legit.
    if ! _cursor_compilare "$test_file" "$output_binary.o" 2>&1 \
       || ! clang ${GCC_FLAGS[@]} "$output_binary.o" $obj_files $HOSPES_NEXUS_ARCHIVI "$ARCHIVUM_RADICIS" $HOSPES_NEXUS -o "$output_binary" 2>&1; then
        echo -e "${RED}✗ COMPILATION FAILED: $test_name${RESET}"
        TESTS_FAILED=$((TESTS_FAILED + 1))
        FAILED_TESTS="$FAILED_TESTS $test_name"
        echo ""
        return 1
    fi
    compilatio_finis=$(hor_nunc)
    echo "$(hor_differentia "$compilatio_finis" "$compilatio_initium") $test_name" \
        >> "$COMPILE_TIMES_FILE"

    # Run with timing
    test_start_time=$(hor_nunc)

    if [ $DEBUG_MODE -eq 1 ]; then
        echo -e "${YELLOW}Running in lldb batch mode${RESET}"
        lldb -b -o "run" -o "bt" -o "quit" $output_binary
        # In debug mode, don't track pass/fail
        echo ""
        return 0
    fi

    if ! $output_binary 2>&1; then
        test_end_time=$(hor_nunc)
        test_duration=$(hor_differentia "$test_end_time" "$test_start_time")
        echo "$test_duration $test_name" >> "$TEST_TIMES_FILE"
        echo -e "${RED}✗ TEST FAILED: $test_name ${YELLOW}(${test_duration}s)${RESET}"
        TESTS_FAILED=$((TESTS_FAILED + 1))
        FAILED_TESTS="$FAILED_TESTS $test_name"
        echo ""
        return 1
    fi

    test_end_time=$(hor_nunc)
    test_duration=$(hor_differentia "$test_end_time" "$test_start_time")
    echo "$test_duration $test_name" >> "$TEST_TIMES_FILE"
    echo -e "${GREEN}✓ TEST PASSED: $test_name ${YELLOW}(${test_duration}s)${RESET}"
    TESTS_PASSED=$((TESTS_PASSED + 1))
    echo ""
    return 0
}

compile_tool_if_needed() {
    local tool_source="$1"
    local tool_binary="$2"
    local obj_files

    if [ ! -f "$tool_source" ]; then
        return 0
    fi

    # <tolera codex="lint:nt-aequalitas" (>in aequalitate DENUO COMPILAT: cautum iam
    if [ -f "$tool_binary" ] && [ "$tool_binary" -nt "$tool_source" ]; then
        return 0
    fi

    mkdir -p bin
    obj_files=$(get_object_files)

    echo -e "  Compiling tool: $tool_source"
    # Extra macOS: bibliothecae per ARCHIVUM (membra sola quae
    # instrumentum vocat). Nexus omnium obiectorum symbola fenestrae
    # posceret, quae ibi desunt.
    if [ "$HOSPES" != "macos" ]; then
        mkdir -p build/probationes
        rm -f "$ARCHIVUM_RADICIS"
        # shellcheck disable=SC2086 (obj_files: verba consulto scissa)
        if ! ar rcs "$ARCHIVUM_RADICIS" $obj_files \
           || ! clang ${GCC_FLAGS[@]} ${INCLUDE_FLAGS[@]} "$tool_source" "$ARCHIVUM_RADICIS" $HOSPES_NEXUS -o "$tool_binary" 2>&1; then
            echo -e "${RED}✗ FAILED: $tool_source${RESET}"
            return 1
        fi
        return 0
    fi
    if ! clang ${GCC_FLAGS[@]} ${INCLUDE_FLAGS[@]} "$tool_source" $obj_files $HOSPES_NEXUS -o "$tool_binary" 2>&1; then
        echo -e "${RED}✗ FAILED: $tool_source${RESET}"
        return 1
    fi
    return 0
}

run_generare() {
    local gen_files
    local gen_file

    # Construere instrumenta si opus est
    compile_tool_if_needed "tools/generare.c" "bin/generare" || return 1
    compile_tool_if_needed "instrumenta/nuntium_schema_generare.c" "bin/nuntium_schema_generare" || return 1

    if [ ! -f "bin/generare" ]; then
        return 0
    fi

    # Invenire fila probationum quae compilabuntur
    if [ -n "$FILTER" ]; then
        gen_files=$(find probatio probationes -name "probatio_*${FILTER}*.c" -type f 2>/dev/null | sort)
    else
        gen_files=$(find probatio probationes -name "probatio_*.c" -type f 2>/dev/null | sort)
    fi

    if [ -z "$gen_files" ]; then
        return 0
    fi

    # Currere generare solum in filis quae compilabuntur - PER FASCES C
    # (2026-10-23): generare vias multas accipit (positionalia summum
    # CXXVIII, argumenta.h) et ad primam fractam desinit, eam nominans
    # ('terminatur propter fracta in <via>'); olim processus per filum
    # (CCCLXXVII, ~I.VII s portae radicis omni cursu)
    echo -e "${BLUE}Running generare on test files${RESET}"
    local -a gen_lista=()
    while IFS= read -r gen_file; do
        [ -z "$gen_file" ] && continue
        # Saltare probatio_generare.c — continet directivas probationis in literis
        if [[ "$gen_file" == *"probatio_generare.c" ]]; then
            continue
        fi
        gen_lista+=("$gen_file")
    done <<< "$gen_files"
    if [ "${#gen_lista[@]}" -gt 0 ] \
        && ! printf '%s\n' "${gen_lista[@]}" | xargs -n 100 ./bin/generare 2>&1; then
        echo -e "${RED}✗ generare failed (plagula supra nominata)${RESET}"
        return 1
    fi
    echo ""

    return 0
}

run_speculum() {
    local entry
    local titulus
    local app_file
    local app_name
    local stage
    local gen_c
    local gen_o

    compile_tool_if_needed "tools/capsula_generare.c" "bin/capsula_generare" || return 1

    for entry in "${SPECULUM_APPS[@]}"; do
        titulus="${entry%%:*}"
        app_file="${entry#*:}"
        app_name=$(basename "$app_file" .c)

        # Genera solum si app aut probatio speculi in ludo est
        if [ -n "$FILTER" ]; then
            if [[ "$app_name" != *"$FILTER"* ]] && [[ "probatio_speculum_fontium" != *"$FILTER"* ]]; then
                continue
            fi
        fi

        if ! SPECULUM_VEXILLA="${GCC_FLAGS[*]}" \
            tools/speculum_generare.sh "$titulus" "$app_file" "compile_tests.sh"; then
            echo -e "${RED}✗ speculum generatio fracta: $titulus${RESET}"
            return 1
        fi

        # Compila capsulam generatam (obiectum in statione, non in
        # build/ radice - nexus explicitus per-consumptore)
        stage="build/speculum/$titulus"
        gen_c="$stage/capsula_speculi_${titulus}.c"
        gen_o="$stage/capsula_speculi_${titulus}.o"
        if [ ! -f "$gen_o" ] || ! [ "$gen_o" -nt "$gen_c" ]; then
            echo -e "  Compiling (speculum): $gen_c"
            if ! clang -c ${GCC_FLAGS[@]} ${INCLUDE_FLAGS[@]} "$gen_c" -o "$gen_o" 2>&1; then
                echo -e "${RED}✗ FAILED: $gen_c${RESET}"
                return 1
            fi
        fi
    done

    # SYNTAXIS JS - porta ANTE probationes velaminum.
    #
    # CUR OMNINO: haec domus JS scribit quem NULLUS compilator legit -
    # assets velaminum hic, et manus eum ex chordis C concatenat. BIS
    # in duobus diebus vitium syntaxis transiit (manus_focus_ponere:
    # '}' intra litteras JS clausum, ergo obiectum numquam clausum;
    # experimentum laboratorii 0003: paren impar a renominatione), et
    # UTRUMQUE sola applicatio viva cepit. Probationes quae in
    # CONTENTO JS asserta faciunt vitium syntaxis capere
    # structuraliter non possunt.
    #
    # ANTE velamina consulto: plagula prava eas quoque frangit, sed
    # cum nuntio obscuro ('probatio fracta'). Hic causa NOMINATUR.
    # Quattuor gradus sequentes instrumenta Apple vocant (osascript =
    # JavaScriptCore, CoreImage): extra macOS nominatim praetermissi.
    if [ "$HOSPES" != "macos" ]; then
        echo -e "${YELLOW}syntaxis JS, velamina JS, gyrus QR: PRAETERMISSA ($HOSPES; instrumenta Apple)${RESET}"
    fi
    if [ "$HOSPES" = "macos" ] && [ -x "./tools/js_syntaxis.sh" ]; then
        js_plagulae=$(find lib tools apps probationes \
            -name '*.js' -not -path '*/node_modules/*' 2>/dev/null \
            | grep -v '^tools/js_syntaxis.js$' | sort)
        if [ -n "$js_plagulae" ]; then
            if ! ./tools/js_syntaxis.sh -tacite $js_plagulae; then
                echo -e "${RED}✗ syntaxis JS prava (curre:"
                echo -e "  ./tools/js_syntaxis.sh <plagula.js>)${RESET}"
                return 1
            fi
            echo -e "${BLUE}syntaxis JS: omnes plagulae validae${RESET}"
        fi
    fi

    # Probatio velaminis JS sine navigatro (JavaScriptCore/JXA) -
    # porta per codicem exitus (iactus in plagula -> non-zephyrum)
    if [ "$HOSPES" = "macos" ] && [ -f "lib/speculum_assets/probatio_velaminis.js" ]; then
        if ! osascript -l JavaScript lib/speculum_assets/probatio_velaminis.js > /dev/null 2>&1; then
            echo -e "${RED}✗ speculum velamen probatio fracta (curre: osascript -l JavaScript lib/speculum_assets/probatio_velaminis.js)${RESET}"
            return 1
        fi
        echo -e "${BLUE}speculum velamen: probatio JS bona${RESET}"
    fi

    # Velamen fori: logica quae in C non stat (derivatio tituli,
    # aequatio ADDITIVA definitionum viventium, cribrum indicis).
    # Aequatio tacite fallit - optiones non auctae = species nova a
    # machina recusata, et velamen causam non monstrat.
    if [ "$HOSPES" = "macos" ] && [ -f "apps/forum/assets/probatio_fori.js" ]; then
        if ! osascript -l JavaScript apps/forum/assets/probatio_fori.js > /dev/null 2>&1; then
            echo -e "${RED}✗ forum velamen probatio fracta (curre: osascript -l JavaScript apps/forum/assets/probatio_fori.js)${RESET}"
            return 1
        fi
        echo -e "${BLUE}forum velamen: probatio JS bona${RESET}"
    fi

    # Logica mensae: arbiter gestuum (tene/trahe/duplex) + plica JS
    # (speculum plicae C) + filtrum tabularum + derivatio retro -
    # logica.js SINE DOM consulto, ergo probatio synchrona simplex.
    if [ "$HOSPES" = "macos" ] && [ -f "lib/mensa_assets/probatio_mensae.js" ]; then
        if ! osascript -l JavaScript lib/mensa_assets/probatio_mensae.js > /dev/null 2>&1; then
            echo -e "${RED}✗ mensa logica probatio fracta (curre: osascript -l JavaScript lib/mensa_assets/probatio_mensae.js)${RESET}"
            return 1
        fi
        echo -e "${BLUE}mensa logica: probatio JS bona${RESET}"
    fi

    # Oraculum gyri QR: qr.c scribit, CoreImage (decodator alienus)
    # legit. probatio_qr.c FORMAM probat; bits solum hoc probat -
    # bibliotheca V4+ fracta LXVI casus structurales praeteribat.
    # Sub --residua (porta radix) OMISSUM: porta sua 'qr-gyrus' eum
    # currit cum qr aut clausura eius mutatur (2026-10-23, ~IV.VIII s
    # omni commissione olim); cursus plenus (frigida) eum retinet.
    if [ "$HOSPES" = "macos" ] && [ "$RESIDUA_MODE" -eq 0 ] && [ -x "probationes/probatio_qr_gyrus.sh" ]; then
        if ! ./probationes/probatio_qr_gyrus.sh > /dev/null 2>&1; then
            echo -e "${RED}✗ qr gyrus fractus (curre: ./probationes/probatio_qr_gyrus.sh)${RESET}"
            return 1
        fi
        echo -e "${BLUE}qr gyrus: codices legibiles (oraculum CoreImage)${RESET}"
    fi

    return 0
}

# Operarius probationis unius (in bash filio per xargs; ambitus:
# SINGULAE, ARCHIVUM_RADICIS, COMPILATOR, CLAUSURAE_DIR exportata).
# Vexilla ex tools/vexilla.sh iterum fontata (tabulae bash non
# exportantur).
probatio_una() {
    local test_file="$1"
    local name; name=$(basename "$test_file" .c)
    local output_binary="build/probationes/$name"
    local obj_files t0 t1 tc tr rc
    local -a INC
    source "$(dirname "$0")/tools/vexilla.sh" 2>/dev/null || source tools/vexilla.sh
    read -r -a INC <<< "$INCLUDE_LINEA"
    obj_files=""   # bibliothecae per archivum (G6/J5b)
    case "$name" in
        probatio_speculum_fontium|probatio_speculum)
            obj_files="$obj_files build/speculum/hospes/capsula_speculi_hospes.o" ;;
    esac
    mkdir -p build/probationes
    t0=$(hor_nunc)
    # per thesaurum (COMPILATOR, CLAUSURAE_DIR exportata a parente)
    printf '%s\t%s\n' "$output_binary.o" "${VEXILLA_C89[*]} ${INC[*]} -c $test_file" \
        >> "$CLAUSURAE_DIR/mandata.tsv"
    if ! "$COMPILATOR" "${VEXILLA_C89[@]}" "${INC[@]}" -c "$test_file" -o "$output_binary.o" > "$SINGULAE/$name.log" 2>&1 \
       || ! clang "${VEXILLA_C89[@]}" "$output_binary.o" $obj_files $HOSPES_NEXUS_ARCHIVI "$ARCHIVUM_RADICIS" $HOSPES_NEXUS -o "$output_binary" >> "$SINGULAE/$name.log" 2>&1; then
        echo "2 0 0" > "$SINGULAE/$name.res"
        return 0
    fi
    t1=$(hor_nunc)
    tc=$(hor_differentia "$t1" "$t0"); case "$tc" in .*) tc="0$tc" ;; esac
    t0=$t1
    "$output_binary" >> "$SINGULAE/$name.log" 2>&1
    rc=$?
    t1=$(hor_nunc)
    tr=$(hor_differentia "$t1" "$t0"); case "$tr" in .*) tr="0$tr" ;; esac
    echo "$rc $tc $tr" > "$SINGULAE/$name.res"
    return 0
}
export -f probatio_una

run_all_tests() {
    # Compile libraries first
    if ! compile_libraries; then
        echo -e "${RED}Library compilation failed${RESET}"
        return 1
    fi

    # Daemon tabularii SEMEL praestructus: tres probationes (cliens_
    # tabularii, villa_agens, sententiae_horreum) eum CURRUNT, non
    # struunt (fabrica plan 5 T5b; olim quaeque './gesta/tabulariumd.sh
    # -struere' vocabat). Sub fabrica: actio tabulariumd, praecondicio
    # portae aedilis
    if [ -x ./gesta/tabulariumd.sh ]; then
        ./gesta/tabulariumd.sh -struere > /dev/null 2>&1 || true
    fi

    # Run generare directives before compiling tests
    if ! run_generare; then
        echo -e "${RED}generare step failed${RESET}"
        return 1
    fi

    # Genera capsulas speculi (fontes embedded) ante probationes
    if ! run_speculum; then
        echo -e "${RED}speculum step failed${RESET}"
        return 1
    fi

    echo -e "${BLUE}═══════════════════════════════════════${RESET}"
    echo -e "${BLUE}RUNNING ALL TESTS${RESET}"
    echo -e "${BLUE}═══════════════════════════════════════${RESET}"
    echo ""

    # Find all probatio_*.c files, separating GUI apps from regular tests
    local all_files
    if [ -n "$FILTER" ]; then
        all_files=$(find probatio probationes -name "probatio_*${FILTER}*.c" -type f 2>/dev/null | sort)
    else
        all_files=$(find probatio probationes -name "probatio_*.c" -type f 2>/dev/null | sort)
    fi

    if [ -z "$all_files" ]; then
        if [ -n "$FILTER" ]; then
            echo -e "${YELLOW}No test files found matching '$FILTER'${RESET}"
        else
            echo -e "${YELLOW}No test files found${RESET}"
        fi
        return 1
    fi

    # Separate GUI apps from regular tests
    # Also skip benchmark files (run via run_benchmark.sh)
    local gui_apps=""
    local test_files=""

    while IFS= read -r file; do
        # Skip benchmark files - run separately via run_benchmark.sh
        if [[ "$file" == *"_benchmark.c"* ]]; then
            continue
        # Named live-internet exclusions (TLS is client-only - a local
        # fixture cannot serve it). Run on demand:
        #   ./compile_tests.sh -reticularis     (full suite + live tests)
        #   ./compile_tests.sh tls              (explicit filter also runs)
        elif [[ -z "$FILTER" && $RETICULARIS -eq 0 ]] && { [[ "$file" == *"probatio_tls.c"* ]] || [[ "$file" == *"probatio_tcp.c"* ]]; }; then
            echo -e "${YELLOW}RETICULARIS EXCLUSUM: $(basename "$file" .c) (curre: ./compile_tests.sh -reticularis)${RESET}"
            continue
        elif [[ "$file" == *"probatio_fenestra.c"* ]] || [[ "$file" == *"probatio_vitrea.c"* ]] || [[ "$file" == *"probatio_vitrea_tabella.c"* ]] || [[ "$file" == *"probatio_vitrea_hospes.c"* ]] || [[ "$file" == *"probatio_delineare.c"* ]] || [[ "$file" == *"probatio_tempus.c"* ]] || [[ "$file" == *"probatio_pagina.c"* ]] || [[ "$file" == *"probatio_navigator.c"* ]] || [[ "$file" == *"probatio_combinado.c"* ]] || [[ "$file" == *"probatio_gradientum.c"* ]] || [[ "$file" == *"probatio_capsula_caudae.c"* ]] || [[ "$file" == *"probatio_elementa.c"* ]] || [[ "$file" == *"probatio_imago.c"* ]] || [[ "$file" == *"probatio_dithering.c"* ]]; then
            gui_apps="$gui_apps$file"$'\n'
        else
            test_files="$test_files$file"$'\n'
        fi
    done <<< "$all_files"

    # Instrumenta natura SEMEL praestructa (2026-10-02, frigida_probare):
    # probationes quae './tools/natura_struere.sh' ipsae vocant si
    # binarium abest (glossae, quaesitor, canones) in clone recenti
    # parallelae simul struebant ('structor fefellit'). Mos daemonis
    # tabularii supra; praestructio ex probationibus electis derivatur
    # (nulla lista manu). Structor sera sua quoque custoditur.
    if [ -n "$test_files" ] && echo "$test_files" | grep . \
            | xargs grep -l 'natura_struere\.sh' > /dev/null 2>&1; then
        if ! ./tools/natura_struere.sh > /dev/null 2>&1; then
            echo -e "${RED}natura_struere.sh fractus (praestructio probationum natura)${RESET}"
        fi
    fi

    # Compile and run regular tests: PARALLELAE cum FILA > 1 (2026-09-02),
    # seriatim (via vetus, lldb --debug) cum FILA = 1. Operarius
    # probatio_una (exportatus, xargs -P) compilat + nectit + currit
    # probationem unam, acta in build/test_logs/singulae/<nomen>.log,
    # verdictum + tempora in <nomen>.res; parens post fascem acta ORDINE
    # nominum imprimit et tabulas temporum implet. Res communis inter
    # probationes = vitium (aedilis plagulas temporarias fixas habuit).
    # PROBATIONES_FILA=N; ordinarius nuclei performantes.
    if [ -n "$test_files" ] && ! nexus_radicis_parare; then
        TESTS_FAILED=$((TESTS_FAILED + 1))
        FAILED_TESTS="$FAILED_TESTS nexus_plenus"
        return 1
    fi
    if [ -n "$test_files" ]; then
        if [ "$FILA" -le 1 ] || [ $DEBUG_MODE -eq 1 ]; then
            while IFS= read -r test_file; do
                [ -z "$test_file" ] && continue
                compile_and_run_test "$test_file"
            done <<< "$test_files"
        else
            local murus_t0 murus_t1 name rc tc tr
            SINGULAE="build/test_logs/singulae"
            rm -rf "$SINGULAE"; mkdir -p "$SINGULAE"
            export SINGULAE COMPILATOR CLAUSURAE_DIR
            echo -e "${BLUE}probationes parallelae: $(echo "$test_files" | grep -c .) per $FILA fila${RESET}"
            murus_t0=$(hor_nunc)
            echo "$test_files" | grep . | xargs -P "$FILA" -I{} bash -c 'probatio_una "$1"' _ {}
            murus_t1=$(hor_nunc)
            MURUS_FASCIS=$(hor_differentia "$murus_t1" "$murus_t0")
            echo -e "${BLUE}murus fascis: ${MURUS_FASCIS}s${RESET}"
            while IFS= read -r test_file; do
                [ -z "$test_file" ] && continue
                name=$(basename "$test_file" .c)
                TESTS_TOTAL=$((TESTS_TOTAL + 1))
                echo -e "${BLUE}────────────────────────────────────────${RESET}"
                echo -e "${BLUE}Testing: $name${RESET}"
                echo -e "${BLUE}────────────────────────────────────────${RESET}"
                cat "$SINGULAE/$name.log" 2>/dev/null
                if [ ! -f "$SINGULAE/$name.res" ]; then
                    echo -e "${RED}✗ SINE VERDICTO: $name (operarius periit?)${RESET}"
                    TESTS_FAILED=$((TESTS_FAILED + 1)); FAILED_TESTS="$FAILED_TESTS $name"
                    continue
                fi
                read -r rc tc tr < "$SINGULAE/$name.res"
                if [ "$rc" = "2" ] && [ "$tc" = "0" ]; then
                    echo -e "${RED}✗ COMPILATION FAILED: $name${RESET}"
                    TESTS_FAILED=$((TESTS_FAILED + 1)); FAILED_TESTS="$FAILED_TESTS $name"
                    continue
                fi
                echo "$tc $name" >> "$COMPILE_TIMES_FILE"
                echo "$tr $name" >> "$TEST_TIMES_FILE"
                if [ "$rc" = "0" ]; then
                    echo -e "${GREEN}✓ TEST PASSED: $name ${YELLOW}(${tr}s)${RESET}"
                    TESTS_PASSED=$((TESTS_PASSED + 1))
                else
                    echo -e "${RED}✗ TEST FAILED: $name ${YELLOW}(${tr}s, exitus $rc)${RESET}"
                    TESTS_FAILED=$((TESTS_FAILED + 1)); FAILED_TESTS="$FAILED_TESTS $name"
                fi
                echo ""
            done <<< "$test_files"
        fi
    fi

    # Oraculum plist: plutil (instrumentum Apple) octetos nostros
    # iudicat. HIC currit, non in run_speculum: porta binarium
    # probationis ipsum vocat, ergo post ansam probationum sola sedes
    # est ubi id exsistit (circulus aliter, rc=2). Exitus 2 = NIHIL
    # CURSUM (binarium absens in cursu filtrato) - nominatim
    # praetermittitur, numquam ut viride tacitum.
    # SINGULAE in ramo 'probationes inventae' SOLO ponitur: filtrum
    # quod plagulas solas praetermissas (e.g. *_benchmark.c) invenit
    # eam vacuam relinquebat -> '/plutil.log: Read-only file system' et
    # 'plist plutil fractus' falsum (2026-09-24). Via acti derivata.
    PLUTIL_ACTA="${SINGULAE:-build/test_logs/singulae}/plutil.log"
    mkdir -p "$(dirname "$PLUTIL_ACTA")"
    if [ -x "probationes/probatio_plist_plutil.sh" ]; then
        ./probationes/probatio_plist_plutil.sh > "$PLUTIL_ACTA" 2>&1
        plutil_rc=$?
        if [ "$plutil_rc" = "0" ]; then
            echo -e "${BLUE}plist plutil: octeti ab Apple accepti${RESET}"
        elif [ "$plutil_rc" = "2" ]; then
            echo -e "${YELLOW}plist plutil: NIHIL CURSUM (praerequisita desunt)${RESET}"
            head -3 "$PLUTIL_ACTA" 2>/dev/null
        else
            echo -e "${RED}✗ plist plutil fractus (curre: ./probationes/probatio_plist_plutil.sh)${RESET}"
            head -10 "$PLUTIL_ACTA" 2>/dev/null
            TESTS_FAILED=$((TESTS_FAILED + 1))
            FAILED_TESTS="$FAILED_TESTS plist_plutil"
        fi
    fi

    # Oraculum iconum: iconutil (instrumentum Apple) continentem .icns et
    # .iconset NOSTRA utraque directione iudicat. Post ansam, ut plutil.
    # Porta instrumentum ex obiectis PRAESENTIBUS reaedificat et iconutil
    # sipsque saepe vocat (secundae aliquot), ergo in cursu FILTRATO
    # solum currit si filtrum eam nominat ('icones', 'iconutil') - cursus
    # alieni ('stml') pretium eius non solvunt. Exitus 2 = NIHIL CURSUM,
    # nominatim praetermissum, numquam viride tacitum.
    if [ -x "probationes/probatio_icones_iconutil.sh" ] \
        && { [ -z "$FILTER" ] \
             || [[ "probatio_icones_iconutil" == *"$FILTER"* ]]; }; then
        ./probationes/probatio_icones_iconutil.sh > "$SINGULAE/iconutil.log" 2>&1
        iconutil_rc=$?
        if [ "$iconutil_rc" = "0" ]; then
            echo -e "${BLUE}icones iconutil: continens ab Apple utraque directione acceptus${RESET}"
        elif [ "$iconutil_rc" = "2" ]; then
            echo -e "${YELLOW}icones iconutil: NIHIL CURSUM (praerequisita desunt)${RESET}"
            head -3 "$SINGULAE/iconutil.log" 2>/dev/null
        else
            echo -e "${RED}✗ icones iconutil fractus (curre: ./probationes/probatio_icones_iconutil.sh)${RESET}"
            head -12 "$SINGULAE/iconutil.log" 2>/dev/null
            TESTS_FAILED=$((TESTS_FAILED + 1))
            FAILED_TESTS="$FAILED_TESTS icones_iconutil"
        fi
    fi

    # Build GUI apps (but don't run them)
    if [ -n "$gui_apps" ] && [ "$HOSPES" != "macos" ]; then
        echo -e "${YELLOW}applicationes GUI: PRAETERMISSAE ($HOSPES; fenestra ibi deest): $(echo "$gui_apps" | grep -c .)${RESET}"
    elif [ -n "$gui_apps" ]; then
        echo -e "${BLUE}═══════════════════════════════════════${RESET}"
        echo -e "${BLUE}BUILDING GUI APPS${RESET}"
        echo -e "${BLUE}═══════════════════════════════════════${RESET}"
        echo ""

        while IFS= read -r gui_file; do
            [ -z "$gui_file" ] && continue
            compile_gui_app "$gui_file"
        done <<< "$gui_apps"
    fi
}

print_summary() {
    local total_end_time
    local total_duration
    local titulus

    total_end_time=$(hor_nunc)
    total_duration=$(hor_differentia "$total_end_time" "$TOTAL_START_TIME")

    # Compendium machinae-legibile in fistulam III (-machina).
    # Schema STABILE est: claves omnes semper emittuntur, etiam
    # zephyrae, ne lector 'clavis abest' ab 'valor zephyrus'
    # discernere cogatur.
    #
    # VERDICTUM codici exitus CONSENTIT consulto (probationes solae,
    # non applicationes) - compendium quod portae dissentiret vitium
    # novum esset, non sartura. Aedificatio applicationis fracta
    # suitam NON frangit (mos praecedens, hic non mutatus); qui
    # severior esse vult APPLICATIONES_FRACTAE legat.
    if [ $MACHINA -eq 1 ]; then
        printf 'TOTALIS\t%s\n'    "$TESTS_TOTAL"  >&3
        printf 'PRAETERITI\t%s\n' "$TESTS_PASSED" >&3
        printf 'FRACTI\t%s\n'     "$TESTS_FAILED" >&3
        for titulus in $FAILED_TESTS; do
            printf 'FRACTA\t%s\n' "$titulus" >&3
        done
        printf 'APPLICATIONES\t%s\n'         "$GUI_APPS_BUILT"  >&3
        printf 'APPLICATIONES_FRACTAE\t%s\n' "$GUI_APPS_FAILED" >&3
        for titulus in $FAILED_GUI_APPS; do
            printf 'APPLICATIO_FRACTA\t%s\n' "$titulus" >&3
        done
        printf 'TEMPUS\t%s\n' "$total_duration" >&3
        if [ $TESTS_TOTAL -eq 0 ]; then
            printf 'VERDICTUM\tNULLUS\n' >&3
        elif [ $TESTS_FAILED -eq 0 ]; then
            printf 'VERDICTUM\tPLENUS\n' >&3
        else
            printf 'VERDICTUM\tFRACTUS\n' >&3
        fi
    fi

    echo -e "${BLUE}═══════════════════════════════════════${RESET}"
    echo -e "${BLUE}SUMMARY${RESET}"
    echo -e "${BLUE}═══════════════════════════════════════${RESET}"

    if [ $TESTS_TOTAL -gt 0 ]; then
        echo "Tests Total:  $TESTS_TOTAL"
        echo -e "Tests Passed: ${GREEN}$TESTS_PASSED${RESET}"
        echo -e "Tests Failed: ${RED}$TESTS_FAILED${RESET}"
        if [ -n "$FAILED_TESTS" ]; then
            echo -e "${RED}Failed:$FAILED_TESTS${RESET}"
        fi
    fi

    if [ $((GUI_APPS_BUILT + GUI_APPS_FAILED)) -gt 0 ]; then
        echo ""
        echo -e "GUI Apps Built: ${GREEN}$GUI_APPS_BUILT${RESET}"
        if [ $GUI_APPS_FAILED -gt 0 ]; then
            echo -e "GUI Apps Failed: ${RED}$GUI_APPS_FAILED${RESET}"
            echo -e "${RED}Failed:$FAILED_GUI_APPS${RESET}"
        fi

        if [ $GUI_APPS_BUILT -gt 0 ]; then
            echo -e "${YELLOW}Run GUI apps manually from bin/ directory${RESET}"
        fi
    fi

    # Show slowest tests (up to 5)
    if [ -s "$TEST_TIMES_FILE" ]; then
        echo ""
        echo -e "${BLUE}Slowest tests:${RESET}"
        sort -rn "$TEST_TIMES_FILE" | head -5 | while read duration name; do
            printf "  ${YELLOW}%8ss${RESET}  %s\n" "$duration" "$name"
        done
    fi

    echo ""
    echo -e "Total Time:   ${YELLOW}${total_duration}s${RESET}"
    echo -e "${BLUE}═══════════════════════════════════════${RESET}"
    echo ""

    # ==================================================
    # MENSURAE
    # ==================================================
    # POST compendium visibile: metra nihil morantur quod homo videt,
    # et si mensor haeret, numeri iam impressi sunt.
    if [ -n "$MENSOR" ]; then
        local summa_cursus
        local summa_compilationis

        summa_cursus=$(awk '{s+=$1} END {printf "%.6f", s+0}' \
            "$TEST_TIMES_FILE" 2>/dev/null || echo 0)
        summa_compilationis=$(awk '{s+=$1} END {printf "%.6f", s+0}' \
            "$COMPILE_TIMES_FILE" 2>/dev/null || echo 0)

        # Aggregata. compilatio et cursus SEORSUM: sine ea divisione
        # 'tempus totum' fere solum narrat an arca aedificationis
        # calida fuerit - strepitus bimodalis cum signo intus sepulto.
        local radix
        local nodus_compilationis
        local nodus_cursus
        local praevolatus

        # ARBOR, non tabula plana: totum radix est, phases rami,
        # probationes singulae folia. Ita pictura flammae ostendere
        # potest UBI tempus abierit, non solum quantum fuerit.
        radix=$(mensura_nodus "suita.tempus.totum" "$total_duration" secunda)
        nodus_compilationis=$(mensura_nodus "suita.tempus.compilatio" \
            "$summa_compilationis" secunda "$radix")
        nodus_cursus=$(mensura_nodus "suita.tempus.cursus" \
            "$summa_cursus" secunda "$radix")

        # PRAEVOLATUS = quod superest. Mensuratum 2026-08-13: LXVI
        # secunda ex CLXXX - probationes JS/oraculi et generare, quae
        # OMNI cursu currunt, filtro neglecto. Residuum nominare id
        # ex 'ignoto' in 'mensuratum' vertit.
        # cum fila > I summae SIMUL currentium sunt: praevolatus = totum
        # - murus fascis (a fasce datus), non totum - summae
        if [ -n "$MURUS_FASCIS" ]; then
            praevolatus=$(hor_differentia "$total_duration" \
                "$MURUS_FASCIS" 2>/dev/null || echo 0)
        else
            praevolatus=$(hor_differentia "$total_duration" \
                "$summa_compilationis" "$summa_cursus" \
                2>/dev/null || echo 0)
        fi
        mensura_addere "suita.tempus.praevolatus" "$praevolatus" \
            secunda "$radix"
        mensura_addere "suita.fila" "$FILA" numerus "$radix"

        mensura_addere "suita.probationes.totae"  "$TESTS_TOTAL" \
            numerus "$radix"
        mensura_addere "suita.probationes.fractae" "$TESTS_FAILED" \
            numerus "$radix"
        # LIBS_COMPILED = an bibliothecae hoc cursu recompilatae sint:
        # frigidus contra calidum, discrimen quod tempus totum duplicat
        mensura_addere "suita.bibliothecae.recompilatae" \
            "$LIBS_COMPILED" veritas "$radix"

        # Fasces per-probationem sub nodo phasis suae: UNUS processus
        # pro omnibus (CXXXI probationes => CCLXII processus aliter)
        "$MENSOR" addere -tabula "$TEST_TIMES_FILE" \
            -praefixum "probatio.cursus." -unitas secunda \
            -parens "$nodus_cursus" >/dev/null 2>&1 || true
        "$MENSOR" addere -tabula "$COMPILE_TIMES_FILE" \
            -praefixum "probatio.compilatio." -unitas secunda \
            -parens "$nodus_compilationis" >/dev/null 2>&1 || true

        "$MENSOR" condere >/dev/null 2>&1 || true
    fi

    # Cleanup temp files
    rm -f "$TEST_TIMES_FILE" "$COMPILE_TIMES_FILE"
}

# Parse arguments
FILA="${PROBATIONES_FILA:-$(hospes_nuclei)}"
MURUS_FASCIS=""
WATCH_MODE=0
DEBUG_MODE=0
CLEAN_MODE=0
OBIECTA_MODE=0
RESIDUA_MODE=0
RETICULARIS=0
MACHINA=0
for arg in "$@"; do
    if [ "$arg" == "--watch" ]; then
        WATCH_MODE=1
    elif [ "$arg" == "--debug" ]; then
        DEBUG_MODE=1
    elif [ "$arg" == "--clean" ]; then
        CLEAN_MODE=1
    elif [ "$arg" == "--obiecta" ]; then
        OBIECTA_MODE=1
    elif [ "$arg" == "--residua" ]; then
        RESIDUA_MODE=3
    elif [ "$arg" == "--residua-prae" ]; then
        RESIDUA_MODE=1
    elif [ "$arg" == "--residua-post" ]; then
        RESIDUA_MODE=2
    elif [ "$arg" == "-reticularis" ] || [ "$arg" == "--reticularis" ]; then
        RETICULARIS=1
    elif [ "$arg" == "-machina" ] || [ "$arg" == "--machina" ]; then
        MACHINA=1
    else
        FILTER="$arg"
    fi
done

# NORMALIZATIO FILTRI
#
# Filtrum in formam 'probatio_*${FILTER}*.c' inseritur, ergo
# './compile_tests.sh probatio_canon' in
# 'probatio_*probatio_canon*.c' vertitur et NIHIL invenit -
# exitus II, recte sed obscure. Nomen quod operans in effusione
# VIDET ('probatio_canon', 'Failed: probatio_canon') est ipsum
# nomen quod re-scribere non potest: instrumentum nomen suum
# proprium respuit.
#
# Formae quas homo revera scribit idem significant:
#   canon                             (nomen suitae)
#   probatio_canon                    (nomen ut effusum)
#   probationes/probatio_canon.c      (via, e completione TAB)
# Omnes ad 'canon' reducuntur.
#
# CLAMAT, non tacet: transformatio tacita filtri est id ipsum
# genus quod domus vetat ('successum nuntiare sine ope facto').
# Operans videat quid re vera quaesitum sit.
#
# Filtrum in NIHIL cadens ('probatio_' solum) SERVATUR: vacuum
# 'omnes probationes' significat, et sweep totam ex mendo typico
# incipere multo peius est quam exitus II.
if [ -n "$FILTER" ]; then
    FILTRUM_DATUM="$FILTER"
    FILTRUM_NOVUM="${FILTER##*/}"        # viam demere
    FILTRUM_NOVUM="${FILTRUM_NOVUM%.c}"  # extensionem demere
    FILTRUM_NOVUM="${FILTRUM_NOVUM#probatio_}"
    if [ -z "$FILTRUM_NOVUM" ]; then
        if [ $MACHINA -eq 0 ]; then
            echo "compile_tests: filtrum '$FILTRUM_DATUM' ad nihil" \
                 "reducitur - servatum ut est (vacuum omnes" \
                 "probationes vocaret)" >&2
        fi
    else
        FILTER="$FILTRUM_NOVUM"
        if [ "$FILTER" != "$FILTRUM_DATUM" ] && [ $MACHINA -eq 0 ]; then
            echo "compile_tests: filtrum '$FILTRUM_DATUM' ->" \
                 "'$FILTER'" >&2
        fi
    fi
fi

# Fistula III = canalis MACHINAE, seiunctus a canali humano.
#
# Cur canalis seiunctus et non sola linea plana in fine: vitium
# verum non erat "compendium colores fert" sed "FLUMEN colores
# fert". grep octetos ANSI videt, plagulam BINARIAM iudicat, et
# 'binary file matches' reddit sine linea ulla - etiam si linea
# petita ipsa munda est. sed eodem flumine 'illegal byte sequence'
# cadit. Ergo compendium mundum in fine NIHIL sanavisset; effusio
# humana TOTA silere debet.
#
# Forma: TSV, clavis MAIUSCULA in columna prima - eadem qua
# examen -machina utitur (exemplar domi iam erat).
if [ $MACHINA -eq 1 ]; then
    exec 3>&1 1>/dev/null 2>/dev/null
else
    exec 3>/dev/null
fi

# Handle clean mode - clean build and bin directories, then continue to rebuild
if [ $CLEAN_MODE -eq 1 ]; then
    echo -e "${BLUE}Cleaning build and bin directories...${RESET}"
    rm -rf "$BUILD_DIR"/*
    rm -rf bin/*
    echo -e "${GREEN}Cleaned${RESET}"
    echo ""
fi

# Add debug symbols if debug mode
if [ $DEBUG_MODE -eq 1 ]; then
    GCC_FLAGS+=("-g")
fi

# --obiecta (fabrica 1b T5): SOLA obiecta bibliothecarum (build/*.o)
# struuntur, exitus 0 bene / 1 fractum - nulla probatio. Actio
# 'obiecta_radicis' (strategia ignota) praecondicio est installatorum
# qui build/*.o CAECE nectunt (silex, stml, briar, spectator). Olim
# '--libs-only': filtrum quod nihil congruebat, exitus 2 'nihil cursum'.
if [ $OBIECTA_MODE -eq 1 ]; then
    compile_libraries || exit 1
    exit 0
fi

# --residua (fabrica-7 T7): quod porta radix PRAETER probationes
# singulas probat - probationes ipsae membra 'probationes_radicis'
# sunt (fabrica). Bibliothecae OMNES compilatae (etiam quas nulla
# probatio nectit; amalgamata), generare, speculum + syntaxis JS,
# oracula Apple (plutil contra binarium membri probatio_plist,
# iconutil). Exitus 2 oraculi = NIHIL CURSUM nominatum (ut cursus
# plenus). 'RESIDUA: sana' / 'RESIDUA: FRACTA <nomina>'; exitus 0/1.
# Gradus duo (arbor frigida: bin/generare ante membra, binaria membrorum
# ante oracula): --residua-prae (bibliothecae, generare, speculum + JS),
# --residua-post (oracula); --residua = ambo.
if [ $RESIDUA_MODE -ne 0 ]; then
    residua_fractae=""
    if [ $((RESIDUA_MODE & 1)) -ne 0 ]; then
        compile_libraries || residua_fractae="$residua_fractae bibliothecae"
        if [ -z "$residua_fractae" ]; then
            run_generare || residua_fractae="$residua_fractae generare"
            run_speculum || residua_fractae="$residua_fractae speculum_js"
        fi
    fi
    mkdir -p build/test_logs/singulae
    for oraculum in plist_plutil icones_iconutil; do
        [ $((RESIDUA_MODE & 2)) -ne 0 ] || continue
        [ -x "probationes/probatio_$oraculum.sh" ] || continue
        PLIST_BINARIUM=build/fabrica/area/probationes_radicis/probatio_plist/probatio_plist \
            "./probationes/probatio_$oraculum.sh" \
            > "build/test_logs/singulae/$oraculum.log" 2>&1
        rc=$?
        if [ "$rc" = "0" ]; then
            echo -e "${BLUE}oraculum $oraculum: sanum${RESET}"
        elif [ "$rc" = "2" ]; then
            echo -e "${YELLOW}oraculum $oraculum: NIHIL CURSUM (praerequisita desunt)${RESET}"
            head -3 "build/test_logs/singulae/$oraculum.log"
        else
            echo -e "${RED}✗ oraculum $oraculum fractum${RESET}"
            head -10 "build/test_logs/singulae/$oraculum.log"
            residua_fractae="$residua_fractae $oraculum"
        fi
    done
    if [ -n "$residua_fractae" ]; then
        echo "RESIDUA: FRACTA$residua_fractae"
        exit 1
    fi
    echo "RESIDUA: sana"
    exit 0
fi

# Main execution
if [ $WATCH_MODE -eq 1 ]; then
    run_all_tests
    print_summary

    if [ $TESTS_FAILED -eq 0 ]; then
        echo "Watching for changes..."
        echo "Press Ctrl+C to stop"
        echo ""

        # Try fswatch first (macOS), fall back to inotifywait (Linux)
        if command -v fswatch &> /dev/null; then
            fswatch -e IsDirectory probationes/ lib/ include/ | while read; do
                clear
                run_all_tests
                print_summary
            done
        elif command -v inotifywait &> /dev/null; then
            inotifywait -m -e modify -r probationes/ lib/ include/ | while read; do
                clear
                run_all_tests
                print_summary
            done
        else
            echo -e "${RED}Error: neither fswatch nor inotifywait found${RESET}"
            echo "Install fswatch (macOS) or inotify-tools (Linux)"
            exit 1
        fi
    else
        exit 1
    fi
else
    run_all_tests
    print_summary

    # NULLA probatio cursa = error operantis (filtrum male scriptum),
    # NON successus. Antea hoc exitum 0 reddebat, ergo
    # './compile_tests.sh probatio_sentntiae' (litera perdita) portam
    # VIRIDEM ostendebat sine probatione ulla cursa - idem genus ac
    # 'transformatio successum nuntiat sine ope facto'. Codex II
    # 'nihil cursum' a codice I 'aliquid fractum' discernit.
    #
    # Vocator unicus qui casum-nullum consulto adhibet
    # (compile_tools.sh:65, './compile_tests.sh --libs-only') exitum
    # NON custodit - obiecta ipsa postea probat (linea 74). Tutum.
    if [ $TESTS_TOTAL -eq 0 ]; then
        exit 2
    elif [ $TESTS_FAILED -eq 0 ]; then
        # (canalis excubitoris hic olim: obiecta nunc per thesaurum,
        # stalum mtime non iam possibile)
        exit 0
    else
        exit 1
    fi
fi
