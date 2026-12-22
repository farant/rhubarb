/* census_nativus.c - census dorsi nativi (officina M5b II.4, spec C4)
 *
 * Mundum cursoris onerat (idem lexicon, eaedem bibliothecae per
 * bibliothecae_mundum_totum, comites probationum), deinde OMNEM
 * functionem mundi per dorsum nativum compilare temptat et refert:
 * lineam unam per CAUSAM RADICALEM recusationis (ordine numeri),
 * deinde summam
 *
 *   === CENSUS NATIVUS: N compilatae | M recusatae / K (P%) ===
 *
 * CAUSA RADICALIS. Dorsum vocantem cuius vocata functio domus
 * recusata est textu 'vocat $x interpretatum' recusat - textus causam
 * veram celat. Census catenam sequitur:
 *   - x functio mundi et ipsa recusata: vocans sub causa radicali
 *     ipsius x numeratur;
 *   - 'vocat $x: aedificatum deest' (M5b II.9: x in mundo nexo non
 *     est - functio hospitis sine aedificato, aut functio domus extra
 *     mundum: vendor, .m): 'vocatum absens: x' - linea una per
 *     titulum;
 *   - catena ad functionem iam in catena redit: 'recursio mutua'
 *     (a M5b II.8 dorsum circulos ut greges compilat - linea haec
 *     vacua esse debet);
 *   - 'circulus: $m recusatum: <causa>' (grex cuius membrum m
 *     recusatum est; membra omnia textum eundem ferunt): radix est
 *     radix causae INTERIORIS, a membro m quaesita;
 *   - x functio mundi non est (functio hospitis sine aedificato, aut
 *     functio domus extra mundum: vendor, .m): 'vocatum absens: x'
 *     - linea una per titulum;
 *   - textus alius quilibet causa radicalis ipse est.
 *
 * -tsv <via>: linea una per functionem,
 *   modulus TAB functio TAB sententia TAB causa TAB radix
 *   (sententia COMPILATA aut RECUSATA; causa = textus dorsi).
 * -minimum <P>: exitus I si pars compilata infra P centesimas.
 * -fons <via>: mundus ex plagula UNA (fixum probationis; sine
 *   bibliothecis, sine comitibus).
 *
 * Tabula et summa in stdout; notae mundi in stderr.
 *
 * Usus: ./officina/census_nativus.sh [-tsv <via>] [-minimum <P>]
 *           [-fons <via>]          (ex radice repositorii)
 * Exitus: 0 = bene | 1 = infra minimum | 2 = usus aut mundus
 */

#include "postulata_posix.h"
#include "officina_demissio.h"
#include "officina_conexio.h"
#include "officina_machinula.h"
#include "officina_effugium.h"
#include "officina_dorsum.h"
#include "tabula_dispersa.h"
#include "iter_directoria.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "lectiones.h"
#include "bibliothecae.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* ==================================================
 * Status globalis
 * ================================================== */

hic_manens i32 mensura_maxima = 4194304;

hic_manens SilvaParsura*   systema_parsura = NIHIL;
hic_manens SilvaSemantica* systema_semantica = NIHIL;

hic_manens Piscina* piscina_officinae = NIHIL;
hic_manens Xar* moduli_mundi = NIHIL;            /* MedullaModulus* */

#define SENTENTIA_IGNOTA   0
#define SENTENTIA_IN_OPERE I
#define SENTENTIA_FACTA    II

/* sententia de functione una (index conexionis) */
nomen structura {
       b32 compilata;
    chorda causa;      /* textus dorsi; vacuus si compilata */
    chorda radix;      /* causa radicalis; vacua si compilata */
       s32 status;     /* SENTENTIA_* (quaesitio radicis) */
} Sententia;

/* linea tabulae: causa radicalis et numerus functionum */
nomen structura {
    chorda radix;
      long numerus;
} LineaCensus;


