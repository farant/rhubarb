/* probatio_schistus_superficies.c - duae facies schisti:
 * recusationes, determinatio (octeti iidem ubique), fractura
 * obscurior et secundum s striata, lamina quieta, parametra. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "schistus.h"
#include "schistus_superficies.h"
#include <stdio.h>
#include <string.h>

#define LATUS  CXXVIII

/* digestum utriusque faciei, valores ordinarii, latus CXXVIII, semen
 * VII; idem in Windows et macOS */
#define DIGESTUM_FIXUM  1095831180u

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_schistus_superficies",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior vacuum
_ordinarii (
    f32* valores)
{
    i32 k;

    per (k = ZEPHYRUM; k < SCHISTUS_PARAMETRA; k++)
    {
        valores[k] = SCHISTUS_FAMILIA.parametra[k].initialis;
    }
}

interior TexturaGenita
_generata (
         Piscina* piscina,
    constans f32* valores,
             i32  facies)
{
    SchistusSuperficiesPetitio p;
                 TexturaGenita t;

    memset(&t, ZEPHYRUM, magnitudo(t));
    p.valores  = valores;
    p.semen    = VII;
    p.latus    = LATUS;
    p.facies   = facies;
    CREDO_NECESSE (schistus_superficies_generare(&p, piscina, &t));
    redde t;
}

/* FNV-1a trium imaginum */
interior i32
_digestum (
    constans TexturaGenita* t,
                       i32  h)
{
    constans Imago* imagines[III];
               i32  k;
               i32  j;

    imagines[ZEPHYRUM]  = &t->color;
    imagines[I]         = &t->normales;
    imagines[II]        = &t->physica;
    per (k = ZEPHYRUM; k < III; k++)
    {
        per (j = ZEPHYRUM; j < LATUS * LATUS * IV; j++)
        {
            h = (h ^ imagines[k]->pixela[j]) * 16777619u;
        }
    }
    redde h;
}

interior s32
_viride (
    constans Imago* imago,
               i32  x,
               i32  y)
{
    redde (s32)imago->pixela[((y % LATUS) * LATUS + x % LATUS) * IV
        + I];
}

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

/* summa viridis, et summae differentiarum vicinorum secundum s et
 * secundum t; margo oppositum tangit */
interior vacuum
_mensurare (
    constans Imago* imago,
               s32* medius,
               s32* secundum_s,
               s32* secundum_t)
{
    s32 summa = ZEPHYRUM;
    s32 per_s = ZEPHYRUM;
    s32 per_t = ZEPHYRUM;
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            s32 v = _viride(imago, x, y);

            summa += v;
            per_s += _absolutum(v - _viride(imago, x + I, y));
            per_t += _absolutum(v - _viride(imago, x, y + I));
        }
    }
    *medius      = summa / (s32)(LATUS * LATUS);
    *secundum_s  = per_s;
    *secundum_t  = per_t;
}

interior vacuum
_sectio_recusationes (
    CredoContextus* c)
{
    SchistusSuperficiesPetitio p;
                 TexturaGenita t;
                           f32 valores[SCHISTUS_PARAMETRA];

    _ordinarii(valores);
    p.valores  = valores;
    p.semen    = I;
    p.latus    = LXIV;
    p.facies   = SCHISTUS_FACIES_LAMINA;
    CREDO_VERUM (schistus_superficies_generare(&p, c->piscina, &t));
    CREDO_FALSUM (schistus_superficies_generare(NIHIL, c->piscina,
        &t));
    CREDO_FALSUM (schistus_superficies_generare(&p, NIHIL, &t));
    CREDO_FALSUM (schistus_superficies_generare(&p, c->piscina,
        NIHIL));
    p.facies = SCHISTUS_FACIERUM;
    CREDO_FALSUM (schistus_superficies_generare(&p, c->piscina, &t));
    p.facies  = SCHISTUS_FACIES_FRACTURA;
    p.latus   = L;
    CREDO_FALSUM (schistus_superficies_generare(&p, c->piscina, &t));
    p.latus    = LXIV;
    p.valores  = NIHIL;
    CREDO_FALSUM (schistus_superficies_generare(&p, c->piscina, &t));
    CREDO_AEQUALIS_I32 (schistus_superficies_striae(NIHIL), ZEPHYRUM);
}

