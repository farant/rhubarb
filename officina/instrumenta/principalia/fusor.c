/* fusor.c - Instrumentum fusionis corporis (M1b D)
 *
 * "Percursus officinae": omnem plagulam .c repositorii per fistulam
 * plenam fundit - parse (contextu + lexico systematis) -> sem1 ->
 * clausura -> recanonicare -> sem2 -> DEMISSIO -> scriptura ->
 * lector -> scriptura (circulus byte-idem). Fistula bis-analysans
 * ex percurso exscripta (silva.h superficie publica).
 *
 * Vectis M1b: 0 ruinae; sistere OMNES classificatae (per causam
 * numeratae - hoc instrumentum EST classificatio); circuli
 * byte-idem. Praetermissio ALTA voce (tectum mensurae percursus).
 *
 * Usus: ./officina/fusor.sh [radix] [-omnia] [-v]
 *       (ex radice repositorii)
 */

#include "postulata_posix.h"
#include "officina_demissio.h"
#include "officina_medulla_textus.h"
#include "tabula_dispersa.h"
#include "iter_directoria.h"
#include "lectiones.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


/* ==================================================
 * Status globalis
 * ================================================== */

hic_manens b32 verbosa = FALSUM;
hic_manens i32 mensura_maxima = 4194304;   /* -omnia = sine tecto */
hic_manens constans character* causa_quaesita = NIHIL;
hic_manens constans character* textus_quaesitus = NIHIL;

