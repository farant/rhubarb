/* probatio_vorago_grex.c - oves ambulant, fugiunt, in campo manent;
 * solo sublato cadunt, eversae surgunt */

#include "latina.h"
#include "corpora.h"
#include "credo.h"
#include "piscina.h"
#include "stereometria.h"
#include "vorago_campus.h"
#include "vorago_grex.h"
#include "vorago_ludus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

hic_manens VoragoCampus campus;
hic_manens  VoragoLudus ludus;
hic_manens  VoragoLudus alter;

interior b32
_campum (
    constans character* foramen,
    constans character* res,
               Piscina* piscina)
{
    character textus[M];

    sprintf(textus, "<campus titulus=\"t\" aspectus=\"ovile\""
        " radius=\"12\">%s%s</campus>", foramen, res);
    redde vorago_campus_legere(chorda_ex_literis(textus, piscina),
        &campus, piscina)
        && vorago_ludus_creare(&ludus, &campus, NIHIL, piscina);
}

interior f32
_axis (
    constans VoragoLudus* l,
                     i32  k)
{
    redde stereometria_quaternio_vertere(corpora_situs(l->mundus,
        l->corpora[k]).versio, stereometria_vector(0.0f, 1.0f,
        0.0f)).y;
}

/* foramen procul: X minuta pascuntur, numquam cadunt aut exeunt */
interior vacuum
_sectio_pascuae (
    Piscina* piscina)
{
    VoragoVoluntas v = { 0.0f, 0.0f, FALSUM };
               i32 k;
               i32 j;
               f32 minima  = 1.0f;
               f32 maxima  = 0.0f;
               f32 via     = 0.0f;
               b32 modi[V];

    imprimere("--- pascua ---\n");
    memset(modi, ZEPHYRUM, magnitudo(modi));
    v.x = 0.0f;
    v.z = 0.0f;
    CREDO_NECESSE (_campum("<foramen x=\"0\" z=\"0\" radius=\"0.3\"/>",
        "<res forma=\"ovis\" x=\"-4\" z=\"-4\" numerus=\"5\""
        " passus_x=\"2\"/><res forma=\"ovis_nigra\" mensura=\"0.6\""
        " x=\"-3\" z=\"4\" numerus=\"3\" passus_x=\"3\"/>"
        "<res forma=\"saepes\" x=\"0\" z=\"-6\"/>", piscina));
    CREDO_AEQUALIS_I32 (ludus.grex.numerus, VIII);
    CREDO_VERUM (vorago_grex_ovis(&ludus.grex, VIII) == NIHIL);
    CREDO_VERUM (vorago_grex_ovis(&ludus.grex, V) != NIHIL);
    per (k = ZEPHYRUM; k < 36000u; k++)
    {
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        per (j = ZEPHYRUM; j < ludus.grex.numerus; j++)
        {
            StereometriaVector p = corpora_situs(ludus.mundus,
                ludus.corpora[j]).positio;
            f32 d = p.x * p.x + p.z * p.z;

            si (ludus.cibi[j].devoratus)
            {
                perge;
            }
            modi[ludus.grex.oves[j].modus]  = VERUM;
            maxima                          = d > maxima ? d : maxima;
            si (ludus.grex.oves[j].modus < VORAGO_OVIS_VOLVITUR)
            {
                minima = _axis(&ludus, j) < minima ? _axis(&ludus, j)
                    : minima;
            }
        }
    }
    per (j = ZEPHYRUM; j < ludus.grex.numerus; j++)
    {
        via += ludus.grex.oves[j].via;
    }
    imprimere("  via %.0f m, longissima %.2f m, axis minimus %.3f,"
        " reliquae %u\n", (f64)via, sqrt((f64)maxima), (f64)minima,
        ludus.reliquae);
    CREDO_VERUM (modi[VORAGO_OVIS_PASCITUR]);
    CREDO_VERUM (modi[VORAGO_OVIS_AMBULAT]);
    CREDO_VERUM (via > 100.0f);
    CREDO_VERUM (maxima < 13.0f * 13.0f);
    CREDO_VERUM (minima > 0.7f);
}