/* ==================================================
 * Mundus (exscriptum cursoris - idem lexicon, eaedem plagulae)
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

hic_manens MedullaModulus*
_plagulam_demittere (
    constans SilvaContextus* ctx,
         constans character* via)
{
              FILE* pl;
              long  mensura_l;
               i32  mensura;
      SilvaPiscina* piscina_arboris;
                i8* fons;
      SilvaParsura* parsura;
     SilvaOraculum* oraculum;
    SilvaSemantica* sem;
    MedullaModulus* modulus;
            chorda  titulus_moduli;
    unio { constans character* c; i8* m; } u;

    pl = lectiones_fopen(via, "rb");
    si (pl == NIHIL)
    {
        redde NIHIL;
    }
    fseek(pl, 0L, SEEK_END);
    mensura_l = ftell(pl);
    fseek(pl, 0L, SEEK_SET);
    si (mensura_l < 0L)
    {
        fclose(pl);
        redde NIHIL;
    }
    mensura = (i32)mensura_l;
    si (mensura > mensura_maxima)
    {
        fprintf(stderr, "[PRAETERMISSA mensura] %s\n", via);
        fclose(pl);
        redde NIHIL;
    }
    piscina_arboris = silva_piscina_generare_dynamicum(
        "census_arbor", 8388608);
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
    u.m      = fons;
    parsura  = silva_c89_parsare_cum_contextu(piscina_arboris, ctx,
        via, u.c, (unsigned int)mensura, oraculum);
    si (   parsura == NIHIL || !parsura->successus
        || parsura->numerus_errorum > ZEPHYRUM)
    {
        fprintf(stderr, "[PARSURA FRACTA] %s\n", via);
        silva_piscina_destruere(piscina_arboris);
        redde NIHIL;
    }
    sem = silva_c89_semantica_analysare_clausa(piscina_arboris,
        parsura, systema_parsura, oraculum, SILVA_CLAUSURA_ORDINARIA,
        NIHIL);
    si (sem == NIHIL)
    {
        fprintf(stderr, "[SEMANTICA FRACTA] %s\n", via);
        silva_piscina_destruere(piscina_arboris);
        redde NIHIL;
    }
    u.c                     = via;
    titulus_moduli.datum    = (i8*)chorda_ut_cstr(
        chorda_ex_literis(via, piscina_officinae), piscina_officinae);
    titulus_moduli.mensura  = (i32)strlen(via);
    modulus = demissio_currere(piscina_officinae, parsura, sem,
        titulus_moduli);
    si (modulus == NIHIL)
    {
        fprintf(stderr, "[DEMISSIO RUIT] %s\n", via);
    }
    silva_piscina_destruere(piscina_arboris);
    redde modulus;
}

hic_manens vacuum
_modulum_addere (
    MedullaModulus* modulus)
{
    si (modulus != NIHIL)
    {
        MedullaModulus** locellus = xar_addere(moduli_mundi);

        *locellus = modulus;
    }
}

/* tituli in ambulatione capitum praetermissi */
hic_manens constans character* constans CAPITA_PRAETERMITTENDA[] = {
    "build", ".git", "results", "node_modules", NIHIL
};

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
    CapitaAmbulatio* a    = (CapitaAmbulatio*)contextus;
          character* via  = chorda_ut_cstr(via_plena, a->piscina);
          character* titulus = chorda_ut_cstr(introitus->titulus,
                                   a->piscina);
             chorda clavis;
             chorda textus;

    si (via == NIHIL || titulus == NIHIL)
    {
        redde DIRECTORIUM_AMBULATOR_PERGE;
    }
    clavis = chorda_ex_literis(titulus, a->piscina);
    si (tabula_dispersa_continet(a->visa, clavis))
    {
        redde DIRECTORIUM_AMBULATOR_PERGE;
    }
    textus = filum_legere_totum(via, a->piscina);
    si (   textus.datum != NIHIL
        && silva_contextus_praebere(a->ctx, titulus,
               (constans character*)textus.datum,
               (unsigned int)textus.mensura))
    {
        (vacuum)tabula_dispersa_inserere(a->visa, clavis, NIHIL);
    }
    redde DIRECTORIUM_AMBULATOR_PERGE;
}

