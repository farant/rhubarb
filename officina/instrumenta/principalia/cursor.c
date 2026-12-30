/* cursor.c - Cursor corporis: instrumentum vectis corporis (M2a v0)
 *
 * M2a: NEXUS MUNDI solum - omnes plagulae plagulae .c sub lib/ demittuntur SEMEL
 * (piscina officinae communis - moduli cachati), tum + modulus
 * probationis (probatio_piscina.c) in UNAM conexionem nectuntur.
 * Vectis: 0 fracturae oneris; decipulae numeratae + NOMINATAE;
 * $main inventum; relocationes sarcitae.
 *
 * M2c (v2.3): exsecutio per machinulam fork-per-suite, tabula
 * classificationis, tempus per suitem, -custodia/-mora/-sola,
 * -enumerare (captare.sh consumit), columna stdout VIVA: pullus
 * effusionem in officina/build/capturae/ scribit, parens post
 * waitpid contra effusionem nativam (officina/build/nativa/,
 * captare.sh capit) octetim comparat - exclusiones nominatae supra.
 * Vectis: exitus != 0 si quaevis effusio DIFFERT.
 *
 * Fistula bis-analysans ex fusore exscripta (superficies publica
 * silva.h). Piscinae arborum per TU destructae (arbores numquam
 * cumulantur - responsum apici 9.7GB); piscina officinae UNA manet
 * (moduli vivunt trans nexum).
 *
 * M5b I.4: -plagula <via> suitam hanc SOLAM currit (via ex radice
 * repositorii, etiam extra probationes/); stdout interpretatum
 * visibile ut -sola; exitus 0 solum si PRAETERIIT. PROLES HONESTA
 * (spec B2): cursus qui in latere prolis fork interpretati finitur
 * versum tabulae non imprimit - vide _prolem_finire.
 *
 * M5b I.8: effusio NATIVA non iam in repositorio figitur (aurea
 * senescebant quoties suita sectionem acquirebat): captare.sh eam in
 * officina/build/nativa/ capit, cursor contra eam confert (-nativa
 * <dir> aliud directorium dat). -porta suitas INDICIS solas currit
 * (fixa/cursor_transitus.txt; -transitus <via> alium): quaeque
 * PRAETERIIT cum effusione = nativa, aliter REGRESSA et exitus 1.
 * Cursus plenus suitam praetereuntem extra indicem NOVA notat. Optio
 * ignota recusatur (olim tacite neglecta - cursus totus pro errore).
 *
 * Usus: ./officina/cursor.sh   (ex radice repositorii)
 *       ./officina/cursor.sh -plagula <via>
 *       ./officina/cursor.sh -porta [-transitus <via>] [-nativa <dir>]
 */

#include "postulata_posix.h"
#include "officina_demissio.h"
#include "officina_conexio.h"
#include "officina_machinula.h"
#include "officina_medulla_textus.h"
#include "tabula_dispersa.h"
#include "iter_directoria.h"
#include "filum.h"
#include "lectiones.h"
#include "bibliothecae.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <signal.h>
#if defined(__linux__)
#include <sys/prctl.h>
#endif


/* ==================================================
 * Status globalis
 * ================================================== */

hic_manens i32 mensura_maxima = 4194304;

hic_manens long plagulae = 0L;
hic_manens long parsurae_fractae = 0L;
hic_manens long ruinae_demissionis = 0L;
hic_manens long summa_functionum = 0L;
hic_manens long summa_datorum = 0L;
hic_manens long summa_instructionum = 0L;
hic_manens duplex ms_arboris = 0.0;
hic_manens duplex ms_demissionis = 0.0;

hic_manens SilvaParsura*   systema_parsura = NIHIL;
hic_manens SilvaSemantica* systema_semantica = NIHIL;

hic_manens Piscina* piscina_officinae = NIHIL;   /* moduli cachati */
hic_manens Xar* moduli_mundi = NIHIL;            /* MedullaModulus* */
hic_manens Xar* lineae_mundi = NIHIL;            /* MedullaLineae*
                                                  * parallelae */

hic_manens b32 custodia_petita = FALSUM;         /* -custodia */
hic_manens insignatus integer mora_secunda = 30; /* -mora <n> */
hic_manens constans character* sola_quaesita = NIHIL; /* -sola
    <substr>: suites congruentes solae + stdout interpretatum
    VISIBILE (diagnosis per-suite) */
hic_manens constans character* plagula_quaesita = NIHIL; /* -plagula
    <via>: suita haec sola (via ex radice), stdout visibile */
hic_manens b32 enumerare_petita = FALSUM;        /* -enumerare:
    vias suitarum undae imprimere et exire (captare.sh consumit -
    UNUS fons veritatis exclusionum) */
hic_manens b32 census_petita = FALSUM;           /* -census:
    numeri_op per suitem in build/census/ (datum quaestionis
    dispatch parcatae - superinstructiones ex mensura, non fide) */

hic_manens b32 porta_petita = FALSUM;            /* -porta: suitae
    indicis solae; REGRESSA = exitus 1 */
hic_manens b32 mora_data = FALSUM;               /* -mora expressa */
/* index transitus PER HOSPITEM (M6 I.7, decretum D3): Linux indicem
 * suum habet, ex verrendo primo ibi scriptum; index Mac non
 * debilitatur. cursor.sh eandem electionem facit (captare ante
 * cursorem currit). */
#if defined(__linux__)
#define VIA_TRANSITUS_HOSPITIS \
    "officina/probationes/fixa/cursor_transitus_linux.txt"
#else
#define VIA_TRANSITUS_HOSPITIS \
    "officina/probationes/fixa/cursor_transitus.txt"
#endif
hic_manens constans character* via_transitus =   /* -transitus <via> */
    VIA_TRANSITUS_HOSPITIS;
hic_manens constans character* directorium_nativae = /* -nativa <dir> */
    "officina/build/nativa";
hic_manens Xar* index_transitus = NIHIL;         /* character*: tituli
    sine ".c"; NIHIL = index non lectus */

/* tectum portae: suitae indicis infra X s currunt - LX s spatium
 * sub onere machinae dat */
#define MORA_PORTAE 60U

/* UNDAE 0+1: exclusiones nominatae (M2d Chunk C - Unda 1
 * filesystem INTRAVIT; quaeque exclusio causam habet) */
hic_manens constans character* exclusiones_undae[] = {
    /* Unda 1b nomine: system() + opendir/readdir */
    "probatio_iter_directoria.c", "probatio_generare.c",
    /* Unda 2 nomine: tempus/entropia */
    "probatio_uuid.c", "probatio_tempestivum.c",
    "probatio_actor.c", "probatio_actor_integratio.c",
    /* Unda 3 nomine: rete vivum */
    "probatio_tcp.c", "probatio_tcp_servus.c",
    "probatio_tls.c", "probatio_reactor.c",
    "probatio_http.c",
    /* Tier-2 .m: cursus vocat fenestra_tempus_* (stratum
     * machinae extra corpus per DECISUM) */
    "probatio_cursus.c",
    /* gravia: capsula_libri.c 12.8MB super tectum 4MB
     * (ordo nominatus cum biblia_dr) */
    "probatio_libri.c",
    /* GUI/asset/benchmark */
    "probatio_fenestra.c", "probatio_delineare.c",
    "probatio_tempus.c", "probatio_pagina.c",
    "probatio_navigator.c", "probatio_combinado.c",
    "probatio_gradientum.c", "probatio_capsula_caudae.c",
    "probatio_elementa.c", "probatio_imago.c",
    "probatio_dithering.c", "probatio_flatura_benchmark.c",
    "probatio_biblia_dr.c", "probatio_biblia_visus.c",
    NIHIL
};

