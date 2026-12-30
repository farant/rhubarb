/* interpretare.c - INTERPRETARE (instrumenta prima #5): functionem
 * corporis cum argumentis datis in machinula currere - "ansa
 * hypothesis celeris" (venatio sputnik ~10 min -> vocatio una).
 *
 * Forma (sim-1 C3): generator MODULI INVOLUCRI - textus .medulla
 * parvus generatur (exemplar modulorum inline probationis
 * machinulae): data pro literis chordarum, functio $main quae
 * scopum vocat et fructum per printf imprimit (typo reditus
 * conscio). Tum: demissio TUs scopo datorum -> conexio -> machinula.
 * Involucrum TEXTUS est - inspectabile (-textus), reproducibile.
 *
 * Scopum (sim-1 C4): -plagulae a,b,c = TUs sub lib/ quorum titulus
 * substring continet (initium frigidum secundis, non minutis).
 * Sine -plagulae (officina-bibliothecae T4): domus functionis ex
 * build/nexus.tsv, clausura per aedilem (bibliothecae.h) - exacte
 * illae plagulae. Ambigua aut recusata -> exitus 2 cum causa;
 * functio in indice ignota -> mundus totus per bibliothecas
 * (bibliothecae_mundum_totum: una implementatio per caput; M5 T0 -
 * olim lib/ totus, testa_principale bis definitum, nexus fractus).
 * -index <via> = index alius (ordinarie build/nexus.tsv).
 * -fons <via> = mundus ex plagula UNA data (via quaelibet, etiam
 * extra lib/ - fixum probationis, schedula): nec index nec aedilis
 * consuluntur; plagula se ipsa stare debet. Cum -plagulae (M5 T10):
 * plagula data ET plagulae lib/ nominatae (onus quod functionem
 * bibliothecae vocat - fixa/nativum/fasti_ansa.c).
 *
 * v0 (DECISUS #5): scalaria + literae chordarum; aggregata =
 * dilatio nominata. Argumenta per typum PARAMETRI evaluantur
 * (machinula: signatura auctoritas ad limitem - lectio M2c);
 * literae fluitantes punctum accipiunt si param f32/f64.
 * Relatio halitus gratis in exitu non-BENE (recordator volatus
 * machinulae semper activus).
 *
 * -nativum (M5 T7): scopus et vocatae eius per dorsum nativum
 * compilantur ante cursum (machinula_nativum_compilare); quod dorsum
 * recusat interpretatum currit - 'nativum recusatum: <causa>' in
 * stderr, fructus et exitus idem.
 *
 * -tempus (M5 T10): linea '[tempus  cursus N us  compilatio M us]' in
 * stderr - N = machinula_currere solum (horologium monotonum), M =
 * compilatio nativa (0 sine -nativum). Demissio et nexus mundi extra
 * mensuram manent (officina/mensura_nativa.sh hanc lineam legit).
 *
 * -cursus <via>... (M6 II.7a, decretum D5): PROGRAMMATA currere -
 * quodque ut PROLES huius binarii ('-infans <via>': plagula sola
 * mundus est, cum -plagulae etiam plagulae lib/ nominatae; 'main'
 * eius currit), termino -mora a PARENTE tento (proles_custodita.h).
 * Versus per programma et tabula formae cursoris. Sine fork, alarm
 * et signis - ergo in Windows quoque; ibi hoc 'cursor' est (mundus
 * lib/ totus et -porta ibi desunt: decretum A, planum proprium).
 * Terminus onerationem prolis includit (in Mac 0.1 s).
 * ARGUMENTA PROGRAMMATIS (M6 III.1): quod post '--' stat, in argv
 * programmatis transit (cuique programmati idem); argv[0] = via data.
 * '--' deest: argc 1. Post '--' nihil optio instrumenti est.
 * Codices prolis ut cursoris: 0 praeteriit | 40 exitus malus |
 * 41 sistere | 42 decipula | 43 vitium | 44 nexus aut regio.
 *
 * In Windows -mora cursus functionis eodem modo tenetur: instrumentum
 * se ipsum cum -sine-custode ut prolem iterat (alarm ibi deest).
 *
 * Usus: ./officina/interpretare.sh [-plagulae a,b,c] [-textus]
 *           [-nativum] [-tempus] [-mora n] [-index via] [-fons via]
 *           <functio> [argumenta...]
 *       ./officina/interpretare.sh [-mora n] [-plagulae a,b,c]
 *           -cursus <via>... [-- argumenta programmatis...]
 *       ./officina/interpretare.sh -sistentia <via>
 *           (M6 2b.2) programma et clausuram eius DEMITTIT, nihil
 *           currit: instructiones 'sistere' cuiusque plagulae cum
 *           causa numerat - quod demissio facere non potuit et ad
 *           cursum demum sisteret (nomen non declaratum, forma non
 *           sustenta). Exitus 0 = census factus | 45 = onus recusatum
 * Exitus: 0 = BENE | 1 = halitus/functio absens | 2 = usus/mundus
 *         -cursus: 0 = omnia praeterierunt | 1 = aliter
 */

#include "postulata_posix.h"
#include "officina_systema_windows.h"
#include "officina_demissio.h"
#include "officina_conexio.h"
#include "officina_machinula.h"
#include "officina_medulla_textus.h"
#include "tabula_dispersa.h"
#include "iter_directoria.h"
#include "bibliothecae.h"
#include "lectiones.h"
#include "proles_custodita.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifndef _WIN32
#include <unistd.h>
#endif
#ifdef _WIN32
#include <fcntl.h>   /* _O_BINARY (effusio prolis octetim) */
#endif

#define PLAGULAE_MAXIMAE XXXII
#define ARGUMENTA_MAXIMA VIII
#define INVOLUCRUM_MENSURA 8192

hic_manens i32 mensura_maxima = 4194304;

hic_manens SilvaParsura*   systema_parsura = NIHIL;
hic_manens SilvaSemantica* systema_semantica = NIHIL;
hic_manens Piscina* piscina_officinae = NIHIL;
hic_manens Xar* moduli_mundi = NIHIL;
hic_manens Xar* lineae_mundi = NIHIL;    /* MedullaLineae*
                                          * parallelae modulis */
hic_manens Xar* viae_mundi = NIHIL;      /* constans character*
                                          * parallelae modulis */
hic_manens b32 sistentia_petita = FALSUM;   /* -sistentia */

hic_manens constans character* plagulae_quaesitae[PLAGULAE_MAXIMAE];
hic_manens i32 numerus_quaesitarum = ZEPHYRUM;
hic_manens constans character* via_indicis = "build/nexus.tsv";
hic_manens constans character* via_fontis = NIHIL;


/* ==================================================
 * demissio unius plagulae (cursor exscriptum, sine censu)
 * ================================================== */

hic_manens character*
_systema_legere (
               Piscina* piscina,
    constans character* via,
                  long* mensura_fructus)
{
         FILE* pl = lectiones_fopen(via, "rb");
         long  mensura;
    character* fons;

    si (pl == NIHIL) redde NIHIL;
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
        fprintf(stderr, "[praetermissa mensura] %s\n", via);
        fclose(pl);
        redde NIHIL;
    }

    piscina_arboris = silva_piscina_generare_dynamicum(
        "interpretare_arbor", 8388608);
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

    oraculum = silva_oraculum_creare(piscina_arboris);
    si (oraculum != NIHIL && systema_semantica != NIHIL)
    {
        (vacuum)silva_c89_semantica_oraculum_augere(
            systema_semantica, oraculum);
    }
    u.m = fons;
    parsura = silva_c89_parsare_cum_contextu(piscina_arboris, ctx,
        via, u.c, (unsigned int)mensura, oraculum);
    si (   parsura == NIHIL || !parsura->successus
        || parsura->numerus_errorum > ZEPHYRUM)
    {
        fprintf(stderr, "[parsura fracta] %s\n", via);
        silva_piscina_destruere(piscina_arboris);
        redde NIHIL;
    }
    sem = silva_c89_semantica_analysare_clausa(piscina_arboris,
        parsura, systema_parsura, oraculum, SILVA_CLAUSURA_ORDINARIA,
        NIHIL);
    si (sem == NIHIL)
    {
        fprintf(stderr, "[semantica fracta] %s\n", via);
        silva_piscina_destruere(piscina_arboris);
        redde NIHIL;
    }

    u.c                     = via;
    titulus_moduli.datum    = u.m;
    titulus_moduli.mensura  = (i32)strlen(via);
    modulus = demissio_currere(piscina_officinae, parsura, sem,
        titulus_moduli);
    si (modulus == NIHIL)
    {
        fprintf(stderr, "[demissio ruit] %s\n", via);
    }
    alioquin si (lineae_exitus != NIHIL)
    {
        /* collige-ante-destrue (M3): catena originis solum dum
         * parsura vivit ambulabilis est; lineae in piscinam
         * officinae (vita moduli) */
        *lineae_exitus = demissio_lineas_colligere(
            piscina_officinae, modulus, parsura);
    }
    silva_piscina_destruere(piscina_arboris);
    redde modulus;
}