/* mundus totus cursoris: bibliothecae_mundum_totum */
hic_manens b32
_mundum_demittere (
    constans SilvaContextus* ctx)
{
         Piscina* temporaria;
    Bibliothecae* b;
          chorda  causa;
             Xar* viae;
             Xar* omissa      = NIHIL;
             Xar* praeterita  = NIHIL;
             i32  i;

    temporaria = piscina_generare_dynamicum("census_bibliothecae",
        1048576);
    si (temporaria == NIHIL)
    {
        redde FALSUM;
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
        fprintf(stderr, "census: mundus derivari nequit: %.*s\n",
            (int)causa.mensura, (constans character*)causa.datum);
        piscina_destruere(temporaria);
        redde FALSUM;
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
        _modulum_addere(_plagulam_demittere(ctx,
            chorda_ut_cstr(*(chorda*)xar_obtinere(viae, i),
                piscina_officinae)));
    }
    piscina_destruere(temporaria);
    redde VERUM;
}

/* comites probationum: plagulae .c sub probationes/ quae probatio_*
 * NON sunt (data suitarum) - in mundo cursoris stant, ergo hic */
hic_manens vacuum
_comites_demittere (
    constans SilvaContextus* ctx)
{
     DirectoriumIterator* iter = directorium_iterator_aperire(
                                     "probationes", piscina_officinae);
    DirectoriumIntroitus* intro;

    si (iter == NIHIL)
    {
        redde;
    }
    dum ((intro = directorium_iterator_proximum(iter)) != NIHIL)
    {
             character* titulus = chorda_ut_cstr(intro->titulus,
                                      piscina_officinae);
             character via[CCLVI];
        memoriae_index m;

        si (titulus == NIHIL)
        {
            perge;
        }
        m = strlen(titulus);
        si (   titulus[ZEPHYRUM]                 == '.'
            || strncmp(titulus, "probatio_", IX) == ZEPHYRUM
            || m < III || titulus[m - II] != '.'
            || titulus[m - I]                    != 'c'
            || m + XVI                           >= CCLVI)
        {
            perge;
        }
        sprintf(via, "probationes/%s", titulus);
        _modulum_addere(_plagulam_demittere(ctx, via));
    }
    directorium_iterator_claudere(iter);
}


/* ==================================================
 * Causa radicalis
 * ================================================== */

#define PRAEFIXUM_VOCAT  "vocat $"
#define SUFFIXUM_VOCAT   " interpretatum"
#define SUFFIXUM_DEEST   ": aedificatum deest"
#define RADIX_RECURSIO   "recursio mutua"
#define RADIX_ABSENS     "vocatum absens: "
/* dorsum titulum vocati in textu ad LXXX octetos truncat */
#define TITULUS_IN_CAUSA LXXX

