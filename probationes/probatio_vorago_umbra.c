/* probatio_vorago_umbra.c - umbra cursum servatum eodem loco iterat;
 * acta campi aut ludi alius agnoscuntur et numquam videntur */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "piscina.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_dux.h"
#include "vorago_ludus.h"
#include "vorago_umbra.h"
#include <stdio.h>
#include <string.h>

#define GRADUS_MAXIMI  36000u
#define MORA           XXX        /* gradus ante motum */
#define SIGILLUM       "campus-probationis"

hic_manens VoragoCampus campus;
hic_manens  VoragoLudus ludus;
hic_manens  VoragoUmbra umbra;
hic_manens     ActaLudi acta;
/* via cursus ipsius, index: gradus ludi */
hic_manens VoragoUmbraLocus via[GRADUS_MAXIMI];

interior chorda
_ch (
    constans character* literae,
               Piscina* piscina)
{
    redde chorda_ex_literis(literae, piscina);
}

/* dux campum @k ludit; quoque gradu CCC-imo iacit, si licet */
interior chorda
_cursum_facere (
         i32  k,
    Piscina* piscina)
{
    VoragoDux dux;

    memset(&dux, ZEPHYRUM, magnitudo(dux));
    CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(k), &campus,
        piscina));
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
    CREDO_NECESSE (vorago_acta_creare(&acta, piscina));
    dum (!ludus.vicit && ludus.gradus < GRADUS_MAXIMI)
    {
        VoragoVoluntas v;

        memset(&v, ZEPHYRUM, magnitudo(v));
        si (ludus.gradus >= MORA)
        {
            v = vorago_acta_rotundare(vorago_dux_voluntas(&dux,
                &ludus));
            v.iacit = ludus.gradus % CCC == ZEPHYRUM;
        }
        CREDO_NECESSE (vorago_acta_addere(&acta, &v));
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        via[ludus.gradus_ludi].x       = ludus.fauces.x;
        via[ludus.gradus_ludi].z       = ludus.fauces.z;
        via[ludus.gradus_ludi].radius  = ludus.fauces.radius;
    }
    CREDO_VERUM (ludus.vicit);
    redde vorago_umbra_scribere(&acta, &ludus, _ch(SIGILLUM, piscina),
        piscina);
}

interior VoragoUmbraStatus
_iterare (
      chorda  textus,
      chorda  sigillum,
         i32  gradus,
    Piscina* piscina)
{
    si (vorago_umbra_creare(&umbra, &campus, textus, sigillum, piscina)
        == VORAGO_UMBRA_PARATUR)
    {
        VoragoUmbraLocus l;

        /* nondum probata: non videtur */
        CREDO_FALSUM (vorago_umbra_locus(&umbra, I, 1.0f, &l));
    }
    dum (vorago_umbra_parare(&umbra, gradus) == VORAGO_UMBRA_PARATUR)
    {
    }
    redde umbra.status;
}

interior vacuum
_sectio_camporum (
    Piscina* piscina)
{
    i32 k;

    imprimere("--- campi omnes ---\n");
    per (k = ZEPHYRUM; k < vorago_campi_numerus(); k++)
    {
          PiscinaNotatio nota    = piscina_notare(piscina);
                  chorda textus  = _cursum_facere(k, piscina);
        VoragoUmbraLocus l;
                     i32 aliena  = ZEPHYRUM;
                     i32 g;
                     i32 finis   = ludus.gradus_ludi;

        imprimere("  %s: %u gradus, %u octeti\n",
            vorago_campi_titulus(k), finis, textus.mensura);
        CREDO_VERUM (textus.mensura > ZEPHYRUM);
        CREDO_AEQUALIS_I32 (vorago_umbra_gradus(textus), finis);
        CREDO_AEQUALIS_I32 (_iterare(textus, _ch(SIGILLUM, piscina),
            CCC, piscina), VORAGO_UMBRA_PARATA);
        per (g = I; g <= finis; g++)
        {
            aliena += !vorago_umbra_locus(&umbra, g, 1.0f, &l)
                || l.x != via[g].x || l.z != via[g].z
                || l.radius != via[g].radius ? I : ZEPHYRUM;
        }
        CREDO_AEQUALIS_I32 (aliena, ZEPHYRUM);
        /* ante motum et post finem nulla */
        CREDO_FALSUM (vorago_umbra_locus(&umbra, ZEPHYRUM, 1.0f, &l));
        CREDO_FALSUM (vorago_umbra_locus(&umbra, finis + I, 1.0f, &l));
        piscina_reficere(piscina, nota);
    }
}

interior chorda
_mutare (
                chorda  textus,
    constans character* quid,
    constans character* in,
               Piscina* piscina)
{
    character* c      = chorda_ut_cstr(textus, piscina);
    character* locus  = strstr(c, quid);

    CREDO_NECESSE (locus != NIHIL);
    CREDO_NECESSE (strlen(quid) == strlen(in));
    memcpy(locus, in, strlen(in));
    redde _ch(c, piscina);
}

