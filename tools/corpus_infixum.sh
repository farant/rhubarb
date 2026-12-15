#!/bin/bash
# tools/corpus_infixum.sh - corpus bibliothecarum INFIXUM: capsula
# build/capsula_corpus_silicis.{c,h} e lib/ include/ vendor/ canonibus.
#
# STAMPA (corpus.versio, in capsula infixa) = SIGILLUM contentorum
# corporis (fabrica 1b T6, Fran: optio a'): reproducibile - actio
# fabricae 'corpus_silicis' per regenerationem iudicatur - et clavis
# proiectorum briar (~/.rhubarb/briar/<titulus>-<clavis>) mutatur
# EXACTE cum contentis. Olim 'commit=... dies=...': omni regeneratione
# mutabatur (proiecta orbata) nec iudicari poterat. Identitas
# aedificationis: briar -versio (briar_aedificatio), -provenientia.
#
# Manu vocatum: regeneratur SOLUM cum fons recentior (mtime). Sub iudice
# (FABRICA_SCRIPTURA, radix umbra) et executore (FABRICA_AGIT) semper -
# fabrica stalitatem iudicat.
#
# Fons COMMUNIS duorum binariorum: tools/silex_struere.sh et
# tools/briar_struere.sh eum 'source' faciunt et
# corpus_infixum_regenerare vocant e radice arboris. Obiectum unum,
# stampa una - 'silex -versio' et 'briar -versio' eandem dicunt.
#
# Usus: ./tools/corpus_infixum.sh  (actio corpus_silicis), aut
#       (e radice) source tools/corpus_infixum.sh; corpus_infixum_regenerare

# shellcheck source=/dev/null
source "$(dirname "${BASH_SOURCE[0]}")/capsula_radicis.sh"
CORPUS_SIGILLATOR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/sigillum.sh"

# tabula symbolum -> plagula domus: symbolum, genus
# (functio|macro|typedef|constans|variabile|parametrum), plagula - e
# nexu silvae (build/nexus.tsv, sedes solae). Ordines DUO generum:
#   include/*.h - briar inclusiones e USU symbolorum derivat (silva
#     symbola implicita et typos ignotos novit, haec tabula caput dicit);
#   lib/*.c - STATICA scopi plagulae (functio variabile typedef constans
#     macro profunditate 0 quorum nomen in NULLO capite sedet): briar
#     -amalgama ea per plagulam renominat (#define/#undef) ne fontes in
#     plagula una collidant. Nexus linkage non novit: 'sine sede in
#     capite' = staticum (functio publica sine prototypo capitis sub
#     -Wmissing-prototypes non compilat). EXCEPTIO: declaratio
#     'extern' (columna VIII nexus = externus) obiectum ALIBI definitum
#     nominat - extern char **environ in lib/processus_posix.c est
#     environ libc, non plagulae; renominatum nexum fregit (D125
#     archivum, 2026-10-12). Non statica.
# Regenerata cum caput aut fons quivis recentior.
# RADICES CLIENTIUM materiae: caput et implementatio in eodem directorio
# (toml Q12/Q13). Idem ordo et eadem nomina ac SILEX_RADICES_CLIENTIUM
# in lib/silex.c - probatio_silex utrumque conferre cogit.
RADICES_CLIENTIUM=(materia/fontes toml/fontes xml/fontes)