/* 'vocat $x<suffixum>' -> x (in loco); FALSUM si forma alia */
hic_manens b32
_vocatum_ex_causa (
                chorda  causa,
    constans character* suffixum_textus,
                chorda* vocatum_out)
{
    i32 praefixum  = (i32)strlen(PRAEFIXUM_VOCAT);
    i32 suffixum   = (i32)strlen(suffixum_textus);

    si (   causa.mensura <= praefixum + suffixum
        || memcmp(causa.datum, PRAEFIXUM_VOCAT,
               (memoriae_index)praefixum) != ZEPHYRUM
        || memcmp(causa.datum + causa.mensura - suffixum,
               suffixum_textus, (memoriae_index)suffixum) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    vocatum_out->datum    = causa.datum + praefixum;
    vocatum_out->mensura  = causa.mensura - praefixum - suffixum;
    redde VERUM;
}

#define PRAEFIXUM_CIRCULI "circulus: $"
#define MEDIUM_CIRCULI    " recusatum: "

/* 'circulus: $m recusatum: <causa>' -> m et causa interior (in
 * loco); FALSUM si forma alia */
hic_manens b32
_circulum_ex_causa (
    chorda  causa,
    chorda* membrum_out,
    chorda* interior_out)
{
    i32 praefixum  = (i32)strlen(PRAEFIXUM_CIRCULI);
    i32 medium     = (i32)strlen(MEDIUM_CIRCULI);
    i32 p;

    si (   causa.mensura <= praefixum + medium
        || memcmp(causa.datum, PRAEFIXUM_CIRCULI,
               (memoriae_index)praefixum) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (p = praefixum; p + medium <= causa.mensura; p++)
    {
        si (memcmp(causa.datum + p, MEDIUM_CIRCULI,
                (memoriae_index)medium) == ZEPHYRUM)
        {
            membrum_out->datum     = causa.datum + praefixum;
            membrum_out->mensura   = p - praefixum;
            interior_out->datum    = causa.datum + p + medium;
            interior_out->mensura  = causa.mensura - p - medium;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* titulus (ad LXXX truncatus, ut dorsum scribit) == vocatum? */
hic_manens b32
_titulus_congruit (
    chorda titulus,
    chorda vocatum)
{
    i32 mensura = titulus.mensura < TITULUS_IN_CAUSA
        ? titulus.mensura : TITULUS_IN_CAUSA;

    redde (b32)(   mensura == vocatum.mensura
                && memcmp(titulus.datum, vocatum.datum,
                       (memoriae_index)mensura) == ZEPHYRUM);
}

/* Vocationes directas functionis ambulat et eam invenit cuius
 * titulus in causa stat (resolutio per modulum VOCANTIS: staticae
 * eiusdem tituli in modulis aliis non confunduntur). Fructus: index
 * functionis vocatae (>= 0), -I si vocatum functio mundi non est,
 * -II si nulla vocatio congruit. */
hic_manens s32
_vocatam_quaerere (
    constans Conexio* conexio,
                 s32  index,
              chorda  vocatum)
{
    constans ConexioFunctioNexa* nexa = conexio_functionem_obtinere(
        conexio, (s64)index);
        constans MedullaFunctio* f = nexa->functio;
                            i32  b;
                            i32  j;

    per (b = ZEPHYRUM; b < (i32)xar_numerus(f->blocci); b++)
    {
        constans MedullaBloccus* bloccus = xar_obtinere(f->blocci, b);

        per (j = ZEPHYRUM;
             j < (i32)xar_numerus(bloccus->instructiones); j++)
        {
            constans MedullaInstructio* ins = xar_obtinere(
                bloccus->instructiones, j);
              constans ConexioSymbolum* symbolum;
                                   s32  globale;

            si (   ins->op      != MEDULLA_OP_VOCARE
                || ins->a.genus != MEDULLA_OPERANDUM_SYMBOLUM)
            {
                perge;
            }
            globale = conexio_symbolum_globale(conexio,
                nexa->modulus_index, ins->a.datum.index);
            si (globale < ZEPHYRUM)
            {
                perge;
            }
            symbolum = conexio_symbolum_obtinere(conexio, globale);
            si (   symbolum->genus == CONEXIO_SYMBOLUM_FUNCTIO
                && symbolum->sedes != NIHIL)
            {
                s32 vocata = (s32)((constans ConexioDescriptor*)
                    symbolum->sedes)->index;

                si (   _titulus_congruit(symbolum->titulus, vocatum)
                    || _titulus_congruit(conexio_functionem_obtinere(
                           conexio, (s64)vocata)->functio->titulus,
                           vocatum))
                {
                    redde vocata;
                }
                perge;
            }
            si (_titulus_congruit(symbolum->titulus, vocatum))
            {
                redde -I;
            }
        }
    }
    redde -II;
}

/* causam radicalem functionis recusatae ponit (memorata) */
hic_manens chorda
_radicem_quaerere (
    constans Conexio* conexio,
           Sententia* sententiae,
                 s32  index,
             Piscina* piscina)
{
    Sententia* s        = &sententiae[index];
       chorda  efficax  = s->causa;   /* causa cuius radix quaeritur */
          s32  fons     = index;      /* functio cuius vocatio est */
       chorda  membrum;
       chorda  causa_interior;
       chorda  vocatum;
          s32  vocata;

    si (s->status == SENTENTIA_FACTA)
    {
        redde s->radix;
    }
    s->status = SENTENTIA_IN_OPERE;
    si (_circulum_ex_causa(s->causa, &membrum, &causa_interior))
    {
        /* grex recusatus: causa interior membri nominati est. Membrum
         * = functio eiusdem textus (grex totus eum fert) cuius
         * titulus congruit */
        i32 numerus = conexio_numerus_functionum(conexio);
        i32 j;

        efficax = causa_interior;
        per (j = ZEPHYRUM; j < numerus; j++)
        {
            si (   !sententiae[j].compilata
                && chorda_aequalis(sententiae[j].causa, s->causa)
                && _titulus_congruit(conexio_functionem_obtinere(
                       conexio, (s64)j)->functio->titulus, membrum))
            {
                fons = (s32)j;
                frange;
            }
        }
    }
    s->radix = efficax;
    si (_vocatum_ex_causa(efficax, SUFFIXUM_DEEST, &vocatum))
    {
        /* dorsum ipsum dicit: vocata in mundo non est */
        s->radix = chorda_concatenare(
            chorda_ex_literis(RADIX_ABSENS, piscina), vocatum, piscina);
    }
    alioquin si (_vocatum_ex_causa(efficax, SUFFIXUM_VOCAT, &vocatum))
    {
        vocata = _vocatam_quaerere(conexio, fons, vocatum);
        si (vocata == -I)
        {
            s->radix = chorda_concatenare(
                chorda_ex_literis(RADIX_ABSENS, piscina), vocatum,
                piscina);
        }
        alioquin si (vocata >= ZEPHYRUM)
        {
            si (sententiae[vocata].status == SENTENTIA_IN_OPERE)
            {
                s->radix = chorda_ex_literis(RADIX_RECURSIO, piscina);
            }
            alioquin si (!sententiae[vocata].compilata)
            {
                s->radix = _radicem_quaerere(conexio, sententiae,
                    vocata, piscina);
            }
        }
    }
    s->status = SENTENTIA_FACTA;
    redde s->radix;
}

/* ordo tabulae: numerus descendens, deinde textus ascendens */
hic_manens s32
_lineas_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    constans LineaCensus* la = (constans LineaCensus*)a;
    constans LineaCensus* lb = (constans LineaCensus*)b;

    si (la->numerus != lb->numerus)
    {
        redde la->numerus > lb->numerus ? -I : I;
    }
    redde (s32)chorda_comparare(la->radix, lb->radix);
}


/* ==================================================
 * Principale
 * ================================================== */

s32
principale (
      integer   argc,
    character** argv)
{
    constans character* via_tabulae  = NIHIL;
    constans character* via_fontis   = NIHIL;
                  long  minimum      = -1L;
               integer  a;
               Piscina* piscina_ctx;
          SilvaPiscina* piscina_silvae_ctx;
        SilvaContextus* ctx;
                 Regio* regio;
               Conexio* conexio;
             Machinula* machinula;
        OfficinaDorsum* dorsum;
             Sententia* sententiae;
                   Xar* lineae;
                chorda  causa;
                   i32  numerus;
                   i32  i;
                  long  compilatae = 0L;

    per (a = I; a < argc; a++)
    {
        si (strcmp(argv[a], "-tsv") == ZEPHYRUM && a + I < argc)
        {
            a++;
            via_tabulae = argv[a];
        }
        alioquin si (   strcmp(argv[a], "-fons") == ZEPHYRUM
                     && a + I < argc)
        {
            a++;
            via_fontis = argv[a];
        }
        alioquin si (   strcmp(argv[a], "-minimum") == ZEPHYRUM
                     && a + I < argc)
        {
            character* finis = NIHIL;

            a++;
            minimum = strtol(argv[a], &finis, X);
            si (   finis == argv[a] || *finis != '\0' || minimum < 0L
                || minimum > 100L)
            {
                fprintf(stderr, "census: -minimum numerum 0..100"
                    " poscit: %s\n", argv[a]);
                redde II;
            }
        }
        alioquin
        {
            /* optio ignota (aut argumento carens) ANTE mundum */
            fprintf(stderr, "census: optio ignota: %s\n", argv[a]);
            redde II;
        }
    }
    si (via_fontis != NIHIL && !filum_existit(via_fontis))
    {
        fprintf(stderr, "census: plagula deest: %s\n", via_fontis);
        redde II;
    }

    piscina_ctx = piscina_generare_dynamicum("census_ctx", 8388608);
    piscina_silvae_ctx = silva_piscina_generare_dynamicum(
        "census_silva_ctx", 8388608);
    piscina_officinae = piscina_generare_dynamicum("census_officina",
        16777216);
    si (   piscina_ctx       == NIHIL || piscina_silvae_ctx == NIHIL
        || piscina_officinae == NIHIL)
    {
        fprintf(stderr, "census: piscina deest\n");
        redde II;
    }
    ctx = silva_contextus_creare(piscina_silvae_ctx);
    moduli_mundi = xar_creare(piscina_ctx,
        (i32)magnitudo(MedullaModulus*));
    si (ctx == NIHIL || moduli_mundi == NIHIL)
    {
        fprintf(stderr, "census: contextus deest\n");
        redde II;
    }

    /* lexicon officinae: ISO + POSIX + suffixum (ut cursor) */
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
            fprintf(stderr, "census: systema deest (curre ex radice"
                " repositorii)\n");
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
                    fprintf(stderr, "census: %s deest\n", via_hospitis);
                    redde II;
                }
                compositum = silva_lexicon_hospitis_componere(
                    piscina_silvae_ctx, fons_posix, (i32)m_posix,
                    fons_hospitis,
                    (i32)m_hospitis, &m_compositi, NIHIL, causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr, "census: lexicon hospitis: %s\n",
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
                    fprintf(stderr, "census: %s deest\n", via_hospitis);
                    redde II;
                }
                compositum = silva_lexicon_hospitis_componere(
                    piscina_silvae_ctx, fons_iso, (i32)m_iso,
                    fons_hospitis,
                    (i32)m_hospitis, &m_compositi, NIHIL, causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr, "census: lexicon hospitis: %s\n",
                        causa);
                    redde II;
                }
                fons_iso  = compositum;
                m_iso     = (long)m_compositi;
            }
        }
        fons_sys = officina_lexicon_componere(piscina_ctx, fons_iso,
            m_iso, fons_posix, m_posix, &mensura_sys);
        si (   fons_sys == NIHIL
            || !silva_contextus_lexicon_addere(ctx, "systema_c89.h",
                   fons_sys, (unsigned int)mensura_sys))
        {
            fprintf(stderr, "census: lexicon non additum\n");
            redde II;
        }
        systema_parsura = silva_c89_parsare(piscina_silvae_ctx,
            "systema_c89.h", fons_sys, (unsigned int)mensura_sys,
            NIHIL);
        si (   systema_parsura == NIHIL
            || systema_parsura->numerus_errorum > ZEPHYRUM)
        {
            fprintf(stderr, "census: systema non parsatum\n");
            redde II;
        }
        systema_semantica = silva_c89_semantica_analysare(
            piscina_silvae_ctx, systema_parsura);
        si (systema_semantica == NIHIL)
        {
            fprintf(stderr, "census: systema non analysatum\n");
            redde II;
        }
    }

    /* praepassus capitum (inclusio vera) */
    {
        CapitaAmbulatio ambulatio;

        ambulatio.ctx      = ctx;
        ambulatio.piscina  = piscina_ctx;
        ambulatio.visa     = tabula_dispersa_creare_chorda(piscina_ctx,
            DXII);
        si (ambulatio.visa == NIHIL)
        {
            fprintf(stderr, "census: tabula deest\n");
            redde II;
        }
        (vacuum)directorium_fontes_ambulare(".", ".h",
            CAPITA_PRAETERMITTENDA, _caput_visum, &ambulatio,
            piscina_ctx);
    }

    si (via_fontis != NIHIL)
    {
        _modulum_addere(_plagulam_demittere(ctx, via_fontis));
    }
    alioquin
    {
        si (!_mundum_demittere(ctx))
        {
            redde II;
        }
        _comites_demittere(ctx);
    }
    si (xar_numerus(moduli_mundi) == ZEPHYRUM)
    {
        fprintf(stderr, "census: mundus vacuus\n");
        redde II;
    }

    /* nexus + machinula (decipulas notas in aedificata vertit - sine
     * ea omnis vocatio libc 'absens' videretur) + dorsum proprium */
    regio = regio_generare(piscina_ctx);
    si (regio == NIHIL)
    {
        fprintf(stderr, "census: regio negata: %s\n",
            regio_causa_ultima());
        redde II;
    }
    conexio = conexio_creare(piscina_ctx, regio);
    per (i = ZEPHYRUM; i < xar_numerus(moduli_mundi); i++)
    {
        si (!conexio_modulum_addere(conexio,
                *(MedullaModulus**)xar_obtinere(moduli_mundi, i)))
        {
            fprintf(stderr, "census: modulus addi nequit\n");
            redde II;
        }
    }
    si (!conexio_nectere(conexio))
    {
        constans chorda* symbolum = conexio_querela_symbolum(conexio);

        fprintf(stderr, "census: nexus fractus (%.*s)\n",
            (int)symbolum->mensura,
            (constans character*)symbolum->datum);
        redde II;
    }
    machinula      = machinula_creare(piscina_ctx, conexio, regio);
    causa.datum    = NIHIL;
    causa.mensura  = ZEPHYRUM;
    si (   machinula == NIHIL
        || !officina_effugium_parare(piscina_ctx, &causa))
    {
        fprintf(stderr, "census: dorsum parari nequit: %.*s\n",
            (int)causa.mensura, (constans character*)causa.datum);
        redde II;
    }
    dorsum = officina_dorsum_creare(piscina_ctx, conexio,
        officina_effugium_area());
    numerus = conexio_numerus_functionum(conexio);
    sententiae = piscina_allocare(piscina_ctx,
        (memoriae_index)(numerus + I) * magnitudo(Sententia));
    si (dorsum == NIHIL || sententiae == NIHIL)
    {
        fprintf(stderr, "census: dorsum creari nequit\n");
        redde II;
    }
    memset(sententiae, ZEPHYRUM,
        (memoriae_index)(numerus + I) * magnitudo(Sententia));
    fprintf(stderr, "mundus:      %ld moduli | %ld functiones\n",
        (long)xar_numerus(moduli_mundi), (long)numerus);

    /* compilatio: omnis functio, ordine conexionis */
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        causa.datum    = NIHIL;
        causa.mensura  = ZEPHYRUM;
        si (officina_dorsum_compilare(dorsum, (s32)i, &causa))
        {
            sententiae[i].compilata  = VERUM;
            sententiae[i].status     = SENTENTIA_FACTA;
            compilatae++;
        }
        alioquin
        {
            sententiae[i].causa = (causa.mensura > ZEPHYRUM)
                ? chorda_transcribere(causa, piscina_ctx)
                : chorda_ex_literis("causa non data", piscina_ctx);
        }
    }

    /* causae radicales + tabula */
    lineae = xar_creare(piscina_ctx, (i32)magnitudo(LineaCensus));
    {
        TabulaDispersa* loci = tabula_dispersa_creare_chorda(
            piscina_ctx, DXII);

        si (lineae == NIHIL || loci == NIHIL)
        {
            fprintf(stderr, "census: tabula deest\n");
            redde II;
        }
        per (i = ZEPHYRUM; i < numerus; i++)
        {
                 chorda  radix;
                 vacuum* inventa = NIHIL;
            LineaCensus* linea;

            si (sententiae[i].compilata)
            {
                perge;
            }
            radix = _radicem_quaerere(conexio, sententiae, (s32)i,
                piscina_ctx);
            si (tabula_dispersa_invenire(loci, radix, &inventa))
            {
                linea = (LineaCensus*)inventa;
            }
            alioquin
            {
                linea = piscina_allocare(piscina_ctx,
                    magnitudo(LineaCensus));
                si (linea == NIHIL)
                {
                    redde II;
                }
                linea->radix    = radix;
                linea->numerus  = 0L;
                (vacuum)tabula_dispersa_inserere(loci, radix, linea);
                *(LineaCensus**)xar_addere(lineae) = linea;
            }
            linea->numerus++;
        }
    }

    /* tabula ordinata + summa */
    {
                i32  numerus_linearum = xar_numerus(lineae);
        LineaCensus* ordinatae = piscina_allocare(piscina_ctx,
            (memoriae_index)(numerus_linearum + I)
                * magnitudo(LineaCensus));
               long decimae;

        si (ordinatae == NIHIL)
        {
            redde II;
        }
        per (i = ZEPHYRUM; i < numerus_linearum; i++)
        {
            ordinatae[i] = **(LineaCensus**)xar_obtinere(lineae, i);
        }
        qsort(ordinatae, (memoriae_index)numerus_linearum,
            magnitudo(LineaCensus), _lineas_comparare);
        per (i = ZEPHYRUM; i < numerus_linearum; i++)
        {
            imprimere("%5ld  %.*s\n", ordinatae[i].numerus,
                (int)ordinatae[i].radix.mensura,
                (constans character*)ordinatae[i].radix.datum);
        }
        decimae = (numerus > ZEPHYRUM)
            ? compilatae * 1000L / (long)numerus : 0L;
        imprimere("=== CENSUS NATIVUS: %ld compilatae | %ld recusatae"
            " / %ld (%ld.%ld%%) ===\n", compilatae,
            (long)numerus - compilatae, (long)numerus, decimae / 10L,
            decimae % 10L);
    }

    /* -tsv: linea una per functionem */
    si (via_tabulae != NIHIL)
    {
        ChordaAedificator* aed = chorda_aedificator_creare(
            piscina_ctx, 65536);

        si (aed == NIHIL)
        {
            redde II;
        }
        per (i = ZEPHYRUM; i < numerus; i++)
        {
            constans ConexioFunctioNexa* nexa =
                conexio_functionem_obtinere(conexio, (s64)i);

            chorda_aedificator_appendere_chorda(aed,
                conexio_modulum_obtinere(conexio,
                    nexa->modulus_index)->titulus);
            chorda_aedificator_appendere_character(aed, '\t');
            chorda_aedificator_appendere_chorda(aed,
                nexa->functio->titulus);
            chorda_aedificator_appendere_literis(aed,
                sententiae[i].compilata ? "\tCOMPILATA\t"
                                        : "\tRECUSATA\t");
            chorda_aedificator_appendere_chorda(aed,
                sententiae[i].causa);
            chorda_aedificator_appendere_character(aed, '\t');
            chorda_aedificator_appendere_chorda(aed,
                sententiae[i].radix);
            chorda_aedificator_appendere_character(aed, '\n');
        }
        si (!filum_scribere(via_tabulae,
                chorda_aedificator_spectare(aed)))
        {
            fprintf(stderr, "census: tabula scribi nequit: %s\n",
                via_tabulae);
            redde II;
        }
    }

    si (   minimum >= 0L
        && compilatae * 100L < minimum * (long)numerus)
    {
        fprintf(stderr, "census: pars compilata infra minimum"
            " (%ld%%)\n", minimum);
        redde I;
    }
    redde ZEPHYRUM;
}