/* ==================================================
 * capita praeparare (exemplar cursor)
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
    si (tabula_dispersa_continet(visa, clavis)) redde;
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

/* horologium monotonum in microsecundis (-tempus) */
hic_manens s64
_horologium_microsecunda (vacuum)
{
#ifdef _WIN32
    LARGE_INTEGER frequentia;
    LARGE_INTEGER momentum;

    si (   !QueryPerformanceFrequency(&frequentia)
        || !QueryPerformanceCounter(&momentum)
        || frequentia.QuadPart <= ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    redde (s64)(momentum.QuadPart / frequentia.QuadPart) * 1000000
        + (s64)((momentum.QuadPart % frequentia.QuadPart) * 1000000
            / frequentia.QuadPart);
#else
    structura timespec momentum;

    si (clock_gettime(CLOCK_MONOTONIC, &momentum) != ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    redde (s64)momentum.tv_sec * 1000000L
        + (s64)momentum.tv_nsec / 1000L;
#endif
}


/* ==================================================
 * mundus scopo datus: plagulae .c sub lib/ filtro congruentes
 * ================================================== */

hic_manens integer
_comparare_vias (
    constans vacuum* a,
    constans vacuum* b)
{
    redde strcmp(*(character* constans*)a,
        *(character* constans*)b);
}

hic_manens b32
_plagula_congruit (
    constans character* titulus)
{
    i32 k;

    si (numerus_quaesitarum == ZEPHYRUM) redde VERUM;
    per (k = ZEPHYRUM; k < numerus_quaesitarum; k++)
    {
        si (strstr(titulus, plagulae_quaesitae[k]) != NIHIL)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* plagulam demittere et in mundum addere (lineae parallelae) */
hic_manens vacuum
_modulum_addere (
    constans SilvaContextus* ctx,
         constans character* via)
{
     MedullaLineae* lineae   = NIHIL;
    MedullaModulus* modulus  = _plagulam_demittere(ctx, via, &lineae);

    si (modulus != NIHIL)
    {
        MedullaModulus** locellus    = xar_addere(moduli_mundi);
         MedullaLineae** locellus_l  = xar_addere(lineae_mundi);
    constans character** locellus_v  = xar_addere(viae_mundi);

        *locellus    = modulus;
        *locellus_l  = lineae;
        si (locellus_v != NIHIL)
        {
                 size_t  m = strlen(via) + I;
              character* exemplar = piscina_allocare(
                             piscina_officinae, m);

            si (exemplar != NIHIL)
            {
                memcpy(exemplar, via, m);
            }
            *locellus_v = exemplar;
        }
    }
}

/* mundus ex indice + aedile: Xar viarum (chorda) quas functio
 * eget. NIHIL: *ignota_out VERUM = functio in indice non inventa
 * (lib/ totus sequitur); FALSUM = ambigua aut recusata (causa iam
 * nuntiata, exitus II). */
hic_manens Xar*
_mundum_derivare (
    constans character* titulus,
                   b32* ignota_out)
{
               chorda via_sedis;
               chorda causa;
    BibliothecaeSedes sedes;
         Bibliothecae* b;
                  Xar* viae;

    *ignota_out    = FALSUM;
    causa.mensura  = ZEPHYRUM;
    causa.datum    = NIHIL;
    sedes = bibliothecae_sedem_quaerere(via_indicis, titulus,
        piscina_officinae, &via_sedis, &causa);
    si (sedes == BIBLIOTHECAE_SEDES_IGNOTA)
    {
        fprintf(stderr, "interpretare: %.*s - mundus totus per"
            " bibliothecas (~1 min)...\n", (int)causa.mensura,
            (constans character*)causa.datum);
        *ignota_out = VERUM;
        redde NIHIL;
    }
    si (sedes == BIBLIOTHECAE_SEDES_AMBIGUA)
    {
        fprintf(stderr, "interpretare: %.*s - da -plagulae\n",
            (int)causa.mensura, (constans character*)causa.datum);
        redde NIHIL;
    }
    b = bibliothecae_creare(piscina_officinae, ".", &causa);
    si (b == NIHIL)
    {
        fprintf(stderr, "interpretare: %.*s\n", (int)causa.mensura,
            (constans character*)causa.datum);
        redde NIHIL;
    }
    si (chorda_incipit(via_sedis, chorda_ex_literis("include/",
            piscina_officinae)))
    {
        /* caput: #include syntheticum (clausura + corpora) */
        character textus[1100];
              i32 m = via_sedis.mensura - VIII;

        si (m > M)
        {
            redde NIHIL;
        }
        sprintf(textus, "#include \"%.*s\"\n", (int)m,
            (constans character*)via_sedis.datum + VIII);
        viae = bibliothecae_ex_textu(b, chorda_ex_literis(textus,
            piscina_officinae), piscina_officinae, &causa);
    }
    alioquin
    {
        viae = bibliothecae_ex_via(b, chorda_ut_cstr(via_sedis,
            piscina_officinae), piscina_officinae, &causa);
    }
    si (viae == NIHIL)
    {
        fprintf(stderr, "interpretare: %.*s\n", (int)causa.mensura,
            (constans character*)causa.datum);
    }
    redde viae;
}

hic_manens vacuum
_vias_demittere (
    constans SilvaContextus* ctx,
                        Xar* viae)
{
    i32 k;

    per (k = ZEPHYRUM; k < xar_numerus(viae); k++)
    {
        chorda via = *(chorda*)xar_obtinere(viae, k);

        _modulum_addere(ctx, chorda_ut_cstr(via, piscina_officinae));
    }
}

/* functio in indice ignota: mundus totus per bibliothecas (una
 * implementatio per caput). Resolutor in piscina temporaria -
 * parsurae aedilis ante demissionem pereunt. */
hic_manens b32
_mundum_totum_demittere (
    constans SilvaContextus* ctx)
{
          Piscina* temporaria;
     Bibliothecae* b;
           chorda  causa;
              Xar* viae;

    temporaria = piscina_generare_dynamicum("interpretare_mundus",
        1048576);
    si (temporaria == NIHIL)
    {
        redde FALSUM;
    }
    causa.datum    = NIHIL;
    causa.mensura  = ZEPHYRUM;
    b              = bibliothecae_creare(temporaria, ".", &causa);
    viae = (b != NIHIL)
        ? bibliothecae_mundum_totum(b, temporaria, NIHIL, NIHIL,
            &causa)
        : NIHIL;
    si (viae == NIHIL)
    {
        fprintf(stderr, "interpretare: mundus derivari nequit: %.*s\n",
            (int)causa.mensura, (constans character*)causa.datum);
        piscina_destruere(temporaria);
        redde FALSUM;
    }
    _vias_demittere(ctx, viae);
    piscina_destruere(temporaria);
    redde VERUM;
}

/* PROLES sine -plagulae (M6 2b.1): clausura PROGRAMMATIS ipsius -
 * quae capita domus includit, eorum corpora (varians hospitis) per
 * bibliothecas derivantur et demittuntur. Programma sine inclusione
 * citata (libc sola) resolutorem non vocat. Clausura quae derivari
 * nequit (caput nusquam, fons venditus, .m sola, fons nimius):
 * FALSUM cum versu 'ONUS RECUSATUM (causa)' - programma non currit.
 * Via programmatis extra arborem licet (textus eius legitur). */
hic_manens b32
_clausuram_programmatis_demittere (
    constans SilvaContextus* ctx,
         constans character* via)
{
          Piscina* temporaria;
     Bibliothecae* b;
           chorda  causa;
           chorda  textus;
              Xar* viae;
             long  mensura = 0L;
        character* fons;

    temporaria = piscina_generare_dynamicum("interpretare_clausura",
        1048576);
    si (temporaria == NIHIL)
    {
        redde FALSUM;
    }
    fons = _systema_legere(temporaria, via, &mensura);
    si (fons == NIHIL)
    {
        /* plagula illegibilis: demissio eam iam nominavit */
        piscina_destruere(temporaria);
        redde VERUM;
    }
    fons[mensura] = '\0';
    si (strstr(fons, "#include \"") == NIHIL)
    {
        piscina_destruere(temporaria);
        redde VERUM;
    }
    causa.datum     = NIHIL;
    causa.mensura   = ZEPHYRUM;
    textus.datum    = (i8*)fons;
    textus.mensura  = (i32)mensura;
    b               = bibliothecae_creare(temporaria, ".", &causa);
    viae = (b != NIHIL)
        ? bibliothecae_ex_textu(b, textus, temporaria, &causa)
        : NIHIL;
    si (viae == NIHIL)
    {
        fprintf(stderr, "%-44s ONUS RECUSATUM (%.*s)\n", via,
            (int)causa.mensura, (constans character*)causa.datum);
        piscina_destruere(temporaria);
        redde FALSUM;
    }
    {
        i32 k;

        per (k = ZEPHYRUM; k < xar_numerus(viae); k++)
        {
                        chorda  una   = *(chorda*)xar_obtinere(viae, k);
                           i32  ante  = xar_numerus(moduli_mundi);
            constans character* via_k = chorda_ut_cstr(una,
                                            piscina_officinae);

            _modulum_addere(ctx, via_k);
            si (xar_numerus(moduli_mundi) == ante)
            {
                /* plagula clausurae demitti non potuit (M6 2b.2):
                 * olim tacite praeterita, vocationes in eam
                 * decipulae fiebant - nunc programma recusatur */
                fprintf(stderr, "%-44s ONUS RECUSATUM (bibliotheca"
                    " demitti nequit: %s)\n", via, via_k);
                piscina_destruere(temporaria);
                redde FALSUM;
            }
        }
    }
    piscina_destruere(temporaria);
    redde VERUM;
}

/* -sistentia (M6 2b.2): census instructionum 'sistere' mundi demissi,
 * per plagulam; quaeque cum functione et causa nominatur (linea
 * non datur: arbores plagularum post demissionem destructae sunt,
 * 'origo' instructionis iam legi non potest - in Windows ruebat).
 * Nihil currit. */
hic_manens integer
_sistentia_numerare (
    constans character* via)
{
    long summa = 0L;
     i32 m;

    per (m = ZEPHYRUM; m < xar_numerus(moduli_mundi); m++)
    {
        constans MedullaModulus* modulus =
            *(MedullaModulus**)xar_obtinere(moduli_mundi, m);
             constans character* via_m =
                 *(constans character**)xar_obtinere(viae_mundi, m);
                           long usus[CXXVIII];
                            i32 causae = xar_numerus(modulus->causae);
                            i32 f;
                            i32 i;

        si (causae > (i32)CXXVIII)
        {
            causae = CXXVIII;
        }
        per (i = ZEPHYRUM; i < causae; i++)
        {
            usus[i] = 0L;
        }
        per (f = ZEPHYRUM; f < xar_numerus(modulus->functiones); f++)
        {
            MedullaFunctio** functio = (MedullaFunctio**)xar_obtinere(
                modulus->functiones, f);
                       i32 b;

            per (b = ZEPHYRUM; b < xar_numerus((*functio)->blocci); b++)
            {
                constans MedullaBloccus* bloccus =
                    (constans MedullaBloccus*)xar_obtinere(
                        (*functio)->blocci, b);
                                    i32 k;

                per (k = ZEPHYRUM;
                     k < xar_numerus(bloccus->instructiones); k++)
                {
                    constans MedullaInstructio* instructio =
                        (constans MedullaInstructio*)xar_obtinere(
                            bloccus->instructiones, k);

                    si (   instructio->op == (s32)MEDULLA_OP_SISTERE
                        && instructio->a.genus
                            == (s32)MEDULLA_OPERANDUM_CAUSA
                        && instructio->a.datum.index >= ZEPHYRUM
                        && instructio->a.datum.index < (s32)causae)
                    {
                        constans chorda* causa_k =
                            medulla_causam_obtinere(modulus,
                                instructio->a.datum.index);

                        usus[instructio->a.datum.index]++;
                        fprintf(stderr,
                            "  [sistere] %s %.*s: %.*s\n",
                            via_m != NIHIL ? via_m : "?",
                            (int)(*functio)->titulus.mensura,
                            (constans character*)
                                (*functio)->titulus.datum,
                            causa_k != NIHIL ? (int)causa_k->mensura
                                             : 0,
                            causa_k != NIHIL
                                ? (constans character*)causa_k->datum
                                : "");
                    }
                }
            }
        }
        per (i = ZEPHYRUM; i < causae; i++)
        {
            constans chorda* causa = medulla_causam_obtinere(modulus,
                (s32)i);

            si (usus[i] > 0L && causa != NIHIL)
            {
                summa += usus[i];
            }
        }
    }
    fprintf(stderr, "%-44s SISTENTIA %ld in %d plagulis\n", via, summa,
        (int)xar_numerus(moduli_mundi));
    redde ZEPHYRUM;
}

hic_manens vacuum
_bibliothecam_demittere (
    constans SilvaContextus* ctx)
{
    /* enumeratio per iter_directoria (in libro lectionum notatur;
     * olim opendir crudum) */
     DirectoriumIterator* iterator = directorium_iterator_aperire("lib",
                                         piscina_officinae);
    DirectoriumIntroitus* introitus;
               character* viae[512];
                 integer  numerus = 0;
                 integer  i;

    si (iterator == NIHIL)
    {
        fprintf(stderr, "interpretare: lib/ deest (curre ex"
            " radice)\n");
        redde;
    }
    dum (   numerus < 512
         && (introitus = directorium_iterator_proximum(iterator))
             != NIHIL)
    {
             character* titulus = chorda_ut_cstr(introitus->titulus,
                                      piscina_officinae);
        memoriae_index m;

        si (titulus == NIHIL) perge;
        m = strlen(titulus);
        si (titulus[ZEPHYRUM] == '.') perge;
        si (   m              >= III && titulus[m - II] == '.'
            && titulus[m - I] == 'c' && _plagula_congruit(titulus))
        {
            character* via = piscina_allocare(piscina_officinae,
                m + V);

            sprintf(via, "lib/%s", titulus);
            viae[numerus] = via;
            numerus++;
        }
    }
    directorium_iterator_claudere(iterator);
    qsort(viae, (memoriae_index)numerus, magnitudo(character*),
        _comparare_vias);
    per (i = 0; i < numerus; i++)
    {
        _modulum_addere(ctx, viae[i]);
    }
}


/* ==================================================
 * scopum invenire + involucrum generare
 * ================================================== */

hic_manens constans MedullaFunctio*
_functionem_invenire (
    constans character* titulus)
{
    i32 m;

    per (m = ZEPHYRUM; m < xar_numerus(moduli_mundi); m++)
    {
        MedullaModulus* modulus =
            *(MedullaModulus**)xar_obtinere(moduli_mundi, m);
        i32 f;

        per (f = ZEPHYRUM; f < xar_numerus(modulus->functiones);
            f++)
        {
            MedullaFunctio* functio =
                *(MedullaFunctio**)xar_obtinere(modulus->functiones,
                    f);

            si (chorda_aequalis_literis(functio->titulus, titulus))
            {
                redde functio;
            }
        }
    }
    redde NIHIL;
}

hic_manens b32
_typus_fluitans (
    s32 typus)
{
    redde (typus == (s32)MEDULLA_TYPUS_F32
        || typus == (s32)MEDULLA_TYPUS_F64) ? VERUM : FALSUM;
}

/* promotio variadica integralis (C89): angustiora quam 32 -> s32;
 * ceteri typi sui (argumentum printf typatum, B4) */
hic_manens constans character*
_typus_promotus (
    s32 typus)
{
    si (   typus == (s32)MEDULLA_TYPUS_I8
        || typus == (s32)MEDULLA_TYPUS_I16
        || typus == (s32)MEDULLA_TYPUS_S8
        || typus == (s32)MEDULLA_TYPUS_S16)
    {
        redde "s32";
    }
    redde medulla_typum_titulus(typus);
}

/* datum chordae: octeti hex in quaternionibus (exemplar goldens) */
hic_manens i32
_datum_chordae_scribere (
             character* involucrum,
                   i32  cursor,
                   i32  index,
    constans character* littera)
{
    i32 mensura_veri   = (i32)strlen(littera) + I;   /* + NUL */
    i32 mensura_datis  = ((mensura_veri + III) / IV) * IV;
    i32 k;

    cursor += (i32)sprintf(involucrum + cursor,
        "datum $arg_%u magnitudo %u ordinatio 1\n    octeti ",
        index, mensura_datis);
    per (k = ZEPHYRUM; k < mensura_datis; k++)
    {
        insignatus integer octetus = (k < mensura_veri - I)
            ? (insignatus integer)(insignatus character)littera[k]
            : 0U;

        si (k > ZEPHYRUM && k % IV == ZEPHYRUM)
        {
            cursor += (i32)sprintf(involucrum + cursor, " ");
        }
        cursor += (i32)sprintf(involucrum + cursor, "%02x",
            octetus);
    }
    cursor += (i32)sprintf(involucrum + cursor, "\n");
    redde cursor;
}


/* ==================================================
 * -cursus: programmata ut proles (M6 II.7a)
 * ================================================== */

#define PROGRAMMATA_MAXIMA CCLVI

/* octetos captos in flumen scribere SINE versione finis lineae: in
 * Windows proles iam CR LF scripsit, et flumen parentis modo textus
 * CR geminaret (M6 II.8 - effusio interpretata cum nativa octetim
 * consentire debet). Modus prior restituitur: lineae parentis ipsius
 * modo textus manent. */
hic_manens vacuum
_octetos_reddere (
      FILE* flumen,
    chorda  octeti)
{
#ifdef _WIN32
    integer prior;
#endif

    si (octeti.mensura <= ZEPHYRUM)
    {
        redde;
    }
    fflush(flumen);
#ifdef _WIN32
    prior = _setmode(_fileno(flumen), _O_BINARY);
#endif
    fwrite(octeti.datum, I, (memoriae_index)octeti.mensura, flumen);
    fflush(flumen);
#ifdef _WIN32
    si (prior != -I)
    {
        (vacuum)_setmode(_fileno(flumen), prior);
    }
#endif
}

/* effusionem prolis captam reddere (post finem eius) */
hic_manens vacuum
_effusionem_reddere (
    constans ProlesExitus* exitus)
{
    _octetos_reddere(stdout, exitus->effusio);
    _octetos_reddere(stderr, exitus->erratum);
}

/* PARENS: programma quodque ut prolem currere, classem numerare */
hic_manens integer
_cursum_parentis (
     constans character*  ipsum,
     constans character** viae,
                    i32   numerus,
     insignatus integer   mora_secunda,
     constans character*  plagulae_datae,
              character** argumenta_programmatis,
                    i32   numerus_programmatis)
{
    Piscina* piscina = piscina_generare_dynamicum(
                          "interpretare_cursus", 1048576);
                  long   praeteritae   = 0L;
                  long   exitus_mali   = 0L;
                  long   sisterae      = 0L;
                  long   decipulae     = 0L;
                  long   vitia         = 0L;
                  long   ruinae        = 0L;
                  long   tempora       = 0L;
                  long   nexus_fracti  = 0L;
                  long   onera         = 0L;
                   i32   i;
                   i32   k;
    constans character** argumenta;

    si (piscina == NIHIL)
    {
        fprintf(stderr, "interpretare: piscina deest\n");
        redde II;
    }
    /* VII = binarium, -plagulae, -infans, '--', NIHIL cum valoribus */
    argumenta = (constans character**)piscina_allocare(piscina,
        ((memoriae_index)numerus_programmatis + VII)
        * magnitudo(constans character*));
    si (argumenta == NIHIL)
    {
        fprintf(stderr, "interpretare: argumenta parari nequeunt\n");
        redde II;
    }
#ifdef _WIN32
    /* M6 2b.4 (decretum B2): credo in Windows custodem per
     * CreateProcessA agit, quem interpres non fert. Proles custodita
     * huius instrumenti isolatio EST, ergo credo SINE custode currit.
     * Ambitus iam positus (usor aliud vult) non mutatur. */
    si (getenv("CREDO_ISOLATIO") == NIHIL)
    {
        (vacuum)_putenv_s("CREDO_ISOLATIO", "intra");
    }
#endif
    per (i = ZEPHYRUM; i < numerus; i++)
    {
                       i32  n = ZEPHYRUM;
              ProlesExitus  exitus;
                      FILE* pl = lectiones_fopen(viae[i], "rb");

        si (pl == NIHIL)
        {
            fprintf(stderr, "%-44s RUINA (plagula deest)\n", viae[i]);
            ruinae++;
            perge;
        }
        fclose(pl);
        argumenta[n++] = ipsum;
        si (plagulae_datae != NIHIL)
        {
            argumenta[n++] = "-plagulae";
            argumenta[n++] = plagulae_datae;
        }
        argumenta[n++] = "-infans";
        argumenta[n++] = viae[i];
        si (numerus_programmatis > ZEPHYRUM)
        {
            argumenta[n++] = "--";
            per (k = ZEPHYRUM; k < numerus_programmatis; k++)
            {
                argumenta[n++] = argumenta_programmatis[k];
            }
        }
        argumenta[n]    = NIHIL;
        exitus = proles_custodita_currere(argumenta,
            (i32)mora_secunda * (i32)M, piscina);
        _effusionem_reddere(&exitus);
        commutatio (exitus.genus)
        {
            casus PROLES_TEMPUS:
                fprintf(stderr, "%-44s TEMPUS (>%us)\n", viae[i],
                    mora_secunda);
                tempora++;
                frange;
            casus PROLES_RUINA:
                fprintf(stderr, "%-44s RUINA (%s)\n", viae[i],
                    exitus.causa);
                ruinae++;
                frange;
            casus PROLES_NON_COEPIT:
                fprintf(stderr, "%-44s RUINA (proles non coepit: %s)\n",
                    viae[i], exitus.causa);
                ruinae++;
                frange;
            ordinarius:
                commutatio (exitus.codex)
                {
                    casus ZEPHYRUM: praeteritae++; frange;
                    casus 40: exitus_mali++; frange;
                    casus 41: sisterae++; frange;
                    casus 42: decipulae++; frange;
                    casus 43: vitia++; frange;
                    casus 44: nexus_fracti++; frange;
                    casus 45: onera++; frange;
                    ordinarius:
                        fprintf(stderr, "%-44s RUINA (codex prolis"
                            " %lu)\n", viae[i],
                            (insignatus longus)exitus.codex);
                        ruinae++;
                        frange;
                }
                frange;
        }
    }
    fprintf(stderr, "\n=== TABULA: %ld praeteritae | %ld exitus"
        " mali | %ld sisterae | %ld decipulae | %ld vitia |"
        " %ld ruinae | %ld tempora | %ld onera recusata |"
        " %ld nexus fracti / %ld suites ===\n",
        praeteritae, exitus_mali, sisterae, decipulae, vitia, ruinae,
        tempora, onera, nexus_fracti, (long)numerus);
    piscina_destruere(piscina);
    redde (praeteritae == (long)numerus) ? ZEPHYRUM : I;
}

/* PROLES: mundus iam demissus (plagula data, et plagulae lib/
 * nominatae); 'main' currit. Versus tabulae et codex exitus. */
hic_manens integer
_infantem_currere (
                Piscina*  piscina_ctx,
     constans character*  via,
              character** argumenta_programmatis,
                    i32   numerus_programmatis)
{
    constans character** vector;
              Regio* regio;
            Conexio* conexio;
          Machinula* machinula;
    MachinulaExitus  fructus;
                s64  tempus;
                i32  k;
                b32  nexus_bene = VERUM;
             chorda  titulus_main;
    unio { constans character* c; i8* m; } um;

    si (xar_numerus(moduli_mundi) == ZEPHYRUM)
    {
        fprintf(stderr, "%-44s RUINA (demissio)\n", via);
        redde 43;
    }
    regio = regio_generare(piscina_ctx);
    si (regio == NIHIL)
    {
        fprintf(stderr, "%-44s REGIO NEGATA (%s)\n", via,
            regio_causa_ultima());
        redde 44;
    }
    conexio = conexio_creare(piscina_ctx, regio);
    per (k = ZEPHYRUM; k < xar_numerus(moduli_mundi); k++)
    {
        si (!conexio_modulum_addere(conexio,
                *(MedullaModulus**)xar_obtinere(moduli_mundi, k)))
        {
            nexus_bene = FALSUM;
        }
    }
    si (!nexus_bene || !conexio_nectere(conexio))
    {
        constans chorda* symbolum = conexio_querela_symbolum(conexio);

        fprintf(stderr, "%-44s NEXUS FRACTUS (%.*s)\n", via,
            symbolum != NIHIL ? (int)symbolum->mensura : 0,
            symbolum != NIHIL
                ? (constans character*)symbolum->datum : "");
        redde 44;
    }
    machinula = machinula_creare(piscina_ctx, conexio, regio);
    si (machinula == NIHIL)
    {
        fprintf(stderr, "%-44s RUINA (machinula deest)\n", via);
        redde 44;
    }
    per (k = ZEPHYRUM; k < xar_numerus(lineae_mundi); k++)
    {
        MedullaLineae* lineae_k = *(MedullaLineae**)
            xar_obtinere(lineae_mundi, k);

        si (lineae_k != NIHIL)
        {
            machinula_lineas_praebere(machinula, (s32)k, lineae_k);
        }
    }
    vector = (constans character**)piscina_allocare(piscina_ctx,
        ((memoriae_index)numerus_programmatis + I)
        * magnitudo(constans character*));
    si (vector != NIHIL)
    {
        vector[ZEPHYRUM] = via;
        per (k = ZEPHYRUM; k < numerus_programmatis; k++)
        {
            vector[k + I] = argumenta_programmatis[k];
        }
    }
    si (   vector == NIHIL
        || !machinula_argumenta_programmatis_ponere(machinula,
               numerus_programmatis + I, vector))
    {
        fprintf(stderr, "%-44s RUINA (argumenta programmatis)\n", via);
        redde 44;
    }
    um.c                  = "main";
    titulus_main.datum    = um.m;
    titulus_main.mensura  = IV;
    tempus                = _horologium_microsecunda();
    fructus               = machinula_currere(machinula, titulus_main);
    tempus                = _horologium_microsecunda() - tempus;
    fflush(stdout);
    si (fructus.genus == MACHINULA_BENE && fructus.codex == ZEPHYRUM)
    {
        fprintf(stderr, "%-44s PRAETERIIT  %8.0f ms  %llu instr\n",
            via, (duplex)tempus / 1000.0,
            (insignatus longus longus)
                machinula_numerus_instructionum(machinula));
        redde ZEPHYRUM;
    }
    si (fructus.genus == MACHINULA_BENE)
    {
        fprintf(stderr, "%-44s EXITUS %ld  %8.0f ms\n", via,
            (long)fructus.codex, (duplex)tempus / 1000.0);
        redde 40;
    }
    {
        constans character* genera[] = { "BENE", "SISTERE",
            "DECIPULA", "VITIUM", "PAUSA", "RECUSATIO" };

        fprintf(stderr, "%-44s %s (%.*s)  %8.0f ms\n", via,
            genera[fructus.genus], (int)fructus.nuntius.mensura,
            (constans character*)fructus.nuntius.datum,
            (duplex)tempus / 1000.0);
    }
    /* 41 sistere / 42 decipula / 43 vitium */
    redde 40 + (integer)fructus.genus;
}

#ifdef _WIN32
/* Windows: alarm deest. Cursus functionis sub -mora: instrumentum se
 * ipsum cum -sine-custode ut prolem iterat; parens terminum tenet. */
hic_manens integer
_sub_custode_iterare (
               integer   argc,
             character** argv,
    insignatus integer   mora_secunda)
{
               Piscina* piscina = piscina_generare_dynamicum(
                                     "interpretare_custos", 1048576);
    constans character* argumenta[LXIV];
          ProlesExitus  exitus;
               integer  a;

    si (piscina == NIHIL || argc + II > LXIV)
    {
        fprintf(stderr, "interpretare: custos parari nequit\n");
        redde II;
    }
    per (a = ZEPHYRUM; a < argc; a++)
    {
        argumenta[a] = argv[a];
    }
    argumenta[argc]      = "-sine-custode";
    argumenta[argc + I]  = NIHIL;
    exitus = proles_custodita_currere(argumenta,
        (i32)mora_secunda * (i32)M, piscina);
    _effusionem_reddere(&exitus);
    commutatio (exitus.genus)
    {
        casus PROLES_TEMPUS:
            fprintf(stderr, "[TEMPUS: mora %u s excessa]\n",
                mora_secunda);
            redde I;
        casus PROLES_RUINA:
            fprintf(stderr, "[RUINA: %s]\n", exitus.causa);
            redde I;
        casus PROLES_NON_COEPIT:
            fprintf(stderr, "[RUINA: proles non coepit: %s]\n",
                exitus.causa);
            redde II;
        ordinarius:
            frange;
    }
    redde (integer)exitus.codex;
}
#endif /* _WIN32 */


s32
principale (
      integer   argc,
    character** argv)
{
    Piscina* piscina_ctx;
    SilvaPiscina* piscina_silvae_ctx;
    SilvaContextus* ctx;
    constans character* titulus_functionis = NIHIL;
    constans character* argumenta[ARGUMENTA_MAXIMA];
    i32 numerus_argumentorum = ZEPHYRUM;
    b32 textus_petitus = FALSUM;
    b32 nativum_petitum = FALSUM;
    b32 tempus_petitum = FALSUM;
    s64 tempus_cursus = ZEPHYRUM;
    s64 tempus_compilationis = ZEPHYRUM;
    insignatus integer mora_secunda = 60;
    constans character* programmata[PROGRAMMATA_MAXIMA];
    i32 numerus_programmatum = ZEPHYRUM;
    b32 cursus_petitus = FALSUM;
    b32 sine_custode = FALSUM;
    constans character* via_infantis = NIHIL;
    constans character* plagulae_datae = NIHIL;
    character** argumenta_programmatis = NIHIL;
    i32 numerus_programmatis = ZEPHYRUM;
    integer a;

    per (a = I; a < argc; a++)
    {
        si (   strcmp(argv[a], "--") == ZEPHYRUM
            && (cursus_petitus || via_infantis != NIHIL))
        {
            /* cetera programmatis sunt, etiam quae optiones videntur */
            argumenta_programmatis  = argv + a + I;
            numerus_programmatis    = (i32)(argc - a - I);
            frange;
        }
        si (   strcmp(argv[a], "-plagulae") == ZEPHYRUM
            && a + I < argc)
        {
            character* fragmentum;

            a++;
            /* -cursus eas proli integras tradit (strtok textum
             * mutat) */
            plagulae_datae = (constans character*)
                piscina_allocare(piscina_generare_dynamicum(
                    "interpretare_plagulae", 4096),
                    strlen(argv[a]) + I);
            si (plagulae_datae != NIHIL)
            {
                unio { constans character* c; character* m; } up;

                up.c = plagulae_datae;
                strcpy(up.m, argv[a]);
            }
            fragmentum = strtok(argv[a], ",");
            dum (   fragmentum != NIHIL
                 && numerus_quaesitarum < PLAGULAE_MAXIMAE)
            {
                plagulae_quaesitae[numerus_quaesitarum] =
                    fragmentum;
                numerus_quaesitarum++;
                fragmentum = strtok(NIHIL, ",");
            }
        }
        alioquin si (strcmp(argv[a], "-textus") == ZEPHYRUM)
        {
            textus_petitus = VERUM;
        }
        alioquin si (strcmp(argv[a], "-nativum") == ZEPHYRUM)
        {
            nativum_petitum = VERUM;
        }
        alioquin si (strcmp(argv[a], "-tempus") == ZEPHYRUM)
        {
            tempus_petitum = VERUM;
        }
        alioquin si (strcmp(argv[a], "-omnia") == ZEPHYRUM)
        {
            mensura_maxima = ZEPHYRUM;
        }
        alioquin si (   strcmp(argv[a], "-mora") == ZEPHYRUM
                     && a + I < argc)
        {
            a++;
            mora_secunda = (insignatus integer)atoi(argv[a]);
        }
        alioquin si (   strcmp(argv[a], "-index") == ZEPHYRUM
                     && a + I < argc)
        {
            a++;
            via_indicis = argv[a];
        }
        alioquin si (   strcmp(argv[a], "-fons") == ZEPHYRUM
                     && a + I < argc)
        {
            a++;
            via_fontis = argv[a];
        }
        alioquin si (strcmp(argv[a], "-cursus") == ZEPHYRUM)
        {
            cursus_petitus = VERUM;
        }
        alioquin si (strcmp(argv[a], "-sine-custode") == ZEPHYRUM)
        {
            sine_custode = VERUM;
        }
        alioquin si (   strcmp(argv[a], "-sistentia") == ZEPHYRUM
                     && a + I < argc)
        {
            a++;
            sistentia_petita    = VERUM;
            via_infantis        = argv[a];
            via_fontis          = argv[a];
            titulus_functionis  = "main";
        }
        alioquin si (   strcmp(argv[a], "-infans") == ZEPHYRUM
                     && a + I < argc)
        {
            a++;
            via_infantis        = argv[a];
            via_fontis          = argv[a];
            titulus_functionis  = "main";
        }
        alioquin si (cursus_petitus)
        {
            si (numerus_programmatum < PROGRAMMATA_MAXIMA)
            {
                programmata[numerus_programmatum] = argv[a];
                numerus_programmatum++;
            }
        }
        alioquin si (titulus_functionis == NIHIL)
        {
            titulus_functionis = argv[a];
        }
        alioquin si (numerus_argumentorum < ARGUMENTA_MAXIMA)
        {
            argumenta[numerus_argumentorum] = argv[a];
            numerus_argumentorum++;
        }
    }
    si (cursus_petitus)
    {
        si (numerus_programmatum == ZEPHYRUM)
        {
            fprintf(stderr, "usus: interpretare [-mora n]"
                " [-plagulae a,b,c] -cursus <via>..."
                " [-- argumenta programmatis...]\n");
            redde II;
        }
        redde _cursum_parentis(argv[ZEPHYRUM], programmata,
            numerus_programmatum, mora_secunda, plagulae_datae,
            argumenta_programmatis, numerus_programmatis);
    }
    si (titulus_functionis == NIHIL)
    {
        fprintf(stderr, "usus: interpretare [-plagulae a,b,c]"
            " [-textus] [-nativum] [-tempus] [-mora n] [-index via]"
            " [-fons via] <functio> [argumenta...]\n"
            "       interpretare [-mora n] [-plagulae a,b,c]"
            " -cursus <via>... [-- argumenta programmatis...]\n"
            "      (ex radice repositorii; scalaria + literae"
            " chordarum)\n");
        redde II;
    }
    si (via_infantis != NIHIL)
    {
        proles_custodita_silere();
    }
#ifdef _WIN32
    si (via_infantis == NIHIL && !sine_custode && mora_secunda > 0U)
    {
        redde _sub_custode_iterare(argc, argv, mora_secunda);
    }
#else
    (vacuum)sine_custode;
#endif

    piscina_ctx = piscina_generare_dynamicum("interpretare_ctx",
        8388608);
    piscina_silvae_ctx = silva_piscina_generare_dynamicum(
        "interpretare_silva", 8388608);
    piscina_officinae = piscina_generare_dynamicum(
        "interpretare_off", 16777216);
    si (   piscina_ctx       == NIHIL || piscina_silvae_ctx == NIHIL
        || piscina_officinae == NIHIL)
    {
        fprintf(stderr, "interpretare: piscina deest\n");
        redde II;
    }
    ctx = silva_contextus_creare(piscina_silvae_ctx);
    si (ctx == NIHIL)
    {
        fprintf(stderr, "interpretare: contextus deest\n");
        redde II;
    }
    moduli_mundi = xar_creare(piscina_ctx,
        (i32)magnitudo(MedullaModulus*));
    lineae_mundi = xar_creare(piscina_ctx,
        (i32)magnitudo(MedullaLineae*));
    viae_mundi = xar_creare(piscina_ctx,
        (i32)magnitudo(constans character*));

    /* systema concatenatum ISO+POSIX (exemplar cursor) */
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
            fprintf(stderr, "interpretare: systema deest (curre"
                " ex radice repositorii)\n");
            redde II;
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
                    fprintf(stderr, "interpretare: %s deest\n",
                        via_hospitis);
                    redde II;
                }
                compositum = silva_lexicon_hospitis_componere(
                    piscina_silvae_ctx, fons_posix, (i32)m_posix,
                    fons_hospitis,
                    (i32)m_hospitis, &m_compositi, NIHIL, causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr,
                        "interpretare: lexicon hospitis: %s\n",
                        causa);
                    redde II;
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
                    fprintf(stderr, "interpretare: %s deest\n",
                        via_hospitis);
                    redde II;
                }
                compositum = silva_lexicon_hospitis_componere(
                    piscina_silvae_ctx, fons_iso, (i32)m_iso,
                    fons_hospitis,
                    (i32)m_hospitis, &m_compositi, NIHIL, causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr,
                        "interpretare: lexicon hospitis: %s\n",
                        causa);
                    redde II;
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
            redde II;
        }
        si (!silva_contextus_lexicon_addere(ctx, "systema_c89.h",
                fons_sys, (unsigned int)mensura_sys))
        {
            redde II;
        }
        systema_parsura = silva_c89_parsare(piscina_silvae_ctx,
            "systema_c89.h", fons_sys, (unsigned int)mensura_sys,
            NIHIL);
        si (   systema_parsura == NIHIL
            || systema_parsura->numerus_errorum > ZEPHYRUM)
        {
            fprintf(stderr, "interpretare: systema non"
                " parsatum\n");
            redde II;
        }
        systema_semantica = silva_c89_semantica_analysare(
            piscina_silvae_ctx, systema_parsura);
        si (systema_semantica == NIHIL) redde II;
    }
    {
        TabulaDispersa* visa = tabula_dispersa_creare_chorda(
            piscina_ctx, DXII);

        si (visa == NIHIL) redde II;
        /* include/ PRIMUM: titulus nudus primus visus vincit et
         * ordo ambulationis hospitis est (Windows 'briar/' ante
         * 'include/' dat - gemellus fixurae latina.h caput domus
         * obumbrabat, M6 II.9). Capita domus in include/ habitant;
         * cetera arboris post ea, ut antea */
        _capita_praeparare(ctx, piscina_ctx, visa, "include");
        _capita_praeparare(ctx, piscina_ctx, visa, ".");
    }

    si (via_fontis != NIHIL)
    {
        /* plagula una data: mundus totus; cum -plagulae etiam
         * plagulae lib/ nominatae */
        _modulum_addere(ctx, via_fontis);
        si (numerus_quaesitarum > ZEPHYRUM)
        {
            _bibliothecam_demittere(ctx);
        }
        alioquin si (   via_infantis != NIHIL
                     && !_clausuram_programmatis_demittere(ctx,
                            via_infantis))
        {
            redde 45;
        }
    }
    alioquin si (numerus_quaesitarum == ZEPHYRUM)
    {
        b32  ignota  = FALSUM;
        Xar* viae    = _mundum_derivare(titulus_functionis, &ignota);

        si (viae != NIHIL)
        {
            _vias_demittere(ctx, viae);
        }
        alioquin si (ignota)
        {
            si (!_mundum_totum_demittere(ctx))
            {
                redde II;
            }
        }
        alioquin
        {
            redde II;
        }
    }
    alioquin
    {
        _bibliothecam_demittere(ctx);
    }
    si (sistentia_petita)
    {
        redde _sistentia_numerare(via_infantis);
    }
    si (via_infantis != NIHIL)
    {
        redde _infantem_currere(piscina_ctx, via_infantis,
            argumenta_programmatis, numerus_programmatis);
    }
    fprintf(stderr, "mundus: %d moduli\n",
        (int)xar_numerus(moduli_mundi));

    /* scopum invenire (signatura = auctoritas) */
    {
        constans MedullaFunctio* scopum =
            _functionem_invenire(titulus_functionis);
                 character* involucrum;
                       i32  cursor = ZEPHYRUM;
                       i32  k;
        constans character* forma;

        si (scopum == NIHIL)
        {
            fprintf(stderr, "interpretare: functio non inventa:"
                " %s\n", titulus_functionis);
            si (numerus_quaesitarum > ZEPHYRUM)
            {
                fprintf(stderr, "  (in plagulis scopo datis solum"
                    " quaesita - amplia -plagulae;"
                    " ./silva/nexus.sh %s plagulam eius"
                    " invenit)\n", titulus_functionis);
            }
            redde I;
        }
        /* fructus aggregatus = parametrum primum syntheticum
         * %reditus (conventio M1 C7) - v0 scalaria solum (DECISUS
         * #5; sine hac custodia: scriptura fera per inscriptionem
         * purgamenti -> VITIUM - inventum die natali in
         * fasti_computus -> Dies) */
        si (xar_numerus(scopum->parametra) > ZEPHYRUM)
        {
            constans MedullaParametrum* primus =
                (constans MedullaParametrum*)xar_obtinere(
                    scopum->parametra, ZEPHYRUM);
            chorda* titulus_registri = (chorda*)xar_obtinere(
                scopum->registra, (i32)primus->index);

            si (   titulus_registri != NIHIL
                && chorda_aequalis_literis(*titulus_registri,
                       "reditus"))
            {
                fprintf(stderr, "interpretare: fructus aggregatus"
                    " (%s conventionem %%reditus habet) - v0"
                    " scalaria solum, dilatio nominata\n",
                    titulus_functionis);
                redde I;
            }
        }
        si (   xar_numerus(scopum->parametra)
            != numerus_argumentorum && !scopum->est_variadica)
        {
            fprintf(stderr, "CAUTIO: %d argumenta data,"
                " %d parametra exspectata\n",
                (int)numerus_argumentorum,
                (int)xar_numerus(scopum->parametra));
        }

        involucrum = (character*)piscina_allocare(piscina_ctx,
            INVOLUCRUM_MENSURA);
        si (involucrum == NIHIL) redde II;

        cursor += (i32)sprintf(involucrum + cursor,
            "modulus \"interpretare.medulla\"\n\nfunctio $main ()"
            " -> s32\n@initium:\n");

        /* literae chordarum -> loci */
        per (k = ZEPHYRUM; k < numerus_argumentorum; k++)
        {
            constans MedullaParametrum* parametrum =
                (k < xar_numerus(scopum->parametra))
                    ? (constans MedullaParametrum*)xar_obtinere(
                          scopum->parametra, k)
                    : NIHIL;
            b32 est_chorda = FALSUM;

            /* littera chordae = non-numerus (nec '-' nec digitus
             * primus) AUT parametrum monstratoris cum littera
             * textuali */
            {
                character primus = argumenta[k][ZEPHYRUM];

                si (!((primus >= '0' && primus <= '9')
                    || primus == '-' || primus == '+'
                    || primus == '.'))
                {
                    est_chorda = VERUM;
                }
            }
            si (est_chorda)
            {
                cursor += (i32)sprintf(involucrum + cursor,
                    "    %%a%u = locus $arg_%u\n", k, k);
            }
            (vacuum)parametrum;
        }

        /* vocatio */
        si (scopum->typus_reditus == MEDULLA_TYPUS_NIHIL)
        {
            cursor += (i32)sprintf(involucrum + cursor,
                "    vocare $%s", titulus_functionis);
        }
        alioquin
        {
            cursor += (i32)sprintf(involucrum + cursor,
                "    %%fr = vocare.%s $%s",
                medulla_typum_titulus(scopum->typus_reditus),
                titulus_functionis);
        }
        per (k = ZEPHYRUM; k < numerus_argumentorum; k++)
        {
            character primus = argumenta[k][ZEPHYRUM];
                  b32 est_chorda = !((primus >= '0' && primus <= '9')
                      || primus == '-' || primus == '+'
                      || primus == '.');
            constans MedullaParametrum* parametrum =
                (k < xar_numerus(scopum->parametra))
                    ? (constans MedullaParametrum*)xar_obtinere(
                          scopum->parametra, k)
                    : NIHIL;

            /* typus argumenti (B4): chorda = i64 inscriptio;
             * aliter typus parametri; sine parametro (variadica)
             * f64 si punctum, s64 aliter */
            si (est_chorda)
            {
                cursor += (i32)sprintf(involucrum + cursor,
                    ", i64 %%a%u", k);
            }
            alioquin si (   parametrum                != NIHIL
                         && _typus_fluitans(parametrum->typus)
                         && strchr(argumenta[k], '.') == NIHIL)
            {
                /* littera fluitans sine puncto: punctum addere
                 * (lector formam fluitantem postulat) */
                cursor += (i32)sprintf(involucrum + cursor,
                    ", %s %s.0",
                    medulla_typum_titulus(parametrum->typus),
                    argumenta[k]);
            }
            alioquin
            {
                constans character* typus_littera =
                    (parametrum != NIHIL)
                        ? medulla_typum_titulus(parametrum->typus)
                        : (strchr(argumenta[k], '.') != NIHIL)
                            ? "f64" : "s64";

                cursor += (i32)sprintf(involucrum + cursor,
                    ", %s %s", typus_littera, argumenta[k]);
            }
        }
        cursor += (i32)sprintf(involucrum + cursor, "\n");

        /* impressio fructus per typum reditus */
        si (scopum->typus_reditus == MEDULLA_TYPUS_NIHIL)
        {
            forma = "(vacuum)\n";
            cursor += (i32)sprintf(involucrum + cursor,
                "    vocare $printf, i64 $forma ...\n");
        }
        alioquin si (scopum->typus_reditus
                     == (s32)MEDULLA_TYPUS_F32)
        {
            forma = "%g\n";
            /* dilatare, NON extendere: vocabularium f32->f64
             * (extendere = latitudo integralis; lector clemens
             * extendere.f32.f64 accepit et bits crudos servavit -
             * denormale 5e-315 = inventum die natali) */
            cursor += (i32)sprintf(involucrum + cursor,
                "    %%frd = dilatare.f32.f64 %%fr\n"
                "    vocare $printf, i64 $forma ... f64 %%frd\n");
        }
        alioquin si (scopum->typus_reditus
                     == (s32)MEDULLA_TYPUS_F64)
        {
            forma = "%g\n";
            cursor += (i32)sprintf(involucrum + cursor,
                "    vocare $printf, i64 $forma ... f64 %%fr\n");
        }
        alioquin si (   scopum->typus_reditus >= (s32)MEDULLA_TYPUS_S8
                     && scopum->typus_reditus <= (s32)MEDULLA_TYPUS_S64)
        {
            forma = "%lld\n";
            cursor += (i32)sprintf(involucrum + cursor,
                "    vocare $printf, i64 $forma ... %s %%fr\n",
                _typus_promotus(scopum->typus_reditus));
        }
        alioquin
        {
            forma = "%llu\n";
            cursor += (i32)sprintf(involucrum + cursor,
                "    vocare $printf, i64 $forma ... %s %%fr\n",
                _typus_promotus(scopum->typus_reditus));
        }
        cursor += (i32)sprintf(involucrum + cursor,
            "    redde 0\n\n");

        /* datum formae (octeti cum NUL) */
        cursor = _datum_chordae_scribere(involucrum, cursor,
            999, forma);
        /* titulus $arg_999 -> $forma: substitutio simplex infra */
        {
            character* sedes = strstr(involucrum, "$arg_999");

            dum (sedes != NIHIL)
            {
                memcpy(sedes, "$forma  ", VIII);
                sedes = strstr(sedes, "$arg_999");
            }
        }

        /* data argumentorum chordarum */
        per (k = ZEPHYRUM; k < numerus_argumentorum; k++)
        {
            character primus = argumenta[k][ZEPHYRUM];
                  b32 est_chorda = !((primus >= '0' && primus <= '9')
                      || primus == '-' || primus == '+'
                      || primus == '.');

            si (est_chorda)
            {
                cursor = _datum_chordae_scribere(involucrum,
                    cursor, (i32)k, argumenta[k]);
            }
        }

        si (textus_petitus)
        {
            fprintf(stderr, "--- involucrum ---\n%s"
                "--- finis ---\n", involucrum);
        }

        /* lector -> conexio -> machinula */
        {
                     chorda textus_ch;
                        i32 linea_erroris = ZEPHYRUM;
             MedullaModulus* involucrum_modulus;
                      Regio* regio;
                    Conexio* conexio;
                  Machinula* machinula;
            MachinulaExitus  fructus;
            unio { constans character* c; i8* m; } u2;

            u2.c               = involucrum;
            textus_ch.datum    = u2.m;
            textus_ch.mensura  = cursor;
            involucrum_modulus = medulla_textum_legere(piscina_ctx,
                textus_ch, &linea_erroris);
            si (involucrum_modulus == NIHIL)
            {
                fprintf(stderr, "interpretare: involucrum non"
                    " lectum (linea %d) - VITIUM GENERATORIS:\n%s",
                    (int)linea_erroris, involucrum);
                redde II;
            }

            regio = regio_generare(piscina_ctx);
            si (regio == NIHIL)
            {
                fprintf(stderr, "interpretare: regio negata: %s\n",
                    regio_causa_ultima());
                redde II;
            }
            conexio = conexio_creare(piscina_ctx, regio);
            per (k = ZEPHYRUM; k < xar_numerus(moduli_mundi); k++)
            {
                MedullaModulus* modulus_k = *(MedullaModulus**)
                    xar_obtinere(moduli_mundi, k);

                si (!conexio_modulum_addere(conexio, modulus_k))
                {
                    constans chorda* symbolum =
                        conexio_querela_symbolum(conexio);

                    fprintf(stderr, "interpretare: modulus non"
                        " additus: %.*s (%.*s)\n",
                        (int)modulus_k->titulus.mensura,
                        (constans character*)modulus_k->titulus.datum,
                        symbolum != NIHIL ? (int)symbolum->mensura : 0,
                        symbolum != NIHIL
                            ? (constans character*)symbolum->datum
                            : "");
                    redde II;
                }
            }
            si (   !conexio_modulum_addere(conexio,
                    involucrum_modulus)
                || !conexio_nectere(conexio))
            {
                constans chorda* symbolum =
                    conexio_querela_symbolum(conexio);

                fprintf(stderr, "interpretare: nexus fractus"
                    " (%.*s) - amplia -plagulae?\n",
                    (int)symbolum->mensura,
                    (constans character*)symbolum->datum);
                redde II;
            }
            machinula = machinula_creare(piscina_ctx, conexio,
                regio);
            si (machinula == NIHIL)
            {
                fprintf(stderr, "interpretare: machinula deest\n");
                redde II;
            }
            /* lineae semper (M3 DECISUS 9) - involucrum sine
             * lineis (textuale, origo NIHIL) */
            per (k = ZEPHYRUM; k < xar_numerus(lineae_mundi); k++)
            {
                MedullaLineae* lineae_k = *(MedullaLineae**)
                    xar_obtinere(lineae_mundi, k);

                si (lineae_k != NIHIL)
                {
                    machinula_lineas_praebere(machinula, (s32)k,
                        lineae_k);
                }
            }
            /* -nativum (M5 T7): scopus (et vocatae eius) per dorsum
             * compilatur; $main involucri interpretatum manet et
             * scopum nativum vocat. Recusatio: causa nominata, cursus
             * interpretatus, exitus immutatus. */
            si (nativum_petitum)
            {
                chorda titulus_scopi;
                chorda causa_nativi;
                   b32 compilata;
                unio { constans character* c; i8* m; } iunctio;

                iunctio.c            = titulus_functionis;
                titulus_scopi.datum  = iunctio.m;
                titulus_scopi.mensura =
                    (i32)strlen(titulus_functionis);
                causa_nativi.datum    = NIHIL;
                causa_nativi.mensura  = ZEPHYRUM;
                tempus_compilationis  = _horologium_microsecunda();
                compilata = machinula_nativum_compilare(machinula,
                    titulus_scopi, &causa_nativi);
                tempus_compilationis = _horologium_microsecunda()
                    - tempus_compilationis;
                si (compilata)
                {
                    fprintf(stderr, "nativum: %s compilata\n",
                        titulus_functionis);
                }
                alioquin
                {
                    fprintf(stderr, "nativum recusatum: %.*s -"
                        " interpretata curritur\n",
                        (int)causa_nativi.mensura,
                        (causa_nativi.datum != NIHIL)
                            ? (constans character*)causa_nativi.datum
                            : "");
                }
            }
#ifndef _WIN32
            si (mora_secunda > 0U)
            {
                (vacuum)alarm(mora_secunda);
            }
#endif
            {
                chorda titulus_main;
                unio { constans character* c; i8* m; } um;

                um.c                  = "main";
                titulus_main.datum    = um.m;
                titulus_main.mensura  = IV;
                tempus_cursus         = _horologium_microsecunda();
                fructus = machinula_currere(machinula,
                    titulus_main);
                tempus_cursus = _horologium_microsecunda()
                    - tempus_cursus;
            }
#ifndef _WIN32
            (vacuum)alarm(0U);
#endif
            fflush(stdout);
            si (tempus_petitum)
            {
                fprintf(stderr, "[tempus  cursus %lld us  compilatio"
                    " %lld us]\n", (longus longus)tempus_cursus,
                    (longus longus)tempus_compilationis);
            }

            si (fructus.genus == MACHINULA_BENE)
            {
                fprintf(stderr, "[BENE  %llu instructiones]\n",
                    (insignatus longus longus)
                        machinula_numerus_instructionum(machinula));
                redde ZEPHYRUM;
            }
            {
                constans character* genera[] = { "BENE", "SISTERE",
                    "DECIPULA", "VITIUM", "PAUSA", "RECUSATIO" };

                fprintf(stderr, "[%s: %.*s]\n",
                    genera[fructus.genus],
                    (int)fructus.nuntius.mensura,
                    (constans character*)fructus.nuntius.datum);
            }
            redde I;
        }
    }
}