corpus_symbola_generare () {
    local TABULA=corpus.symbola.tsv
    local RADIX="${CAPSULA_RADIX:-$(pwd)}"
    # regula mutata (hoc scriptum non vetustius tabula) = tabula stala;
    # '! [ tabula -nt scriptum ]': in aequalitate DENUO (nt-aequalitas).
    # Via ABSOLUTA scripti: '-nt' contra plagulam absentem VERUM reddit,
    # ergo via irresolubilis regulam tacite numquam excitaret - scriptum
    # non inventum = regenera. (Mutatio classificationis silvae sine
    # scripto mutato tabulam NON renovat: tunc CAPSULA_SEMPER=1.)
    local scriptum regula_nova=0
    scriptum="$(cd "$(dirname "${BASH_SOURCE[0]}")" 2>/dev/null && pwd)/$(basename "${BASH_SOURCE[0]}")"
    if [ ! -f "$scriptum" ] || ! [ "$TABULA" -nt "$scriptum" ]; then
        regula_nova=1
    fi
    if [ "${CAPSULA_SEMPER:-0}" != 1 ] && [ "$regula_nova" = 0 ] && [ -f "$TABULA" ] && [ -z "$(find include "${RADICES_CLIENTIUM[@]}" -name '*.h' -newer "$TABULA" -print -quit 2>/dev/null)" ] \
        && [ -z "$(find lib "${RADICES_CLIENTIUM[@]}" -name '*.c' -newer "$TABULA" -print -quit 2>/dev/null)" ]; then
        return 0
    fi
    echo "  [symbola] corpus.symbola.tsv (e nexu)"
    # nexus = cache arboris VERAE (build/nexus.tsv), etiam sub umbra.
    # INDEX EXSTANS ADHIBETUR (decretum Franis 2026-11-11): haec actio
    # nexum NON renovat si index non vetustior est quam fontes quos ipsa
    # legit (lib, include, radices clientium - ordines ceterarum
    # plagularum filtrum infra abicit). Olim semper renovabat: percursus
    # ARBOREM TOTAM ambulat, et ex quo ambulatio in libro lectionum
    # notatur (iter_directoria), custodia memorabilium ~CM directoria non
    # declarata videbat et memoriam negabat. Index absens aut vetustior
    # fontibus actionis = renovatio necessaria (aliter tabula stala sub
    # clave recenti memoraretur); ea EXTRA librum actionis currit
    # (FABRICA_LECTIONES sublata): cura cache communis est, non lectio
    # actionis - quod actio ex indice sumit, ingressus declarati tegunt.
    # Recentia plena indicis = aedificatio expressa (./silva/nexus.sh
    # -renovare), non mos huius actionis.
    local renovandus=0
    if [ ! -f "$RADIX/build/nexus.tsv" ]; then
        renovandus=1
    elif [ -n "$(cd "$RADIX" && find include lib "${RADICES_CLIENTIUM[@]}" \( -name '*.h' -o -name '*.c' \) -newer build/nexus.tsv -print -quit 2>/dev/null)" ]; then
        renovandus=1
    fi
    if [ "$renovandus" = 1 ]; then
        ( cd "$RADIX" && env -u FABRICA_LECTIONES ./silva/nexus.sh -renovare > /dev/null 2>&1 ) || return 1
    fi
    [ -f "$RADIX/build/nexus.tsv" ] || return 1
    {
        echo "# corpus.symbola.tsv GENERATUM a tools/corpus_infixum.sh (sedes include/*.h et <radix>/*.h = capita; sedes lib/*.c et <radix>/*.c profunditate 0 sine capite, non externa = statica; radices: ${RADICES_CLIENTIUM[*]}) e build/nexus.tsv - NE MANU EDITES"
        symbola_tabulam_scribere "$RADIX" "${RADICES_CLIENTIUM[@]}"
    } > "$TABULA" || return 1
    return 0
}

# symbola_tabulam_scribere <radix repositorii> <radix clientis>... -
# ordines tabulae symbolorum (sine titulo) in exitum, ex build/nexus.tsv
# (vocans eum renovat): capita include/*.h et <radix>/*.h, statica
# lib/*.c et <radix>/*.c (regulae supra). Radices sine '/' finali.
# Communis corpus_symbola_generare (RADICES_CLIENTIUM) et
# tools/instrumentum_unitas.sh (radices instrumenti, e.g. silva/fontes).
symbola_tabulam_scribere () {
    local radix="$1"
    shift
    # PRAEFILTRUM (2026-10-22): nexus.tsv ~CLXVI MB, lineae 'sedes'
    # XVIII% solae (regulae ambae $2=="sedes" poscunt) - grep -F eas
    # ante awk seligit: effusio eadem, ~XIV s -> ~III.III s (mensuratum)
    LC_ALL=C grep -F "$(printf '\tsedes\t')" "$radix/build/nexus.tsv" |
        _symbola_seligere "$@"
}