interior vacuum
_sectio_facies (
    CredoContextus* c)
{
          Piscina* piscina = _piscina();
    TexturaGenita  lamina;
    TexturaGenita  fractura;
              f32  valores[SCHISTUS_PARAMETRA];
              s32  medius[II];
              s32  per_s[II];
              s32  per_t[II];

    (vacuum)c;
    _ordinarii(valores);
    lamina    = _generata(piscina, valores, SCHISTUS_FACIES_LAMINA);
    fractura  = _generata(piscina, valores, SCHISTUS_FACIES_FRACTURA);
    CREDO_GRADUS("octeti iidem in omni machina");
    CREDO_AEQUALIS_I32 (_digestum(&fractura, _digestum(&lamina,
        2166136261u)), DIGESTUM_FIXUM);
    _mensurare(&lamina.color, &medius[ZEPHYRUM], &per_s[ZEPHYRUM],
        &per_t[ZEPHYRUM]);
    _mensurare(&fractura.color, &medius[I], &per_s[I], &per_t[I]);
    CREDO_GRADUS("fractura obscurior (10.2.1), hebes (11.1.4)");
    CREDO_VERUM (medius[I] * X < medius[ZEPHYRUM] * IX);
    _mensurare(&lamina.physica, &medius[ZEPHYRUM], &per_s[ZEPHYRUM],
        &per_t[ZEPHYRUM]);
    CREDO_VERUM (_viride(&fractura.physica, III, III)
        > medius[ZEPHYRUM]);
    CREDO_GRADUS("striae secundum s: t multo magis mutatur");
    CREDO_VERUM (per_t[I] > II * per_s[I]);
    CREDO_GRADUS("lamina nullam directionem habet");
    _mensurare(&lamina.color, &medius[ZEPHYRUM], &per_s[ZEPHYRUM],
        &per_t[ZEPHYRUM]);
    CREDO_VERUM (per_t[ZEPHYRUM] * II < per_s[ZEPHYRUM] * III);
    CREDO_VERUM (per_s[ZEPHYRUM] * II < per_t[ZEPHYRUM] * III);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_parametra (
    CredoContextus* c)
{
          Piscina* piscina = _piscina();
    TexturaGenita  t;
              f32  valores[SCHISTUS_PARAMETRA];
              s32  medius[II];
              s32  per_s;
              s32  per_t[II];
              i32  k;

    (vacuum)c;
    CREDO_GRADUS("striae: vis");
    per (k = ZEPHYRUM; k < II; k++)
    {
        _ordinarii(valores);
        valores[SCHISTUS_STRIAE] = (f32)k;
        t = _generata(piscina, valores, SCHISTUS_FACIES_FRACTURA);
        _mensurare(&t.color, &medius[k], &per_s, &per_t[k]);
    }
    printf("STRIAE %d %d\n", per_t[0], per_t[1]);
    CREDO_VERUM (per_t[I] * II > per_t[ZEPHYRUM] * III);
    CREDO_GRADUS("obscuritas");
    per (k = ZEPHYRUM; k < II; k++)
    {
        _ordinarii(valores);
        valores[SCHISTUS_OBSCURITAS] = (f32)k;
        t = _generata(piscina, valores, SCHISTUS_FACIES_FRACTURA);
        _mensurare(&t.color, &medius[k], &per_s, &per_t[k]);
    }
    CREDO_VERUM (medius[I] < medius[ZEPHYRUM]);
    CREDO_GRADUS("nitor asperitatem laminae minuit");
    per (k = ZEPHYRUM; k < II; k++)
    {
        _ordinarii(valores);
        valores[SCHISTUS_NITOR] = (f32)k;
        t = _generata(piscina, valores, SCHISTUS_FACIES_LAMINA);
        _mensurare(&t.physica, &medius[k], &per_s, &per_t[k]);
    }
    CREDO_VERUM (medius[I] < medius[ZEPHYRUM]);
    CREDO_GRADUS("crassitudo striarum numerum regit");
    valores[SCHISTUS_STRIA_CRASSA] = 3.0f;
    CREDO_AEQUALIS_I32 (schistus_superficies_striae(valores), XXXII);
    valores[SCHISTUS_STRIA_CRASSA] = 0.0f;
    CREDO_AEQUALIS_I32 (schistus_superficies_striae(valores),
        CXXVIII);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "recusationes", _sectio_recusationes, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "facies", _sectio_facies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "parametra", _sectio_parametra, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("schistus_superficies", SECTIONES);
}