interior vacuum
_sectio_alienorum (
    Piscina* piscina)
{
       chorda textus    = _cursum_facere(II, piscina);
       chorda sigillum  = _ch(SIGILLUM, piscina);
       chorda pars;
    character finis[XVI];

    imprimere("--- aliena ---\n");
    CREDO_AEQUALIS_I32 (_iterare(textus, sigillum, M, piscina),
        VORAGO_UMBRA_PARATA);
    /* campus alius */
    CREDO_AEQUALIS_I32 (_iterare(textus, _ch("campus-alius", piscina),
        M, piscina), VORAGO_UMBRA_ALIENA);
    /* finis alius: idem ac ludus qui numeros aliter computat */
    sprintf(finis, "%08x", vorago_ludus_sigillum(&ludus));
    CREDO_AEQUALIS_I32 (_iterare(_mutare(textus, finis, "12345678",
        piscina), sigillum, M, piscina),
        VORAGO_UMBRA_ALIENA);
    /* versio ludi cuius leges aliae sunt */
    campus.mores.gravitas += 0.5f;
    CREDO_AEQUALIS_I32 (_iterare(textus, sigillum, M, piscina),
        VORAGO_UMBRA_ALIENA);
    campus.mores.gravitas            -= 0.5f;
    campus.mores.fauces.incrementum  *= 1.001f;
    CREDO_AEQUALIS_I32 (_iterare(textus, sigillum, M, piscina),
        VORAGO_UMBRA_ALIENA);
    CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(II),
        &campus, piscina));
    CREDO_AEQUALIS_I32 (_iterare(textus, sigillum, M, piscina),
        VORAGO_UMBRA_PARATA);
    /* acta truncata, prava, nulla */
    pars          = textus;
    pars.mensura  = textus.mensura / II;
    CREDO_AEQUALIS_I32 (_iterare(pars, sigillum, M, piscina),
        VORAGO_UMBRA_ALIENA);
    CREDO_AEQUALIS_I32 (_iterare(_ch("12 100 0\n", piscina), sigillum,
        M, piscina), VORAGO_UMBRA_ALIENA);
    CREDO_AEQUALIS_I32 (_iterare(_ch(
        "# umbra 2 campus-probationis 9 9\n9 1 1\n", piscina), sigillum,
        M, piscina), VORAGO_UMBRA_ALIENA);
    pars.mensura = ZEPHYRUM;
    CREDO_AEQUALIS_I32 (_iterare(pars, sigillum, M, piscina),
        VORAGO_UMBRA_NULLA);
    CREDO_AEQUALIS_I32 (vorago_umbra_gradus(pars), ZEPHYRUM);
}

/* quod non finitum est aut cum actis non convenit non servatur */
interior vacuum
_sectio_scripturae (
    Piscina* piscina)
{
    VoragoVoluntas v;

    imprimere("--- scriptura ---\n");
    memset(&v, ZEPHYRUM, magnitudo(v));
    (vacuum)_cursum_facere(IV, piscina);
    CREDO_NECESSE (vorago_acta_addere(&acta, &v));
    CREDO_AEQUALIS_I32 (vorago_umbra_scribere(&acta, &ludus,
        _ch(SIGILLUM, piscina), piscina).mensura, ZEPHYRUM);
    vorago_ludus_incipere(&ludus);
    acta.gradus = ZEPHYRUM;
    CREDO_AEQUALIS_I32 (vorago_umbra_scribere(&acta, &ludus,
        _ch(SIGILLUM, piscina), piscina).mensura, ZEPHYRUM);
}

/* circuli foramen lusoris numquam tegunt */
interior vacuum
_sectio_cedentis (vacuum)
{
    i32 k;

    imprimere("--- cedit ---\n");
    per (k = ZEPHYRUM; k < CC; k++)
    {
        VoragoUmbraLocus locus;
                     f32 longe = (f32)k * 0.05f;
                     b32 adest;

        locus.x       = 2.0f + longe * 0.6f;
        locus.z       = -1.0f + longe * 0.8f;
        locus.radius  = 1.5f;
        adest         = vorago_umbra_cedere(&locus, 2.0f, -1.0f, 0.5f);
        CREDO_VERUM (locus.radius <= 1.5f);
        si (adest)
        {
            CREDO_VERUM (locus.radius + 0.5f < longe);
        }
        /* prope nulla, procul tota */
        CREDO_VERUM (longe > 0.6f || !adest);
        CREDO_VERUM (longe < 2.1f || (adest && locus.radius == 1.5f));
    }
}

s32
principale (vacuum)
{
    Piscina* piscina;
    Piscina* iudicis;      /* credo sua tenet: altera reficitur */
        b32  praeteritus;

    piscina = piscina_generare_dynamicum("probatio_vorago_umbra",
        M * M);
    iudicis  = piscina_generare_dynamicum("iudex", M * M);
    credo_aperire(iudicis);
    CREDO_NECESSE (piscina != NIHIL);
    _sectio_camporum(piscina);
    _sectio_alienorum(piscina);
    _sectio_scripturae(piscina);
    _sectio_cedentis();
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    piscina_destruere(iudicis);
    redde praeteritus ? ZEPHYRUM : I;
}