# symbola_clausurae_scribere <radix repositorii> <viae> <radix clientis>...
# - idem, sed ordines SOLUM plagularum in <viae> (via una per lineam,
# relativa ad radicem; clausura instrumenti). Tempus non in grep (0,1 s)
# sed in awk + sort super DXX K lineas 'sedes' (~2,4 s): clausura
# percursus LXXII plagularum XV K lineas relinquit. Capita extra
# clausuram non leguntur - nomen 'publicum' solum per caput clausurae
# agnoscitur; fons sine capite suo sub -Wmissing-prototypes non compilat,
# ergo caput fontis clausurae in clausura est (conflatio eadem ac cum
# tabula tota: tools/instrumentum_unitas.worklog.md).
symbola_clausurae_scribere () {
    local radix="$1"
    local viae="$2"
    shift 2
    # filtrum per tabulam awk ($4 in viae), NON 'grep -F -f': grep BSD
    # (/usr/bin/grep, quem bash invenit) cum LXXII exemplaribus super
    # nexum totum I min XLIV s tardabat (mensuratum 2026-11-07)
    sedes_clausurae_scribere "$radix" "$viae" | _symbola_seligere "$@"
}

# sedes_clausurae_scribere <radix repositorii> <viae> - ordines 'sedes'
# nexus plagularum in <viae> SOLARUM, crudi (octo columnae nexus).
# Separatum quia tools/instrumentum_unitas.sh eosdem ordines BIS legit
# (tabula staticorum per _symbola_seligere, et iunctio interiorum):
# grep super nexum totum (~1,3 s) semel fit.
sedes_clausurae_scribere () {
    local radix="$1"
    local viae="$2"
    LC_ALL=C grep -F "$(printf '\tsedes\t')" "$radix/build/nexus.tsv" |
        awk -F'\t' 'NR == FNR { viae[$0] = 1; next } ($4 in viae)' \
            "$viae" -
}