/* foramen adit: fugit; celerius it: cadit, devoratur */
interior vacuum
_sectio_fugae (
    Piscina* piscina)
{
    VoragoVoluntas v          = { 0.0f, 0.0f, FALSUM };
               b32 fugit      = FALSUM;
               b32 volvitur   = FALSUM;
               f32 distantia  = 0.0f;
               i32 k;

    imprimere("--- fuga ---\n");
    CREDO_NECESSE (_campum("<foramen x=\"3\" z=\"0\" radius=\"0.8\"/>",
        "<res forma=\"ovis\"/>", piscina));
    per (k = ZEPHYRUM; k < 1800u && !ludus.vicit; k++)
    {
        StereometriaVector p = corpora_situs(ludus.mundus,
            ludus.corpora[ZEPHYRUM]).positio;
        f32 x = p.x - ludus.fauces.x;
        f32 z = p.z - ludus.fauces.z;
        f32 d = (f32)sqrt((f64)(x * x + z * z));

        /* primum stat tantum: ovis recedere debet */
        v.x = k < CXX || d < 0.01f ? 0.0f : x / d;
        v.z = k < CXX || d < 0.01f ? 0.0f : z / d;
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        fugit = fugit
            || ludus.grex.oves[ZEPHYRUM].modus == VORAGO_OVIS_FUGIT;
        volvitur = volvitur
            || ludus.grex.oves[ZEPHYRUM].modus == VORAGO_OVIS_VOLVITUR;
        distantia = p.x * p.x + p.z * p.z > distantia
            ? p.x * p.x + p.z * p.z : distantia;
    }
    imprimere("  devorata gradu %u, fugit %.1f m\n", k,
        sqrt((f64)distantia));
    CREDO_VERUM (fugit && volvitur && ludus.vicit);
    CREDO_VERUM (distantia > 1.0f);
}

/* eversa per manum probationis: surgit et ambulat */
interior vacuum
_sectio_surgendi (
    Piscina* piscina)
{
    VoragoVoluntas v = { 0.0f, 0.0f, FALSUM };
      CorporaSitus s;
               i32 k;

    imprimere("--- surgit ---\n");
    v.x = 0.0f;
    v.z = 0.0f;
    CREDO_NECESSE (_campum("<foramen x=\"9\" z=\"0\" radius=\"0.3\"/>",
        "<res forma=\"ovis\"/><res forma=\"ovis\" x=\"-4\"/>",
        piscina));
    s.positio  = stereometria_vector(0.0f, 0.6f, 0.0f);
    s.versio = stereometria_quaternio_ex_axe(stereometria_vector(0.0f,
        0.0f, 1.0f), 1.5707963f);
    CREDO_VERUM (corpora_situm_ponere(ludus.mundus,
        ludus.corpora[ZEPHYRUM], &s));
    s.positio  = stereometria_vector(-4.0f, 1.2f, 0.0f);
    s.versio = stereometria_quaternio_ex_axe(stereometria_vector(0.0f,
        0.0f, 1.0f), 3.1415927f);
    CREDO_VERUM (corpora_situm_ponere(ludus.mundus, ludus.corpora[I],
        &s));
    (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
    CREDO_AEQUALIS_I32 (ludus.grex.oves[ZEPHYRUM].modus,
        (i32)VORAGO_OVIS_VOLVITUR);
    per (k = ZEPHYRUM; k < 900u; k++)
    {
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
    }
    imprimere("  axes %.3f %.3f\n", (f64)_axis(&ludus, ZEPHYRUM),
        (f64)_axis(&ludus, I));
    CREDO_VERUM (_axis(&ludus, ZEPHYRUM) > 0.95f);
    CREDO_VERUM (_axis(&ludus, I) > 0.95f);
}

/* idem initium, idem grex; iteratum etiam idem */
interior vacuum
_sectio_iterationis (
    Piscina* piscina)
{
    VoragoVoluntas v = { 0.0f, 0.0f, FALSUM };
               i32 sigillum;
               i32 k;

    imprimere("--- iteratio ---\n");
    v.x = 0.5f;
    v.z = -0.25f;
    CREDO_NECESSE (vorago_ludus_creare(&alter, &campus, NIHIL,
        piscina));
    vorago_ludus_incipere(&ludus);
    sigillum = vorago_ludus_sigillum(&ludus);
    CREDO_AEQUALIS_I32 (sigillum, vorago_ludus_sigillum(&alter));
    per (k = ZEPHYRUM; k < 600u; k++)
    {
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        (vacuum)vorago_ludus_gradi(&alter, &v, NIHIL);
    }
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&ludus),
        vorago_ludus_sigillum(&alter));
    vorago_ludus_incipere(&ludus);
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&ludus), sigillum);
}

s32
principale (vacuum)
{
    Piscina* piscina;
        b32  praeteritus;

    piscina = piscina_generare_dynamicum("probatio_vorago_grex", M * M);
    credo_aperire(piscina);
    _sectio_pascuae(piscina);
    _sectio_fugae(piscina);
    _sectio_surgendi(piscina);
    _sectio_iterationis(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