/* linea primi lexematis subarboris (probatio -causa) */
hic_manens unsigned int
_linea_nodi (
    constans SilvaNodus* nodus,
                    i32  profunditas)
{
    i32 i;

    si (nodus == NIHIL || profunditas > XXXII)
    {
        redde 0;
    }
    per (i = ZEPHYRUM; i < (i32)nodus->numerus_locorum; i++)
    {
        constans SilvaValor* v = &nodus->loci[i];

        si (v->genus == SILVA_VALOR_TOKEN && v->datum.token != NIHIL)
        {
            redde v->datum.token->linea;
        }
        si (v->genus == SILVA_VALOR_NODUS)
        {
            unsigned int linea = _linea_nodi(v->datum.nodus,
                profunditas + I);

            si (linea > 0)
            {
                redde linea;
            }
        }
    }
    redde 0;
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

hic_manens long plagulae = 0L;
hic_manens long praetermissae = 0L;
hic_manens long parsurae_fractae = 0L;
hic_manens long ruinae_demissionis = 0L;
hic_manens long summa_functionum = 0L;
hic_manens long summa_datorum = 0L;
hic_manens long summa_instructionum = 0L;
hic_manens long summa_sistentium = 0L;
hic_manens long plagulae_cum_sistere = 0L;
hic_manens long circuli = 0L;
hic_manens long circuli_fracti = 0L;
hic_manens duplex summa_octetorum = 0.0;
hic_manens duplex ms_arboris = 0.0;
hic_manens duplex ms_demissionis = 0.0;
hic_manens duplex ms_circuli = 0.0;
hic_manens memoriae_index apex_memoriae = 0;
hic_manens character plagula_apicis[512];

hic_manens SilvaParsura*   systema_parsura = NIHIL;
hic_manens SilvaSemantica* systema_semantica = NIHIL;

/* causae aggregatae (textu) */
nomen structura {
    character textus[LXIV];
          i32 longitudo;
         long sistentia;   /* instructiones sistere */
         long notae;       /* moduli cum causa sine instructione */
} FusorCausa;

hic_manens FusorCausa causae_summae[LXIV];
hic_manens i32 causae_numerus = ZEPHYRUM;

hic_manens vacuum
_causam_aggregare (
    constans chorda* causa,
                b32  est_sistere,
               long  numerus)
{
    i32 i;
    i32 longitudo = (causa->mensura < (i32)LXIII)
        ? (i32)causa->mensura : (i32)LXIII;

    per (i = ZEPHYRUM; i < causae_numerus; i++)
    {
        si (   causae_summae[i].longitudo == (i32)longitudo
            && memcmp(causae_summae[i].textus, causa->datum,
                   (memoriae_index)longitudo) == ZEPHYRUM)
        {
            frange;
        }
    }
    si (i == causae_numerus)
    {
        si (causae_numerus >= (i32)LXIV)
        {
            redde;
        }
        memcpy(causae_summae[i].textus, causa->datum,
            (memoriae_index)longitudo);
        causae_summae[i].longitudo  = (i32)longitudo;
        causae_summae[i].sistentia  = 0L;
        causae_summae[i].notae      = 0L;
        causae_numerus++;
    }
    si (est_sistere)
    {
        causae_summae[i].sistentia += numerus;
    }
    alioquin
    {
        causae_summae[i].notae += numerus;
    }
}


/* ==================================================
 * Modulum numerare (instructiones + sistere per causam)
 * ================================================== */

hic_manens vacuum
_modulum_numerare (
    constans MedullaModulus* modulus,
         constans character* via)
{
     i32 f;
     i32 numerus_functionum = xar_numerus(modulus->functiones);
    long usus_causarum[CXXVIII];
     i32 numerus_causarum    = xar_numerus(modulus->causae);
    long sistentia_plagulae  = 0L;
     i32 i;

    si (numerus_causarum > (i32)CXXVIII)
    {
        numerus_causarum = CXXVIII;
    }
    per (i = ZEPHYRUM; i < numerus_causarum; i++)
    {
        usus_causarum[i] = 0L;
    }

    summa_functionum  += (long)numerus_functionum;
    summa_datorum     += (long)xar_numerus(modulus->data);
    per (f = ZEPHYRUM; f < numerus_functionum; f++)
    {
        MedullaFunctio** functio = (MedullaFunctio**)xar_obtinere(
            modulus->functiones, (i32)f);
        i32 b;
        i32 numerus_bloccorum = xar_numerus((*functio)->blocci);

        per (b = ZEPHYRUM; b < numerus_bloccorum; b++)
        {
            constans MedullaBloccus* bloccus =
                (constans MedullaBloccus*)xar_obtinere(
                    (*functio)->blocci, (i32)b);
            i32 n = xar_numerus(bloccus->instructiones);
            i32 k;

            summa_instructionum += (long)n;
            per (k = ZEPHYRUM; k < n; k++)
            {
                constans MedullaInstructio* instructio =
                    (constans MedullaInstructio*)xar_obtinere(
                        bloccus->instructiones, (i32)k);

                si (   instructio->op == (s32)MEDULLA_OP_SISTERE
                    && instructio->a.genus
                        == (s32)MEDULLA_OPERANDUM_CAUSA
                    && instructio->a.datum.index >= ZEPHYRUM
                    && instructio->a.datum.index
                        < (s32)numerus_causarum)
                {
                    usus_causarum[instructio->a.datum.index]++;
                    sistentia_plagulae++;
                    si (causa_quaesita != NIHIL)
                    {
                        constans chorda* causa =
                            medulla_causam_obtinere(modulus,
                                instructio->a.datum.index);

                        si (   causa != NIHIL
                            && causa->mensura
                                >= (i32)strlen(causa_quaesita)
                            && memcmp(causa->datum, causa_quaesita,
                                   strlen(causa_quaesita))
                                == ZEPHYRUM)
                        {
                            /* functio nominatur: linea sola fallit
                             * cum lexema primum ex macro venit
                             * (magnitudo -> latina.h:42) */
                            imprimere("  [causa] %s:%u  %.*s\n", via,
                                _linea_nodi(instructio->origo,
                                    ZEPHYRUM),
                                (int)(*functio)->titulus.mensura,
                                (constans character*)
                                    (*functio)->titulus.datum);
                        }
                    }
                }
            }
        }
    }
    per (i = ZEPHYRUM; i < numerus_causarum; i++)
    {
        constans chorda* causa = medulla_causam_obtinere(modulus,
            (s32)i);

        si (causa == NIHIL)
        {
            perge;
        }
        si (usus_causarum[i] > 0L)
        {
            _causam_aggregare(causa, VERUM, usus_causarum[i]);
            si (verbosa)
            {
                imprimere("    %6ld  %.*s  <- %s\n",
                    usus_causarum[i], (int)causa->mensura,
                    (constans character*)causa->datum, via);
            }
        }
        alioquin
        {
            _causam_aggregare(causa, FALSUM, 1L);
            si (verbosa)
            {
                imprimere("    nota  %.*s  <- %s\n",
                    (int)causa->mensura,
                    (constans character*)causa->datum, via);
            }
        }
    }
    si (sistentia_plagulae > 0L || numerus_causarum > ZEPHYRUM)
    {
        plagulae_cum_sistere++;
        summa_sistentium += sistentia_plagulae;
        si (verbosa || sistentia_plagulae > 0L)
        {
            imprimere("[sistere %ld] %s\n", sistentia_plagulae,
                via);
        }
    }
}


/* ==================================================
 * Plagulam fundere (fistula bis-analysans percursus)
 * ================================================== */

hic_manens vacuum
_plagulam_fundere (
    constans SilvaContextus* ctx,
         constans character* via)
{
    FILE* pl;
    long mensura_l;
    i32 mensura;
    SilvaPiscina* piscina_arboris;
    Piscina* piscina_officinae;
    i8* fons;
    SilvaParsura* parsura;
    SilvaOraculum* oraculum;
    SilvaSemantica* sem;
    MedullaModulus* modulus;
    clock_t c0;
    clock_t c1;
    chorda titulus_moduli;
    unio { constans character* c; i8* m; } u;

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
    si (   mensura_maxima > ZEPHYRUM
        && mensura > (i32)mensura_maxima)
    {
        imprimere("[PRAETERMISSA mensura %.1f MB] %s\n",
            (duplex)mensura / 1048576.0, via);
        praetermissae++;
        fclose(pl);
        redde;
    }

    piscina_arboris = silva_piscina_generare_dynamicum(
        "fusor_arbor", 8388608);
    piscina_officinae = piscina_generare_dynamicum(
        "fusor_officina", 8388608);
    si (piscina_arboris == NIHIL || piscina_officinae == NIHIL)
    {
        fclose(pl);
        redde;
    }
    fons = (i8*)piscina_allocare(piscina_officinae,
        (memoriae_index)(mensura > ZEPHYRUM ? mensura : I));
    si (   fons == NIHIL || (mensura > ZEPHYRUM
        && fread(fons, I, (memoriae_index)mensura, pl)
            != (memoriae_index)mensura))
    {
        fclose(pl);
        redde;
    }
    fclose(pl);

    plagulae++;
    summa_octetorum += (duplex)mensura;

    /* fistula bis-analysans (percursus exscriptus, superficies
     * publica) */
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
        imprimere("[PARSURA FRACTA] %s\n", via);
        parsurae_fractae++;
        silva_piscina_destruere(piscina_arboris);
        piscina_destruere(piscina_officinae);
        redde;
    }
    /* analysis post ultimum recanonicare - typatio
     * canonicae-relativa (contractus demissionis) */
    sem = silva_c89_semantica_analysare_clausa(piscina_arboris,
        parsura, systema_parsura, oraculum, SILVA_CLAUSURA_ORDINARIA,
        NIHIL);
    c1 = clock();
    ms_arboris += (duplex)(c1 - c0) * 1000.0
        / (duplex)CLOCKS_PER_SEC;
    si (sem == NIHIL)
    {
        imprimere("[SEMANTICA FRACTA] %s\n", via);
        parsurae_fractae++;
        silva_piscina_destruere(piscina_arboris);
        piscina_destruere(piscina_officinae);
        redde;
    }

    /* demissio */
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
        imprimere("[DEMISSIO RUIT] %s\n", via);
        ruinae_demissionis++;
        silva_piscina_destruere(piscina_arboris);
        piscina_destruere(piscina_officinae);
        redde;
    }
    _modulum_numerare(modulus, via);

    /* circulus: scriptura -> lector -> scriptura byte-idem */
    {
                chorda scriptura;
                chorda secunda;
        MedullaModulus* iterum;
          unsigned int  linea = 0;

        c0 = clock();
        scriptura = medulla_textum_scribere(piscina_officinae,
            modulus);
        si (   textus_quaesitus              != NIHIL
            && strstr(via, textus_quaesitus) != NIHIL)
        {
            fwrite(scriptura.datum, I,
                (memoriae_index)scriptura.mensura, stdout);
        }
        iterum = medulla_textum_legere(piscina_officinae,
            scriptura, &linea);
        circuli++;
        si (iterum == NIHIL)
        {
            imprimere("[CIRCULUS FRACTUS linea %u] %s\n", linea,
                via);
            circuli_fracti++;
        }
        alioquin
        {
            secunda = medulla_textum_scribere(piscina_officinae,
                iterum);
            si (   secunda.mensura != scriptura.mensura
                || (scriptura.mensura > ZEPHYRUM
                    && memcmp(secunda.datum, scriptura.datum,
                           (memoriae_index)scriptura.mensura)
                        != ZEPHYRUM))
            {
                imprimere("[CIRCULUS DIVERGENS] %s\n", via);
                circuli_fracti++;
            }
        }
        c1 = clock();
        ms_circuli += (duplex)(c1 - c0) * 1000.0
            / (duplex)CLOCKS_PER_SEC;
    }

    {
        memoriae_index apex = piscina_summa_apex_usus(
            piscina_officinae);

        si (apex > apex_memoriae)
        {
            apex_memoriae = apex;
            strncpy(plagula_apicis, via,
                magnitudo(plagula_apicis) - I);
            plagula_apicis[magnitudo(plagula_apicis) - I] = '\0';
        }
    }
    silva_piscina_destruere(piscina_arboris);
    piscina_destruere(piscina_officinae);
}