# ordines 'sedes' nexus (stdin) -> capita et statica (regulae supra)
_symbola_seligere () {
    awk -F'\t' -v radices="$*" '
        BEGIN { nr = split(radices, R, " ") }
        function in_radice(via, suffixum,    k) {
            for (k = 1; k <= nr; k++)
                if (index(via, R[k] "/") == 1 && via ~ ("\\" suffixum "$") \
                    && substr(via, length(R[k]) + 2) !~ /\//) return 1
            return 0
        }
        $2=="sedes" && ($4 ~ /^include\// || in_radice($4, ".h")) { publica[$1]=1; print $1"\t"$3"\t"$4 }
        $2=="sedes" && ($4 ~ /^lib\/[^\/]*\.c$/ || in_radice($4, ".c")) && $7=="0" && $8!="externus" \
            && ($3=="functio" || $3=="variabile" || $3=="typedef" || $3=="constans" || $3=="macro") {
            n=n+1; statica[n]=$1"\t"$3"\t"$4; nomina[n]=$1
        }
        END { for (k=1; k<=n; k++) if (!(nomina[k] in publica)) print statica[k] }
    ' | sort -u
}

# plagulae corporis (iidem globi ac corpus_silicis_files), ordine C
_corpus_plagulae () {
    local radix
    (
        export LC_ALL=C
        shopt -s nullglob
        local globi=(lib/*.c lib/*.m include/*.h)
        for radix in "${RADICES_CLIENTIUM[@]}"; do
            globi+=("$radix"/*.c "$radix"/*.h)
        done
        globi+=(vendor/* tools/capsula_generare.c corpus.symbola.tsv
            natura/cocta/*.canon natura/cocta/semina.census
            canones.registrum natura/natura.canon aedilis.canon canon.canon
            silva/grammatica/*.canon silva/quaestiones.canon
            silva/fontes/systema_c89.h silva/fontes/systema_posix.h)
        for f in "${globi[@]}"; do
            [ -f "$f" ] && printf '%s\n' "$f"
        done
    )
}

# sigillum contentorum: via + SHA-256 cuiusque, deinde SHA-256 totius
corpus_sigillum () {
    # SIGILLATOR UNUS (2026-10-22): olim processus unus et cut per
    # plagulam - MD+ processus, ~XVIII s; nunc unus super omnes
    # (xargs ordinem servat), lineae 'via<TAB>sigillum' eaedem, ergo
    # sigillum totale idem (viae corporis sine spatio aut '\\')
    _corpus_plagulae | tr '\n' '\0' | xargs -0 "$CORPUS_SIGILLATOR" \
        | awk '{ h = $1; print substr($0, length(h) + 3) "\t" h }' \
        | "$CORPUS_SIGILLATOR" -nudum
}

corpus_infixum_regenerare () {
    : "${CAPSULA_RADIX:=$(pwd)}"
    corpus_symbola_generare || return 1
    local CORPUS_C=build/capsula_corpus_silicis.c
    local regen=0
    if [ "${CAPSULA_SEMPER:-0}" = 1 ] || [ ! -f "$CORPUS_C" ]; then
        regen=1
    elif [ -n "$(find lib include vendor tools/capsula_generare.c \
            "${RADICES_CLIENTIUM[@]}" natura/cocta canones.registrum natura/natura.canon \
            aedilis.canon canon.canon silva/grammatica/grammatica.canon \
            silva/quaestiones.canon corpus.symbola.tsv \
            silva/fontes/systema_c89.h silva/fontes/systema_posix.h \
            -newer "$CORPUS_C" -print -quit 2>/dev/null)" ]; then
        regen=1
    fi
    if [ "$regen" = 1 ]; then
        echo "  [corpus] sigillum + capsula (tardum semel)"
        printf 'sigillum=%s\n' "$(corpus_sigillum)" > corpus.versio
        local globi_radicum="" radix
        for radix in "${RADICES_CLIENTIUM[@]}"; do
            globi_radicum="$globi_radicum \"$radix/*.c\", \"$radix/*.h\","
        done
        {
            echo "# GENERATUM a tools/corpus_infixum.sh - NE MANU EDITES (gitignoratum)"
            echo "# radices clientium (RADICES_CLIENTIUM): instrumentum capsulae clientem"
            echo "# toml trahit (toml Q12) - vide lib/silex.c SILEX_RADICES_CLIENTIUM"
            echo "corpus_silicis_files = [\"lib/*.c\", \"lib/*.m\", \"include/*.h\",$globi_radicum \"vendor/*\", \"tools/capsula_generare.c\", \"corpus.versio\", \"corpus.symbola.tsv\", \"natura/cocta/*.canon\", \"natura/cocta/semina.census\", \"canones.registrum\", \"natura/natura.canon\", \"aedilis.canon\", \"canon.canon\", \"silva/grammatica/*.canon\", \"silva/quaestiones.canon\", \"silva/fontes/systema_c89.h\", \"silva/fontes/systema_posix.h\"]"
            echo "corpus_silicis_compress = true"
        } > corpus_silicis.toml
        capsula_radicis_generare corpus_silicis || return 1
    fi
    return 0
}

# actio fabricae 'corpus_silicis' (plan 1b T6): scriptum directe vocatum
# directoria radicum clientium EX RADICES_CLIENTIUM (olim 'materia
# toml' manu: xml_arbor P16 radicem tertiam addidit et umbra iudicis eam
# non nexuit - capsula XIX plagulis brevior, 'regeneratio differt')
if [ "${BASH_SOURCE[0]}" = "$0" ]; then
    declare -a DIRECTORIA_RADICUM=()
    for radix in "${RADICES_CLIENTIUM[@]}"; do
        DIRECTORIA_RADICUM+=("${radix%%/*}")
    done
    capsula_radicis_parare lib include vendor "${DIRECTORIA_RADICUM[@]}" \
        tools natura silva canones.registrum aedilis.canon canon.canon \
        || exit 1
    corpus_infixum_regenerare || exit 1
fi