/* columna stdout: exclusiones nominatae (effusio non determinata -
 * captare.sh per cursum duplicem invenit; causa recordata) */
nomen structura {
    constans character* titulus;
    constans character* causa;
} ExclusioStdout;

hic_manens constans ExclusioStdout exclusiones_stdout[] = {
    /* inventae per captare.sh cursu duplici 2026-07-10 */
    { "probatio_commandi.c",        "purgamentum pre-init impressum" },
    { "probatio_entitas.c",         "UUIDv7 (tempus+fors)" },
    /* inventa per columnam ipsam (cursu duplici latuit - secundum
     * idem; captare.sh nunc 1s inter cursus dormit) */
    { "probatio_multipart.c",       "limes ex semine time(NULL)" },
    { NIHIL, NIHIL }
};

hic_manens constans character*
_exclusio_stdout_causa (
    constans character* titulus)
{
    i32 i;

    per (i = ZEPHYRUM; exclusiones_stdout[i].titulus != NIHIL; i++)
    {
        si (strcmp(titulus, exclusiones_stdout[i].titulus)
            == ZEPHYRUM)
        {
            redde exclusiones_stdout[i].causa;
        }
    }
    redde NIHIL;
}

/* comparatio plagularum octetim (nativa vs captura) */
hic_manens b32
_plagulae_aequae (
    constans character* via_a,
    constans character* via_b)
{
    FILE* pa      = lectiones_fopen(via_a, "rb");
    FILE* pb      = lectiones_fopen(via_b, "rb");
     b32  aequae  = VERUM;

    si (pa == NIHIL || pb == NIHIL)
    {
        si (pa != NIHIL) fclose(pa);
        si (pb != NIHIL) fclose(pb);
        redde FALSUM;
    }
    dum (VERUM)
    {
             character ba[4096];
             character bb[4096];
        memoriae_index na = fread(ba, I, magnitudo(ba), pa);
        memoriae_index nb = fread(bb, I, magnitudo(bb), pb);

        si (   na != nb || (na > ZEPHYRUM
            && memcmp(ba, bb, na) != ZEPHYRUM))
        {
            aequae = FALSUM;
            frange;
        }
        si (na < magnitudo(ba))
        {
            frange;
        }
    }
    fclose(pa);
    fclose(pb);
    redde aequae;
}

/* viae capturae/nativae ex via suitae ("probationes/probatio_x.c");
 * receptacula DXII (directorium nativae liberum est) */
hic_manens vacuum
_vias_effusionis (
    constans character* via_suitae,
             character* via_capturae,
             character* via_nativae)
{
    constans character* titulus  = via_suitae + XII;
    integer mensura              = (integer)strlen(titulus) - II; /* sine ".c" */

    sprintf(via_capturae, "officina/build/capturae/%.*s.stdout",
        mensura, titulus);
    sprintf(via_nativae, "%.300s/%.*s.stdout", directorium_nativae,
        mensura, titulus);
}

/* index transitus legere: titulus per lineam; linea vacua et linea
 * '#' praetereuntur. FALSUM si plagula legi nequit. */
hic_manens b32
_indicem_legere (
               Piscina* piscina,
    constans character* via)
{
         FILE* pl = lectiones_fopen(via, "rb");
    character  linea[CCLVI];

    si (pl == NIHIL)
    {
        redde FALSUM;
    }
    index_transitus = xar_creare(piscina, (i32)magnitudo(character*));
    dum (   index_transitus                             != NIHIL
         && fgets(linea, (integer)magnitudo(linea), pl) != NIHIL)
    {
        memoriae_index   m = strlen(linea);
             character*  titulus;
             character** locellus;

        dum (   m > ZEPHYRUM
             && (   linea[m - I] == '\n' || linea[m - I] == '\r'
                 || linea[m - I] == ' '))
        {
            linea[--m] = '\0';
        }
        si (m == ZEPHYRUM || linea[ZEPHYRUM] == '#')
        {
            perge;
        }
        titulus   = (character*)piscina_allocare(piscina, m + I);
        locellus  = (character**)xar_addere(index_transitus);
        si (titulus == NIHIL || locellus == NIHIL)
        {
            index_transitus = NIHIL;
            frange;
        }
        strcpy(titulus, linea);
        *locellus = titulus;
    }
    fclose(pl);
    redde (b32)(index_transitus != NIHIL);
}