/* ==================================================
 * Ambulatio repositorii (percursus exscriptus)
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

/* ambulatio per directorium_fontes_ambulare (iter_directoria -
 * enumeratio in libro lectionum notatur; olim gyrus opendir manu
 * scriptus) */
nomen structura {
    constans SilvaContextus* ctx;
                    Piscina* piscina;
} FontesAmbulatio;

hic_manens s32
_fons_visus (
                           chorda  via_plena,
    constans DirectoriumIntroitus* introitus,
                           vacuum* contextus)
{
    FontesAmbulatio* a    = (FontesAmbulatio*)contextus;
          character* via  = chorda_ut_cstr(via_plena, a->piscina);

    (vacuum)introitus;
    si (via != NIHIL)
    {
        _plagulam_fundere(a->ctx, via);
    }
    redde DIRECTORIUM_AMBULATOR_PERGE;
}

hic_manens vacuum
_directorium_fundere (
    constans SilvaContextus* ctx,
         constans character* via)
{
    FontesAmbulatio a;

    a.ctx      = ctx;
    a.piscina  = piscina_generare_dynamicum("fusor_ambulatio",
        1048576);
    si (a.piscina == NIHIL)
    {
        redde;
    }
    (vacuum)directorium_fontes_ambulare(via, ".c",
        CAPITA_PRAETERMITTENDA, _fons_visus, &a, a.piscina);
    piscina_destruere(a.piscina);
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
    constans character* radix = ".";
    integer k;

    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-v") == ZEPHYRUM)
        {
            verbosa = VERUM;
        }
        alioquin si (strcmp(argv[k], "-omnia") == ZEPHYRUM)
        {
            mensura_maxima = ZEPHYRUM;
        }
        alioquin si (   strcmp(argv[k], "-causa") == ZEPHYRUM
                     && k + I < argc)
        {
            k++;
            causa_quaesita = argv[k];
        }
        alioquin si (   strcmp(argv[k], "-textus") == ZEPHYRUM
                     && k + I < argc)
        {
            k++;
            textus_quaesitus = argv[k];
        }
        alioquin
        {
            radix = argv[k];
        }
    }

    piscina_ctx = piscina_generare_dynamicum("fusor_ctx", 8388608);
    piscina_silvae_ctx = silva_piscina_generare_dynamicum(
        "fusor_silva_ctx", 8388608);
    si (piscina_ctx == NIHIL || piscina_silvae_ctx == NIHIL)
    {
        fprintf(stderr, "fusor: piscina deest\n");
        redde I;
    }
    ctx = silva_contextus_creare(piscina_silvae_ctx);
    si (ctx == NIHIL)
    {
        fprintf(stderr, "fusor: contextus deest\n");
        redde I;
    }
    plagula_apicis[ZEPHYRUM] = '\0';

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
            fprintf(stderr, "fusor: systema deest (curre ex"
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
                    fprintf(stderr, "fusor: %s deest\n", via_hospitis);
                    redde I;
                }
                compositum = silva_lexicon_hospitis_componere(
                    piscina_silvae_ctx, fons_posix, (i32)m_posix,
                    fons_hospitis,
                    (i32)m_hospitis, &m_compositi, NIHIL, causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr, "fusor: lexicon hospitis: %s\n",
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
                    fprintf(stderr, "fusor: %s deest\n", via_hospitis);
                    redde I;
                }
                compositum = silva_lexicon_hospitis_componere(
                    piscina_silvae_ctx, fons_iso, (i32)m_iso,
                    fons_hospitis,
                    (i32)m_hospitis, &m_compositi, NIHIL, causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr, "fusor: lexicon hospitis: %s\n",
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
            fprintf(stderr, "fusor: systema non lectum\n");
            redde I;
        }
        si (!silva_contextus_lexicon_addere(ctx, "systema_c89.h",
                fons_sys, (unsigned int)mensura_sys))
        {
            fprintf(stderr, "fusor: lexicon non additum\n");
            redde I;
        }
        systema_parsura = silva_c89_parsare(piscina_silvae_ctx,
            "systema_c89.h", fons_sys, (unsigned int)mensura_sys,
            NIHIL);
        si (   systema_parsura == NIHIL
            || systema_parsura->numerus_errorum > ZEPHYRUM)
        {
            fprintf(stderr, "fusor: systema non parsatum\n");
            redde I;
        }
        systema_semantica = silva_c89_semantica_analysare(
            piscina_silvae_ctx, systema_parsura);
        si (systema_semantica == NIHIL)
        {
            fprintf(stderr, "fusor: systema non analysatum\n");
            redde I;
        }
    }

    /* praepassus capitum (inclusio vera) */
    {
        TabulaDispersa* visa = tabula_dispersa_creare_chorda(
            piscina_ctx, DXII);

        si (visa == NIHIL)
        {
            fprintf(stderr, "fusor: tabula deest\n");
            redde I;
        }
        _capita_praeparare(ctx, piscina_ctx, visa, ".");
    }

    _directorium_fundere(ctx, radix);

    imprimere("\n=== FUSOR CORPORIS (demissio -> medulla) ===\n");
    imprimere("plagulae:      %ld (%.1f MB)", plagulae,
        summa_octetorum / 1048576.0);
    si (praetermissae > 0L)
    {
        imprimere("  [+%ld praetermissae super tectum]",
            praetermissae);
    }
    imprimere("\n");
    imprimere("fractae:       %ld parsurae/semanticae\n",
        parsurae_fractae);
    imprimere("ruinae:        %ld demissionis\n",
        ruinae_demissionis);
    imprimere("functiones:    %ld   data: %ld   instructiones:"
        " %ld\n", summa_functionum, summa_datorum,
        summa_instructionum);
    imprimere("sistere:       %ld instructiones in %ld plagulis\n",
        summa_sistentium, plagulae_cum_sistere);
    {
        i32 i;

        per (i = ZEPHYRUM; i < causae_numerus; i++)
        {
            imprimere("  %8ld sistere %8ld notae  %.*s\n",
                causae_summae[i].sistentia, causae_summae[i].notae,
                (int)causae_summae[i].longitudo,
                causae_summae[i].textus);
        }
    }
    imprimere("circuli:       %ld/%ld byte-idem (fracti %ld)\n",
        circuli - circuli_fracti, circuli, circuli_fracti);
    imprimere("tempus:        arbor %.0f ms | demissio %.0f ms |"
        " circulus %.0f ms\n", ms_arboris, ms_demissionis,
        ms_circuli);
    imprimere("apex:          %.1f MB (%s)\n",
        (duplex)apex_memoriae / 1048576.0, plagula_apicis);

    si (   parsurae_fractae > 0L || ruinae_demissionis > 0L
        || circuli_fracti > 0L)
    {
        redde I;
    }
    redde ZEPHYRUM;
}