/* estne suita ("probationes/probatio_x.c") in indice? */
hic_manens b32
_in_indice (
    constans character* via_suitae)
{
    constans character* titulus = via_suitae + XII;
        memoriae_index  mensura = strlen(titulus) - II;
                   i32  i;

    si (index_transitus == NIHIL)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < xar_numerus(index_transitus); i++)
    {
        constans character* t = *(character**)xar_obtinere(
            index_transitus, i);

        si (   strlen(t)                    == mensura
            && strncmp(t, titulus, mensura) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* cauda versus suitae NON praetereuntis: in porta REGRESSA */
hic_manens constans character*
_cauda_fractae (vacuum)
{
    redde porta_petita ? "  REGRESSA\n" : "\n";
}

/* plagulam systematis in piscinam legere */
hic_manens character*
_systema_legere (
               Piscina* piscina,
    constans character* via,
                  long* mensura_fructus)
{
         FILE* pl = lectiones_fopen(via, "rb");
         long  mensura;
    character* fons;

    si (pl == NIHIL)
    {
        redde NIHIL;
    }
    fseek(pl, 0L, SEEK_END);
    mensura = ftell(pl);
    fseek(pl, 0L, SEEK_SET);
    fons = (character*)piscina_allocare(piscina,
        (memoriae_index)(mensura + 1L));
    si (   fons == NIHIL
        || fread(fons, I, (memoriae_index)mensura, pl)
            != (memoriae_index)mensura)
    {
        fclose(pl);
        redde NIHIL;
    }
    fclose(pl);
    *mensura_fructus = mensura;
    redde fons;
}


/* ==================================================
 * Plagulam demittere (fistula fusoris; modulus CACHATUR)
 * ================================================== */

hic_manens MedullaModulus*
_plagulam_demittere (
    constans SilvaContextus*  ctx,
         constans character*  via,
              MedullaLineae** lineae_exitus)
{
    FILE* pl;
    long mensura_l;
    i32 mensura;
    SilvaPiscina* piscina_arboris;
    i8* fons;
    SilvaParsura* parsura;
    SilvaOraculum* oraculum;
    SilvaSemantica* sem;
    MedullaModulus* modulus;
    clock_t c0;
    clock_t c1;
    chorda titulus_moduli;
    unio { constans character* c; i8* m; } u;

    si (lineae_exitus != NIHIL)
    {
        *lineae_exitus = NIHIL;
    }
    pl = lectiones_fopen(via, "rb");
    si (pl == NIHIL) redde NIHIL;
    fseek(pl, 0L, SEEK_END);
    mensura_l = ftell(pl);
    fseek(pl, 0L, SEEK_SET);
    si (mensura_l < 0L)
    {
        fclose(pl);
        redde NIHIL;
    }
    mensura = (i32)mensura_l;
    si (mensura_maxima > ZEPHYRUM && mensura > (i32)mensura_maxima)
    {
        fprintf(stderr, "[PRAETERMISSA mensura] %s\n", via);
        fclose(pl);
        redde NIHIL;
    }

    piscina_arboris = silva_piscina_generare_dynamicum(
        "cursor_arbor", 8388608);
    si (piscina_arboris == NIHIL)
    {
        fclose(pl);
        redde NIHIL;
    }
    fons = (i8*)piscina_allocare(piscina_officinae,
        (memoriae_index)(mensura > ZEPHYRUM ? mensura : I));
    si (   fons == NIHIL || (mensura > ZEPHYRUM
        && fread(fons, I, (memoriae_index)mensura, pl)
            != (memoriae_index)mensura))
    {
        fclose(pl);
        redde NIHIL;
    }
    fclose(pl);

    plagulae++;

    oraculum = silva_oraculum_creare(piscina_arboris);
    si (oraculum != NIHIL && systema_semantica != NIHIL)
    {
        (vacuum)silva_c89_semantica_oraculum_augere(
            systema_semantica, oraculum);
    }
    c0   = clock();
    u.m  = fons;
    parsura = silva_c89_parsare_cum_contextu(piscina_arboris, ctx,
        via, u.c, (unsigned int)mensura, oraculum);
    si (   parsura == NIHIL || !parsura->successus
        || parsura->numerus_errorum > ZEPHYRUM)
    {
        fprintf(stderr, "[PARSURA FRACTA] %s\n", via);
        parsurae_fractae++;
        silva_piscina_destruere(piscina_arboris);
        redde NIHIL;
    }
    sem = silva_c89_semantica_analysare_clausa(piscina_arboris,
        parsura, systema_parsura, oraculum, SILVA_CLAUSURA_ORDINARIA,
        NIHIL);
    c1 = clock();
    ms_arboris += (duplex)(c1 - c0) * 1000.0
        / (duplex)CLOCKS_PER_SEC;
    si (sem == NIHIL)
    {
        fprintf(stderr, "[SEMANTICA FRACTA] %s\n", via);
        parsurae_fractae++;
        silva_piscina_destruere(piscina_arboris);
        redde NIHIL;
    }

    u.c                     = via;
    titulus_moduli.datum    = u.m;
    titulus_moduli.mensura  = (i32)strlen(via);
    c0                      = clock();
    modulus = demissio_currere(piscina_officinae, parsura, sem,
        titulus_moduli);
    c1 = clock();
    ms_demissionis += (duplex)(c1 - c0) * 1000.0
        / (duplex)CLOCKS_PER_SEC;
    si (modulus == NIHIL)
    {
        fprintf(stderr, "[DEMISSIO RUIT] %s\n", via);
        ruinae_demissionis++;
        silva_piscina_destruere(piscina_arboris);
        redde NIHIL;
    }

    summa_functionum  += (long)xar_numerus(modulus->functiones);
    summa_datorum     += (long)xar_numerus(modulus->data);
    {
        i32 f;
        i32 numerus_functionum = xar_numerus(modulus->functiones);

        per (f = ZEPHYRUM; f < numerus_functionum; f++)
        {
            MedullaFunctio** functio =
                (MedullaFunctio**)xar_obtinere(modulus->functiones,
                    (i32)f);
            i32 b;
            i32 numerus_bloccorum = xar_numerus((*functio)->blocci);

            per (b = ZEPHYRUM; b < numerus_bloccorum; b++)
            {
                constans MedullaBloccus* bloccus =
                    (constans MedullaBloccus*)xar_obtinere(
                        (*functio)->blocci, (i32)b);

                summa_instructionum +=
                    (long)xar_numerus(bloccus->instructiones);
            }
        }
    }

    /* collige-ante-destrue (M3): catena originis solum dum parsura
     * vivit ambulabilis; lineae in piscinam officinae (vita moduli,
     * COW trans fork) */
    si (lineae_exitus != NIHIL)
    {
        *lineae_exitus = demissio_lineas_colligere(
            piscina_officinae, modulus, parsura);
    }

    /* arbores numquam cumulantur; origo pendens - clavis opaca
     * solum, numquam dereferenda */
    silva_piscina_destruere(piscina_arboris);
    redde modulus;
}


/* ==================================================
 * Capita praeparare (fusoris exscriptum)
 * ================================================== */

/* tituli in ambulatione capitum praetermissi (directorium: subarbor
 * tota non intratur) */
hic_manens constans character* constans CAPITA_PRAETERMITTENDA[] = {
    "build", ".git", "results", "node_modules", NIHIL
};

hic_manens vacuum
_caput_praebere (
        SilvaContextus* ctx,
               Piscina* piscina,
        TabulaDispersa* visa,
    constans character* via,
    constans character* titulus)
{
    FILE* pl;
    long mensura_l;
    i32 mensura;
    character* textus;
    chorda clavis;

    clavis = chorda_ex_literis(titulus, piscina);
    si (tabula_dispersa_continet(visa, clavis))
    {
        redde;
    }
    pl = lectiones_fopen(via, "rb");
    si (pl == NIHIL) redde;
    fseek(pl, 0L, SEEK_END);
    mensura_l = ftell(pl);
    fseek(pl, 0L, SEEK_SET);
    si (mensura_l < 0L)
    {
        fclose(pl);
        redde;
    }
    mensura = (i32)mensura_l;
    textus = (character*)piscina_allocare(piscina,
        (memoriae_index)(mensura > ZEPHYRUM ? mensura : I));
    si (   textus == NIHIL || (mensura > ZEPHYRUM
        && fread(textus, I, (memoriae_index)mensura, pl)
            != (memoriae_index)mensura))
    {
        fclose(pl);
        redde;
    }
    fclose(pl);
    si (silva_contextus_praebere(ctx, titulus, textus,
            (unsigned int)mensura))
    {
        (vacuum)tabula_dispersa_inserere(visa, clavis, NIHIL);
    }
}

/* ambulatio capitum per directorium_fontes_ambulare (iter_directoria -
 * enumeratio in libro lectionum notatur; olim gyrus opendir manu
 * scriptus, in XV instrumenta copiatus): contextus callback */
nomen structura {
    SilvaContextus* ctx;
           Piscina* piscina;
    TabulaDispersa* visa;
} CapitaAmbulatio;

hic_manens s32
_caput_visum (
                           chorda  via_plena,
    constans DirectoriumIntroitus* introitus,
                           vacuum* contextus)
{
     CapitaAmbulatio* a = (CapitaAmbulatio*)contextus;
           character* via;
           character* titulus;

    via      = chorda_ut_cstr(via_plena, a->piscina);
    titulus  = chorda_ut_cstr(introitus->titulus, a->piscina);
    si (via != NIHIL && titulus != NIHIL)
    {
        _caput_praebere(a->ctx, a->piscina, a->visa, via, titulus);
    }
    redde DIRECTORIUM_AMBULATOR_PERGE;
}

hic_manens vacuum
_capita_praeparare (
        SilvaContextus* ctx,
               Piscina* piscina,
        TabulaDispersa* visa,
    constans character* via)
{
    CapitaAmbulatio a;

    a.ctx      = ctx;
    a.piscina  = piscina;
    a.visa     = visa;
    (vacuum)directorium_fontes_ambulare(via, ".h",
        CAPITA_PRAETERMITTENDA, _caput_visum, &a, piscina);
}


/* ==================================================
 * Mundus: bibliothecae_mundum_totum (M5 T0) - una implementatio
 * per caput (variantis posix), ordine alphabetico. Olim lib/ totus
 * per readdir: testa.c + testa_android.c ambo, omnis nexus fractus
 * (testa_principale; parcum 01M6FZMA).
 * ================================================== */

/* comparator Xar pro viis (character*) - suites et mundus */
hic_manens s32
_comparare_vias (
    constans vacuum* a,
    constans vacuum* b)
{
    redde (s32)strcmp(*(character* constans*)a,
        *(character* constans*)b);
}

hic_manens vacuum
_bibliothecam_demittere (
    constans SilvaContextus* ctx)
{
          Piscina* temporaria;
     Bibliothecae* b;
           chorda  causa;
              Xar* viae;
              Xar* omissa      = NIHIL;
              Xar* praeterita  = NIHIL;
              i32  i;

    /* resolutor in piscina temporaria: parsurae aedilis (~350 MiB)
     * ante demissionem pereunt, non in omnes pullos (COW) */
    temporaria = piscina_generare_dynamicum("cursor_bibliothecae",
        1048576);
    si (temporaria == NIHIL)
    {
        fprintf(stderr, "cursor: piscina bibliothecarum deest\n");
        redde;
    }
    causa.datum    = NIHIL;
    causa.mensura  = ZEPHYRUM;
    b              = bibliothecae_creare(temporaria, ".", &causa);
    viae = (b != NIHIL)
        ? bibliothecae_mundum_totum(b, temporaria, &omissa,
            &praeterita, &causa)
        : NIHIL;
    si (viae == NIHIL)
    {
        fprintf(stderr, "cursor: mundus derivari nequit: %.*s\n",
            (int)causa.mensura, (constans character*)causa.datum);
        piscina_destruere(temporaria);
        redde;
    }
    per (i = ZEPHYRUM; omissa != NIHIL && i < xar_numerus(omissa); i++)
    {
        chorda o = *(chorda*)xar_obtinere(omissa, i);

        fprintf(stderr, "mundus omittit %.*s\n", (int)o.mensura,
            (constans character*)o.datum);
    }
    per (i = ZEPHYRUM;
         praeterita != NIHIL && i < xar_numerus(praeterita); i++)
    {
        chorda o = *(chorda*)xar_obtinere(praeterita, i);

        fprintf(stderr, "mundus praeterit %.*s\n", (int)o.mensura,
            (constans character*)o.datum);
    }
    per (i = ZEPHYRUM; i < xar_numerus(viae); i++)
    {
         MedullaLineae* lineae = NIHIL;
        MedullaModulus* modulus = _plagulam_demittere(ctx,
            chorda_ut_cstr(*(chorda*)xar_obtinere(viae, i),
                piscina_officinae), &lineae);

        si (modulus != NIHIL)
        {
            MedullaModulus** locellus    = xar_addere(moduli_mundi);
             MedullaLineae** locellus_l  = xar_addere(lineae_mundi);

            *locellus    = modulus;
            *locellus_l  = lineae;
        }
    }
    piscina_destruere(temporaria);
}


/* ==================================================
 * Suites: probationes/probatio_*.c praeter exclusiones (et -sola),
 * ordine alphabetico, SINE TECTO (olim CCLVI tacite in -enumerare
 * et in ansa principali - parcum 01M6FZMG). Fons unus utrique.
 * ================================================== */

/* stdout interpretatum VISIBILE (sine captura, sine columna
 * stdout): -sola aut -plagula */
hic_manens b32
_effusio_visibilis (vacuum)
{
    redde (b32)(sola_quaesita != NIHIL || plagula_quaesita != NIHIL);
}

/* titulus plagulae sine directoriis ("probationes/x.c" -> "x.c") */
hic_manens constans character*
_titulus_suitae (
    constans character* via)
{
    constans character* obliqua = strrchr(via, '/');

    redde (obliqua != NIHIL) ? obliqua + I : via;
}

/* PROLES HONESTA (M5b I.4, spec B2). Cursus in processu finitus qui
 * latus PROLIS fork interpretati est (filius CREDO_NON_RUIT etc.):
 * processus finiendus est ut programma NATIVUM finitum esset, et
 * versus tabulae cursoris NON imprimitur (parens verus eum imprimit).
 *   BENE (exit(n) interpretatum, aut main rediit): flumina
 *     purgantur, exitus = codex programmatis;
 *   VITIUM: signum SIGSEGV, sine purgatione;
 *   ceteri (SISTERE, DECIPULA, RECUSATIO, PAUSA): SIGABRT, sine
 *     purgatione.
 * Sine hoc proles halitata codice 43 NORMALITER exibat et
 * CREDO_NON_RUIT id ut transitum legebat (transitus falsus). */
hic_manens vacuum
_prolem_finire (
    constans MachinulaExitus* fructus)
{
    integer signum;

    si (fructus->genus == MACHINULA_BENE)
    {
        fflush(stdout);
        _exit((integer)(fructus->codex & (s64)CCLV));
    }
    signum = (fructus->genus == MACHINULA_VITIUM) ? SIGSEGV : SIGABRT;
#if defined(__linux__)
    /* M6 I.5: sine imagine nuclei. Ubi core_pattern fistula est (WSL2:
     * '|/wsl-capture-crash'), nucleus RLIMIT_CORE 0 NON observat et
     * imaginem TOTIUS interpretis (mundus onustus) per fistulam
     * mittit: proles plus quam V secundas moriebatur, et
     * CREDO_NON_RUIT parentis 'KILL (mora excessa)' pro signo vero
     * legebat. Signum et status exitus immutata manent. */
    (vacuum)prctl(PR_SET_DUMPABLE, 0L, 0L, 0L, 0L);
#endif
    (vacuum)signal(signum, SIG_DFL);
    (vacuum)raise(signum);
    _exit(128 + signum);   /* si signum non occidit */
}

hic_manens b32
_suitas_colligere (
    Piscina* piscina,
        Xar* suites_out)
{
    /* enumeratio per iter_directoria (in libro lectionum notatur;
     * olim opendir crudum) */
     DirectoriumIterator* iterator;
    DirectoriumIntroitus* introitus;

    /* -plagula: via data sola (praesentia in principale probata) */
    si (plagula_quaesita != NIHIL)
    {
         character** locellus = (character**)xar_addere(suites_out);
         character*  via      = (character*)piscina_allocare(piscina,
                                   strlen(plagula_quaesita) + I);

        si (locellus == NIHIL || via == NIHIL)
        {
            redde FALSUM;
        }
        strcpy(via, plagula_quaesita);
        *locellus = via;
        redde VERUM;
    }
    /* -porta: suitae indicis solae, ordine indicis */
    si (porta_petita)
    {
        i32 i;

        per (i = ZEPHYRUM; i < xar_numerus(index_transitus); i++)
        {
            constans character* t = *(character**)xar_obtinere(
                                         index_transitus, i);
                     character** locellus = (character**)xar_addere(
                                         suites_out);
                     character* via = (character*)piscina_allocare(
                                         piscina, strlen(t) + XVI);

            si (locellus == NIHIL || via == NIHIL)
            {
                redde FALSUM;
            }
            sprintf(via, "probationes/%s.c", t);
            *locellus = via;
        }
        redde VERUM;
    }
    iterator = directorium_iterator_aperire("probationes", piscina);
    si (iterator == NIHIL)
    {
        fprintf(stderr, "cursor: probationes/ deest\n");
        redde FALSUM;
    }
    dum ((introitus = directorium_iterator_proximum(iterator)) != NIHIL)
    {
                   b32  exclusa  = FALSUM;
             character* titulus  = chorda_ut_cstr(introitus->titulus,
                                        piscina);
        memoriae_index   md;
                   i32   k;
             character*  via;
             character** locellus;

        si (titulus == NIHIL)
        {
            perge;
        }
        md = strlen(titulus);
        si (strncmp(titulus, "probatio_", IX) != ZEPHYRUM)
        {
            perge;
        }
        si (   md < III || titulus[md - II] != '.'
            || titulus[md - I] != 'c')
        {
            perge;
        }
        per (k = ZEPHYRUM; exclusiones_undae[k] != NIHIL; k++)
        {
            si (strcmp(titulus, exclusiones_undae[k]) == ZEPHYRUM)
            {
                exclusa = VERUM;
                frange;
            }
        }
        si (exclusa)
        {
            perge;
        }
        si (   sola_quaesita                  != NIHIL
            && strstr(titulus, sola_quaesita) == NIHIL)
        {
            perge;
        }
        via = (character*)piscina_allocare(piscina, md + XVI);
        sprintf(via, "probationes/%s", titulus);
        locellus = (character**)xar_addere(suites_out);
        si (locellus == NIHIL)
        {
            directorium_iterator_claudere(iterator);
            redde FALSUM;
        }
        *locellus = via;
    }
    directorium_iterator_claudere(iterator);
    si (xar_numerus(suites_out) > I)
    {
        xar_ordinare(suites_out, _comparare_vias);
    }
    redde VERUM;
}


/* ==================================================
 * Principale
 * ================================================== */

s32
principale (
      integer   argc,
    character** argv)
{
    Piscina* piscina_ctx;
    SilvaPiscina* piscina_silvae_ctx;
    SilvaContextus* ctx;
    integer a;

    per (a = I; a < argc; a++)
    {
        si (strcmp(argv[a], "-custodia") == ZEPHYRUM)
        {
            custodia_petita = VERUM;
        }
        alioquin si (   strcmp(argv[a], "-mora") == ZEPHYRUM
                     && a + I < argc)
        {
            a++;
            mora_secunda  = (insignatus integer)atoi(argv[a]);
            mora_data     = VERUM;
        }
        alioquin si (strcmp(argv[a], "-porta") == ZEPHYRUM)
        {
            porta_petita = VERUM;
        }
        alioquin si (   (   strcmp(argv[a], "-transitus") == ZEPHYRUM
                         || strcmp(argv[a], "-nativa") == ZEPHYRUM)
                     && a + I < argc)
        {
            si (argv[a][I] == 't')
            {
                via_transitus = argv[a + I];
            }
            alioquin
            {
                directorium_nativae = argv[a + I];
            }
            a++;
        }
        alioquin si (   strcmp(argv[a], "-sola") == ZEPHYRUM
                     && a + I < argc)
        {
            a++;
            sola_quaesita = argv[a];
        }
        alioquin si (strcmp(argv[a], "-plagula") == ZEPHYRUM)
        {
            si (a + I >= argc)
            {
                fprintf(stderr, "cursor: -plagula viam poscit\n");
                redde II;
            }
            a++;
            plagula_quaesita = argv[a];
        }
        alioquin si (strcmp(argv[a], "-enumerare") == ZEPHYRUM)
        {
            enumerare_petita = VERUM;
        }
        alioquin si (strcmp(argv[a], "-census") == ZEPHYRUM)
        {
            census_petita = VERUM;
        }
        alioquin
        {
            /* optio ignota (aut argumento carens) ANTE mundum
             * recusatur - numquam cursus totus tacitus */
            fprintf(stderr, "cursor: optio ignota: %s\n", argv[a]);
            redde II;
        }
    }

    /* index transitus: porta eum POSCIT; cursus plenus eo utitur si
     * adest (nota NOVA) */
    {
        Piscina* piscina_indicis = piscina_generare_dynamicum(
            "cursor_index", 65536);

        si (   piscina_indicis == NIHIL
            || !_indicem_legere(piscina_indicis, via_transitus))
        {
            si (porta_petita)
            {
                fprintf(stderr, "cursor: index deest: %s\n",
                    via_transitus);
                redde II;
            }
        }
        si (   porta_petita
            && xar_numerus(index_transitus) == ZEPHYRUM)
        {
            fprintf(stderr, "cursor: index vacuus: %s\n",
                via_transitus);
            redde II;
        }
        si (porta_petita && !mora_data)
        {
            mora_secunda = MORA_PORTAE;
        }
    }

    /* -plagula: via absens = vitium nominatum ANTE mundum (numquam
     * cursus totus tacitus) */
    si (plagula_quaesita != NIHIL && !filum_existit(plagula_quaesita))
    {
        fprintf(stderr, "cursor: plagula deest: %s\n",
            plagula_quaesita);
        redde II;
    }

    /* -enumerare: vias undae imprimere et exire (sine mundo) */
    si (enumerare_petita)
    {
        Piscina* piscina_en = piscina_generare_dynamicum(
            "cursor_enumerare", 65536);
            Xar* suites_en;
            i32  i;

        si (piscina_en == NIHIL)
        {
            fprintf(stderr, "cursor: piscina deest\n");
            redde I;
        }
        suites_en = xar_creare(piscina_en,
            (i32)magnitudo(character*));
        si (   suites_en == NIHIL || !_suitas_colligere(piscina_en,
                suites_en))
        {
            redde I;
        }
        per (i = ZEPHYRUM; i < xar_numerus(suites_en); i++)
        {
            imprimere("%s\n", *(character**)xar_obtinere(suites_en,
                i));
        }
        fprintf(stderr, "cursor: %ld suites\n",
            (long)xar_numerus(suites_en));
        redde ZEPHYRUM;
    }

    piscina_ctx = piscina_generare_dynamicum("cursor_ctx", 8388608);
    piscina_silvae_ctx = silva_piscina_generare_dynamicum(
        "cursor_silva_ctx", 8388608);
    piscina_officinae = piscina_generare_dynamicum(
        "cursor_officina", 16777216);
    si (   piscina_ctx       == NIHIL || piscina_silvae_ctx == NIHIL
        || piscina_officinae == NIHIL)
    {
        fprintf(stderr, "cursor: piscina deest\n");
        redde I;
    }
    ctx = silva_contextus_creare(piscina_silvae_ctx);
    si (ctx == NIHIL)
    {
        fprintf(stderr, "cursor: contextus deest\n");
        redde I;
    }

    moduli_mundi = xar_creare(piscina_ctx,
        (i32)magnitudo(MedullaModulus*));
    lineae_mundi = xar_creare(piscina_ctx,
        (i32)magnitudo(MedullaLineae*));

    /* systema semel parsatum + lexicon (canalis M0b) - textus
     * CONCATENATUS: plagula ISO + supplementum POSIX (M2d; formae
     * certificatae per auspex_posix.sh - oneratores officinae
     * soli concatenant, silva-latus plagulam ISO solam videt) */
    {
                      long  m_iso    = 0L;
                      long  m_posix  = 0L;
        constans character* fons_iso = _systema_legere(piscina_ctx,
            "silva/fontes/systema_c89.h", &m_iso);
        constans character* fons_posix = _systema_legere(piscina_ctx,
            "silva/fontes/systema_posix.h", &m_posix);
        character* fons_sys;
             long  mensura_sys;

        si (fons_iso == NIHIL || fons_posix == NIHIL)
        {
            fprintf(stderr, "cursor: systema deest (curre ex"
                " radice repositorii)\n");
            redde I;
        }
        /* lexicon hospitis (M6 I.3): supplementum hospitis sectiones
         * textus communis substituit; macos supplemento caret */
        {
            constans character* via_hospitis =
                silva_lexicon_hospitis_via(
                    silva_lexicon_hospes_nativus());

            si (via_hospitis != NIHIL)
            {
                          character  causa[CCLVI];
                               long  m_hospitis   = 0L;
                                i32  m_compositi  = ZEPHYRUM;
                 constans character* compositum;
                          character* fons_hospitis =
                              _systema_legere(piscina_ctx, via_hospitis,
                                  &m_hospitis);

                si (fons_hospitis == NIHIL)
                {
                    fprintf(stderr, "cursor: %s deest\n", via_hospitis);
                    redde I;
                }
                compositum = silva_lexicon_hospitis_componere(
                    piscina_silvae_ctx, fons_posix, (i32)m_posix,
                    fons_hospitis,
                    (i32)m_hospitis, &m_compositi, NIHIL, causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr, "cursor: lexicon hospitis: %s\n",
                        causa);
                    redde I;
                }
                fons_posix  = compositum;
                m_posix     = (long)m_compositi;
            }
        }
        /* caput C89 pro hospite (M6 II.2): supplementum
         * systema_c89_<hospes>.h sectiones hospitis substituit */
        {
            constans character* via_hospitis =
                silva_lexicon_hospitis_via_c89(
                    silva_lexicon_hospes_nativus());

            si (via_hospitis != NIHIL)
            {
                          character  causa[CCLVI];
                               long  m_hospitis   = 0L;
                                i32  m_compositi  = ZEPHYRUM;
                 constans character* compositum;
                          character* fons_hospitis =
                              _systema_legere(piscina_ctx, via_hospitis,
                                  &m_hospitis);

                si (fons_hospitis == NIHIL)
                {
                    fprintf(stderr, "cursor: %s deest\n", via_hospitis);
                    redde I;
                }
                compositum = silva_lexicon_hospitis_componere(
                    piscina_silvae_ctx, fons_iso, (i32)m_iso,
                    fons_hospitis,
                    (i32)m_hospitis, &m_compositi, NIHIL, causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr, "cursor: lexicon hospitis: %s\n",
                        causa);
                    redde I;
                }
                fons_iso  = compositum;
                m_iso     = (long)m_compositi;
            }
        }
        /* lexicon officinae: ISO + POSIX + suffixum (M5b I.7) */
        fons_sys = officina_lexicon_componere(piscina_ctx, fons_iso,
            m_iso, fons_posix, m_posix, &mensura_sys);
        si (fons_sys == NIHIL)
        {
            fprintf(stderr, "cursor: systema non lectum\n");
            redde I;
        }
        si (!silva_contextus_lexicon_addere(ctx, "systema_c89.h",
                fons_sys, (unsigned int)mensura_sys))
        {
            fprintf(stderr, "cursor: lexicon non additum\n");
            redde I;
        }
        systema_parsura = silva_c89_parsare(piscina_silvae_ctx,
            "systema_c89.h", fons_sys, (unsigned int)mensura_sys,
            NIHIL);
        si (   systema_parsura == NIHIL
            || systema_parsura->numerus_errorum > ZEPHYRUM)
        {
            fprintf(stderr, "cursor: systema non parsatum\n");
            redde I;
        }
        systema_semantica = silva_c89_semantica_analysare(
            piscina_silvae_ctx, systema_parsura);
        si (systema_semantica == NIHIL)
        {
            fprintf(stderr, "cursor: systema non analysatum\n");
            redde I;
        }
    }

    /* praepassus capitum (inclusio vera) */
    {
        TabulaDispersa* visa = tabula_dispersa_creare_chorda(
            piscina_ctx, DXII);

        si (visa == NIHIL)
        {
            fprintf(stderr, "cursor: tabula deest\n");
            redde I;
        }
        _capita_praeparare(ctx, piscina_ctx, visa, ".");
    }

    /* mundus: plagulae .c sub lib/ (semel, cachatae) */
    _bibliothecam_demittere(ctx);

    /* comites probationum: plagulae .c sub probationes/ quae NON
     * probatio_* sunt (capsula_assets, persona_gen - data suitarum;
     * compile_tests.sh eas nominatim nectit - mundus noster quoque.
     * Sine his symbola eorum decipulae fiunt et LECTIO datorum
     * octetos descriptoris tacite servit - parca M2b in agro:
     * capsula/libri "monstrator humilis") */
    {
         DirectoriumIterator* iter_c = directorium_iterator_aperire(
                                           "probationes",
                                           piscina_officinae);
        DirectoriumIntroitus* intro_c;

        si (iter_c != NIHIL)
        {
            dum ((intro_c = directorium_iterator_proximum(iter_c))
                != NIHIL)
            {
                     character* titulus_c = chorda_ut_cstr(
                                               intro_c->titulus,
                                               piscina_officinae);
                memoriae_index mc;

                si (titulus_c == NIHIL) perge;
                mc = strlen(titulus_c);
                si (titulus_c[ZEPHYRUM] == '.') perge;
                si (strncmp(titulus_c, "probatio_", IX) == ZEPHYRUM)
                {
                    perge;
                }
                si (   mc < III || titulus_c[mc - II] != '.'
                    || titulus_c[mc - I] != 'c')
                {
                    perge;
                }
                si (mc + XVI >= CCLVI) perge;
                {
                         character via_c[CCLVI];
                    MedullaModulus* modulus_c;
                     MedullaLineae* lineae_c = NIHIL;

                    sprintf(via_c, "probationes/%s", titulus_c);
                    modulus_c = _plagulam_demittere(ctx, via_c,
                        &lineae_c);
                    si (modulus_c != NIHIL)
                    {
                        MedullaModulus** locellus_c =
                            xar_addere(moduli_mundi);
                        MedullaLineae** locellus_cl =
                            xar_addere(lineae_mundi);

                        *locellus_c   = modulus_c;
                        *locellus_cl  = lineae_c;
                    }
                }
            }
            directorium_iterator_claudere(iter_c);
        }
    }
    fprintf(stderr, "mundus:      %ld moduli | %ld functiones |"
        " %ld instructiones (fractae %ld, ruinae %ld)\n",
        (long)xar_numerus(moduli_mundi), summa_functionum,
        summa_instructionum, parsurae_fractae, ruinae_demissionis);

    /* UNDA 0: omnes suites praeter exclusiones nominatas
     * (exclusiones_undae - tabula unica, -enumerare eadem) */
    {
              Xar* suites;
              i32  numerus_suitarum;
              i32  i;
             long  praeteritae             = 0L;
             long  exitus_mali             = 0L;
             long  sisterae                = 0L;
             long  decipulae_l             = 0L;
             long  vitia                   = 0L;
             long  nexus_fracti            = 0L;
             long  ruinae                  = 0L;
             long  tempora                 = 0L;
             long  effusiones_eaedem       = 0L;
             long  effusiones_differentes  = 0L;
             long  effusiones_sine_aureo   = 0L;
             long  effusiones_exclusae     = 0L;
             long  sanae_portae            = 0L;
             long  novae                   = 0L;

        /* directorium capturarum (stdout interpretatum per suitem) */
        (vacuum)filum_directorium_creare("officina/build/capturae");
        si (census_petita)
        {
            (vacuum)filum_directorium_creare("officina/build/census");
        }

        suites = xar_creare(piscina_officinae,
            (i32)magnitudo(character*));
        si (   suites == NIHIL || !_suitas_colligere(piscina_officinae,
                suites))
        {
            redde I;
        }
        numerus_suitarum = xar_numerus(suites);

        fprintf(stderr, "\n=== CURSOR: UNDA 0 (%ld suites) ===\n",
            (long)numerus_suitarum);
        per (i = ZEPHYRUM; i < numerus_suitarum; i++)
        {
                 character* suita = *(character**)xar_obtinere(
                     suites, i);
             MedullaLineae* lineae_suitae = NIHIL;
            MedullaModulus* modulus_suitae =
                _plagulam_demittere(ctx, suita, &lineae_suitae);
              pid_t pullus;
            integer status;

            /* porta: suita indicis sine plagula = REGRESSA nominata */
            si (porta_petita && !filum_existit(suita))
            {
                fprintf(stderr, "%-44s REGRESSA (plagula deest)\n",
                    suita);
                perge;
            }
            si (modulus_suitae == NIHIL)
            {
                fprintf(stderr, "%-44s RUINA (demissio)%s",
                    suita, _cauda_fractae());
                vitia++;
                perge;
            }

            /* pullus per suitem: ruina hospitis (segfault in
             * aedificato etc.) = versus RUINA, non mors sweep;
             * memoria pulli cum pullo perit (piscinae mundi COW) */
            pullus = fork();
            si (pullus == ZEPHYRUM)
            {
                          Regio* regio;
                        Conexio* conexio;
                      Machinula* machinula;
                MachinulaExitus  fructus;
                        clock_t  s0;
                        clock_t  s1;
                            i32  k;
                            b32  nexus_bene = VERUM;

                /* stdout interpretatum in capturam (columna diff
                 * in parente post exitum) - PRAETER -sola
                 * (diagnosis: asserta credo videnda) */
                si (!_effusio_visibilis())
                {
                    character via_capturae[DXII];
                    character via_nativae[DXII];

                    _vias_effusionis(suita, via_capturae,
                        via_nativae);
                    lectiones_notare(LECTIO_SCRIPSIT, via_capturae);
                    /* <tolera codex="CANALIS_PRAETERITUS" (>captura stdout
                     * <tolera codex="SCRIPTURA_PRAETERITA" (>captura stdout
                     * freopen involucrum in lectionibus non habet - notatur
                     * supra */
                    si (freopen(via_capturae, "w", stdout) == NIHIL)
                    {
                        /* <tolera codex="CANALIS_PRAETERITUS" (>machina
                         * <tolera codex="SCRIPTURA_PRAETERITA" (>machina
                         * /dev/null: lectiones machinas numquam notant */
                        (vacuum)freopen("/dev/null", "w", stdout);
                    }
                }

                /* tectum temporis: SIGALRM = versus TEMPUS in
                 * parente (lapifex interpretatus minuta ardet) */
                si (mora_secunda > 0U)
                {
                    (vacuum)alarm(mora_secunda);
                }

                regio = regio_generare(piscina_ctx);
                si (regio == NIHIL)
                {
                    fprintf(stderr, "%-44s REGIO NEGATA (%s)", suita,
                        regio_causa_ultima());
                    _exit(44);
                }
                si (custodia_petita)
                {
                    regio_custodiam_ponere(regio, VERUM);
                }
                conexio = conexio_creare(piscina_ctx, regio);
                per (k = ZEPHYRUM; k < xar_numerus(moduli_mundi);
                    k++)
                {
                    si (!conexio_modulum_addere(conexio,
                            *(MedullaModulus**)xar_obtinere(
                                moduli_mundi, k)))
                    {
                        nexus_bene = FALSUM;
                    }
                }
                si (   !conexio_modulum_addere(conexio,
                        modulus_suitae)
                    || !nexus_bene || !conexio_nectere(conexio))
                {
                    constans chorda* symbolum =
                        conexio_querela_symbolum(conexio);

                    fprintf(stderr, "%-44s NEXUS FRACTUS (%.*s)",
                        suita, (int)symbolum->mensura,
                        (constans character*)symbolum->datum);
                    _exit(44);
                }
                machinula = machinula_creare(piscina_ctx, conexio,
                    regio);
                /* lineae semper (M3 DECISUS 9): mundus + suita
                 * (index suitae = post mundum, ordo additionis) */
                per (k = ZEPHYRUM; k < xar_numerus(lineae_mundi);
                    k++)
                {
                    MedullaLineae* lineae_k = *(MedullaLineae**)
                        xar_obtinere(lineae_mundi, k);

                    si (lineae_k != NIHIL)
                    {
                        machinula_lineas_praebere(machinula,
                            (s32)k, lineae_k);
                    }
                }
                si (lineae_suitae != NIHIL)
                {
                    machinula_lineas_praebere(machinula,
                        (s32)xar_numerus(moduli_mundi),
                        lineae_suitae);
                }
                s0 = clock();
                {
                    chorda titulus_main;
                    unio { constans character* c; i8* mm; } um;

                    um.c                  = "main";
                    titulus_main.datum    = um.mm;
                    titulus_main.mensura  = IV;
                    /* argv[0] = via suitae, ut nativa titulum suum
                     * habet */
                    {
                        constans character* titulus_programmatis =
                            suita;

                        (vacuum)machinula_argumenta_programmatis_ponere(
                            machinula, I, &titulus_programmatis);
                    }
                    fructus = machinula_currere(machinula,
                        titulus_main);
                }
                s1 = clock();
                (vacuum)alarm(0U);   /* versus sine SIGALRM medio */
                si (machinula_est_proles(machinula))
                {
                    _prolem_finire(&fructus);
                }
                /* _exit stdio NON effundit - stdout interpretatum
                 * expresse effundendum (captura/-sola) */
                fflush(stdout);
                si (census_petita)
                {
                    character via_census[CCLVI];
                    FILE* pc;

                    sprintf(via_census,
                        "officina/build/census/%.*s.census",
                        (int)(strlen(_titulus_suitae(suita)) - II),
                        _titulus_suitae(suita));
                    pc = lectiones_fopen(via_census, "w");
                    si (pc != NIHIL)
                    {
                        s32 op_c;

                        per (op_c = ZEPHYRUM;
                            op_c < (s32)MEDULLA_OP_NUMERUS; op_c++)
                        {
                            i64 numerus = machinula_numerus_op(
                                machinula, op_c);

                            si (numerus > ZEPHYRUM)
                            {
                                fprintf(pc, "%-16s %llu\n",
                                    medulla_op_titulus(op_c),
                                    (insignatus longus longus)
                                        numerus);
                            }
                        }
                        fclose(pc);
                    }
                }
                {
                    duplex ms = (duplex)(s1 - s0) * 1000.0
                        / (duplex)CLOCKS_PER_SEC;

                    /* versus SINE novissima linea - parens columnam
                     * stdout appendit post waitpid */
                    si (   fructus.genus == MACHINULA_BENE
                        && fructus.codex == ZEPHYRUM)
                    {
                        fprintf(stderr, "%-44s PRAETERIIT"
                            "  %8.0f ms  %llu instr", suita,
                            ms, (insignatus longus longus)
                            machinula_numerus_instructionum(
                                machinula));
                        _exit(0);
                    }
                    alioquin si (fructus.genus == MACHINULA_BENE)
                    {
                        fprintf(stderr, "%-44s EXITUS %ld"
                            "  %8.0f ms", suita,
                            (long)fructus.codex, ms);
                        _exit(40);
                    }
                    alioquin
                    {
                        constans character* genera[] = { "BENE",
                            "SISTERE", "DECIPULA", "VITIUM",
                            "PAUSA", "RECUSATIO" };

                        fprintf(stderr, "%-44s %s (%.*s)"
                            "  %8.0f ms", suita,
                            genera[fructus.genus],
                            (int)fructus.nuntius.mensura,
                            (constans character*)
                                fructus.nuntius.datum, ms);
                        /* 41 sistere / 42 decipula / 43 vitium */
                        _exit(40 + (int)fructus.genus);
                    }
                }
            }
            /* PARENS: classis per codicem exitus pulli */
            si (pullus < ZEPHYRUM)
            {
                fprintf(stderr, "%-44s RUINA (fork fractum)%s",
                    suita, _cauda_fractae());
                vitia++;
                perge;
            }
            si (waitpid(pullus, &status, 0) < ZEPHYRUM)
            {
                fprintf(stderr, "%-44s RUINA (waitpid)%s",
                    suita, _cauda_fractae());
                vitia++;
                perge;
            }
            si (WIFSIGNALED(status))
            {
                si (WTERMSIG(status) == SIGALRM)
                {
                    fprintf(stderr, "%-44s TEMPUS (>%us)%s",
                        suita, mora_secunda, _cauda_fractae());
                    tempora++;
                }
                alioquin
                {
                    fprintf(stderr, "%-44s RUINA (signum %d)%s",
                        suita, (int)WTERMSIG(status),
                        _cauda_fractae());
                    ruinae++;
                }
            }
            alioquin
            {
                integer codex_pulli = WEXITSTATUS(status);

                /* columna stdout (versus pulli sine novissima
                 * linea): praeteriit -> diff capturae vs aurei;
                 * ceteri -> linea sola finitur */
                si (   codex_pulli == ZEPHYRUM
                    && !_effusio_visibilis())
                {
                             character  via_capturae[DXII];
                             character  via_nativae[DXII];
                    constans character* causa;

                    _vias_effusionis(suita, via_capturae,
                        via_nativae);
                    causa = _exclusio_stdout_causa(
                        suita + XII);
                    si (porta_petita)
                    {
                        /* porta: sana solum si effusio = nativa;
                         * exclusiones columnae hic non valent */
                        si (!filum_existit(via_nativae))
                        {
                            fprintf(stderr,
                                "  REGRESSA (nativa deest)\n");
                        }
                        alioquin si (_plagulae_aequae(via_capturae,
                                     via_nativae))
                        {
                            fprintf(stderr, "  idem\n");
                            sanae_portae++;
                        }
                        alioquin
                        {
                            fprintf(stderr,
                                "  REGRESSA (stdout differt)\n");
                        }
                    }
                    alioquin
                    {
                        si (causa != NIHIL)
                        {
                            fprintf(stderr, "  exclusa (%s)", causa);
                            effusiones_exclusae++;
                        }
                        alioquin si (!filum_existit(via_nativae))
                        {
                            fprintf(stderr, "  sine nativa");
                            effusiones_sine_aureo++;
                        }
                        alioquin si (_plagulae_aequae(via_capturae,
                                     via_nativae))
                        {
                            fprintf(stderr, "  idem");
                            effusiones_eaedem++;
                        }
                        alioquin
                        {
                            fprintf(stderr, "  DIFFERT");
                            effusiones_differentes++;
                        }
                        /* praeteriit extra indicem: candidata */
                        si (   index_transitus != NIHIL
                            && !_in_indice(suita))
                        {
                            fprintf(stderr, "  NOVA");
                            novae++;
                        }
                        fprintf(stderr, "\n");
                    }
                }
                alioquin si (   codex_pulli >= 40
                             && codex_pulli <= 44)
                {
                    fprintf(stderr, "%s", _cauda_fractae());
                }
                alioquin si (codex_pulli == ZEPHYRUM)
                {
                    fprintf(stderr, "\n");   /* visibilis: sine captura */
                }
                commutatio (codex_pulli)
                {
                    casus ZEPHYRUM: praeteritae++; frange;
                    casus 40: exitus_mali++; frange;
                    casus 41: sisterae++; frange;
                    casus 42: decipulae_l++; frange;
                    casus 43: vitia++; frange;
                    casus 44: nexus_fracti++; frange;
                    ordinarius:
                        fprintf(stderr, "%-44s RUINA (codex pulli"
                            " %d)%s", suita,
                            (int)codex_pulli, _cauda_fractae());
                        ruinae++;
                        frange;
                }
            }
        }
        fprintf(stderr, "\n=== TABULA: %ld praeteritae | %ld exitus"
            " mali | %ld sisterae | %ld decipulae | %ld vitia |"
            " %ld ruinae | %ld tempora | %ld nexus fracti /"
            " %ld suites ===\n",
            praeteritae, exitus_mali, sisterae, decipulae_l, vitia,
            ruinae, tempora, nexus_fracti,
            (long)numerus_suitarum);
        si (porta_petita)
        {
            /* porta: regressa = quaevis suita indicis non sana */
            long regressae = (long)numerus_suitarum - sanae_portae;

            fprintf(stderr, "=== PORTA CURSORIS: %ld sanae |"
                " %ld regressae / %ld ===\n", sanae_portae,
                regressae, (long)numerus_suitarum);
            redde regressae == 0L ? ZEPHYRUM : I;
        }
        si (!_effusio_visibilis())
        {
            fprintf(stderr, "=== STDOUT: %ld eaedem |"
                " %ld DIFFERUNT | %ld sine nativa | %ld exclusae"
                " ===\n",
                effusiones_eaedem, effusiones_differentes,
                effusiones_sine_aureo, effusiones_exclusae);
            si (index_transitus != NIHIL)
            {
                fprintf(stderr, "=== INDEX: %ld novae ===\n", novae);
            }
        }
        /* vectis: virides omnes ET nulla effusio differens */
        redde (praeteritae == (long)numerus_suitarum
            && effusiones_differentes == 0L) ? ZEPHYRUM : I;
    }
}
