/* probatio_granitum_superficies.c - superficies graniti: recusationes,
 * grana et discrimen, determinatio (octeti iidem ubique), repetitio,
 * strata singula, partes mineralium in imagine, crystalli magni, et
 * quid quodque parametrum mutet. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "granitum.h"
#include "granitum_superficies.h"
#include <stdio.h>
#include <string.h>

/* digestum trium imaginum: valores ordinarii, latus LXIV, tegula XII
 * pollicum, semen VII; idem in Windows, macOS et Linux */
#define DIGESTUM_FIXUM  2678767075u

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_granitum_superficies",
        (memoriae_index)64 * MXXIV * MXXIV);
}

interior vacuum
_ordinarii (
    f32* valores)
{
    i32 k;

    per (k = ZEPHYRUM; k < GRANITUM_PARAMETRA; k++)
    {
        valores[k] = GRANITUM_FAMILIA.parametra[k].initialis;
    }
}

/* petitio parva: latus LXIV, tegula XII pollicum */
interior vacuum
_parva (
                  constans f32* valores,
    GranitumSuperficiesPetitio* p)
{
    granitum_superficies_ordinaria(valores, p);
    p->latus   = LXIV;
    p->tegula  = 12.0f;
    p->semen   = VII;
}

interior TexturaGenita
_generata (
                                Piscina* piscina,
    constans GranitumSuperficiesPetitio* p)
{
    TexturaGenita t;

    memset(&t, ZEPHYRUM, magnitudo(t));
    (vacuum)granitum_superficies_generare(p, piscina, &t);
    redde t;
}

/* FNV-1a trium imaginum */
interior i32
_digestum (
    constans TexturaGenita* t)
{
    constans Imago* imagines[III];
               i32  h = 2166136261u;
               i32  k;

    imagines[ZEPHYRUM]  = &t->color;
    imagines[I]         = &t->normales;
    imagines[II]        = &t->physica;
    per (k = ZEPHYRUM; k < III; k++)
    {
        memoriae_index n = (memoriae_index)imagines[k]->latitudo
            * imagines[k]->altitudo * IV;
        memoriae_index j;

        per (j = ZEPHYRUM; j < n; j++)
        {
            h ^= imagines[k]->pixela[j];
            h *= 16777619u;
        }
    }
    redde h;
}

interior s32
_octetus (
    constans Imago* imago,
               i32  x,
               i32  y,
               i32  canalis)
{
    redde (s32)imago->pixela[((memoriae_index)y * imago->latitudo + x)
        * IV + canalis];
}

/* media canalis, 0 .. 255 */
interior f32
_media (
    constans Imago* imago,
               i32  canalis)
{
    memoriae_index n = (memoriae_index)imago->latitudo
        * imago->altitudo;
    memoriae_index j;
               f32 summa = 0.0f;

    per (j = ZEPHYRUM; j < n; j++)
    {
        summa += (f32)imago->pixela[j * IV + canalis];
    }
    redde summa / (f32)n;
}

/* variantia canalis viridis (quadratum deviationis) */
interior f32
_variantia (
    constans Imago* imago)
{
    memoriae_index n = (memoriae_index)imago->latitudo
        * imago->altitudo;
    memoriae_index j;
               f32 media = _media(imago, I);
               f32 summa = 0.0f;

    per (j = ZEPHYRUM; j < n; j++)
    {
        f32 d = (f32)imago->pixela[j * IV + I] - media;

        summa += d * d;
    }
    redde summa / (f32)n;
}

/* pars pixelorum quorum canalis viridis infra limen est */
interior f32
_pars_obscura (
    constans Imago* imago,
               i32  limen)
{
    memoriae_index n = (memoriae_index)imago->latitudo
        * imago->altitudo;
    memoriae_index j;
               i32 numerus = ZEPHYRUM;

    per (j = ZEPHYRUM; j < n; j++)
    {
        si (imago->pixela[j * IV + I] < limen)
        {
            numerus++;
        }
    }
    redde (f32)numerus / (f32)n;
}

/* pars pixelorum quae inter duas imagines differunt */
interior f32
_pars_mutata (
    constans Imago* a,
    constans Imago* b)
{
    memoriae_index n = (memoriae_index)a->latitudo * a->altitudo;
    memoriae_index j;
               i32 numerus = ZEPHYRUM;

    per (j = ZEPHYRUM; j < n; j++)
    {
        si (memcmp(&a->pixela[j * IV], &b->pixela[j * IV], III)
            != ZEPHYRUM)
        {
            numerus++;
        }
    }
    redde (f32)numerus / (f32)n;
}

/* media differentia absoluta inter columnam a et columnam b */
interior f32
_differentia_columnarum (
    constans Imago* imago,
               i32  a,
               i32  b)
{
    f32 summa = 0.0f;
    i32 y;

    per (y = ZEPHYRUM; y < imago->altitudo; y++)
    {
        s32 d = _octetus(imago, a, y, I) - _octetus(imago, b, y, I);

        summa += (f32)(d < ZEPHYRUM ? -d : d);
    }
    redde summa / (f32)imago->altitudo;
}

interior f32
_differentia_ordinum (
    constans Imago* imago,
               i32  a,
               i32  b)
{
    f32 summa = 0.0f;
    i32 x;

    per (x = ZEPHYRUM; x < imago->latitudo; x++)
    {
        s32 d = _octetus(imago, x, a, I) - _octetus(imago, x, b, I);

        summa += (f32)(d < ZEPHYRUM ? -d : d);
    }
    redde summa / (f32)imago->latitudo;
}

interior vacuum
_sectio_interfacies (
    CredoContextus* c)
{
                       Piscina* piscina = _piscina();
    GranitumSuperficiesPetitio  p;
                 TexturaGenita  t;
                           f32  v[GRANITUM_PARAMETRA];
                           f32  discrimen = -1.0f;

    (vacuum)c;
    _ordinarii(v);
    memset(&p, 0x55, magnitudo(p));
    granitum_superficies_ordinaria(v, &p);
    CREDO_VERUM (p.valores == v);
    CREDO_AEQUALIS_I32 (p.semen, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (p.latus, GRANITUM_SUPERFICIES_LATUS);
    CREDO_VERUM (p.tegula == GRANITUM_SUPERFICIES_TEGULA);
    CREDO_AEQUALIS_I32 (p.strata, GRANITUM_STRATA_OMNIA);
    granitum_superficies_ordinaria(v, NIHIL);
    /* grana: XLVIII pollices per 0.08 = DC grana vera; picta CCLVI
     * (latus per II), discrimen CCLVI per DC */
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, &discrimen),
        CCLVI);
    CREDO_F32_PROXIMUS (discrimen, 256.0f / 600.0f, 0.0001f);
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, NIHIL), CCLVI);
    /* grana quae pingi possunt: discrimen plenum */
    v[GRANITUM_GRANUM]  = 0.2f;
    p.tegula            = 12.0f;
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, &discrimen),
        LX);
    CREDO_F32_PROXIMUS (discrimen, 1.0f, 0.0001f);
    /* latus parvum finem ponit */
    p.latus   = LXIV;
    p.tegula  = 48.0f;
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, &discrimen),
        XXXII);
    CREDO_F32_PROXIMUS (discrimen, 32.0f / 240.0f, 0.0001f);
    /* tegula cogitur in VI .. CDLXXX; granum in fines parametri */
    v[GRANITUM_GRANUM]  = 1.0f;
    p.tegula            = 1.0f;
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, &discrimen), VI);
    CREDO_F32_PROXIMUS (discrimen, 1.0f, 0.0001f);
    p.tegula            = 99999.0f;
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, &discrimen),
        XXXII);
    CREDO_F32_PROXIMUS (discrimen, 32.0f / 480.0f, 0.0001f);
    v[GRANITUM_GRANUM]  = 50.0f;
    p.tegula            = 12.0f;
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, NIHIL), XII);
    /* ad proximum rotundatur: 12.3 grana XII sunt, 12.6 XIII */
    v[GRANITUM_GRANUM]  = 1.0f;
    p.tegula            = 12.3f;
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, NIHIL), XII);
    p.tegula            = 12.6f;
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, NIHIL), XIII);
    p.tegula            = 12.0f;
    v[GRANITUM_GRANUM]  = -4.0f;
    p.latus             = DXII;
    p.tegula            = 6.0f;
    /* VI per 0.02 = CCC, supra CCLVI */
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, NIHIL), CCLVI);
    /* numquam minus duobus */
    v[GRANITUM_GRANUM]  = 1.0f;
    p.latus             = XVI;
    p.tegula            = 6.0f;
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, NIHIL), VI);
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(NIHIL, NIHIL),
        ZEPHYRUM);
    p.latus = C;
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, NIHIL),
        ZEPHYRUM);
    CREDO_FALSUM (granitum_superficies_generare(&p, piscina, &t));
    p.latus = VIII;
    CREDO_FALSUM (granitum_superficies_generare(&p, piscina, &t));
    p.latus = MXXIV;
    CREDO_FALSUM (granitum_superficies_generare(&p, piscina, &t));
    p.latus = XVI;
    CREDO_VERUM (granitum_superficies_generare(&p, piscina, &t));
    CREDO_FALSUM (granitum_superficies_generare(NIHIL, piscina, &t));
    CREDO_FALSUM (granitum_superficies_generare(&p, NIHIL, &t));
    CREDO_FALSUM (granitum_superficies_generare(&p, piscina, NIHIL));
    p.valores = NIHIL;
    CREDO_FALSUM (granitum_superficies_generare(&p, piscina, &t));
    CREDO_AEQUALIS_I32 (granitum_superficies_grana(&p, NIHIL),
        ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_imagines (
    CredoContextus* c)
{
                       Piscina* piscina = _piscina();
    GranitumSuperficiesPetitio  p;
    GranitumSuperficiesPetitio  q;
                 TexturaGenita  t;
                 TexturaGenita  iterum;
                 TexturaGenita  alia;
                           f32  v[GRANITUM_PARAMETRA];
                           i32  digestum;
                           i32  x;
                           i32  y;

    (vacuum)c;
    _ordinarii(v);
    _parva(v, &p);
    t       = _generata(piscina, &p);
    iterum  = _generata(piscina, &p);
    CREDO_AEQUALIS_I32 (t.color.latitudo, LXIV);
    CREDO_AEQUALIS_I32 (t.color.altitudo, LXIV);
    CREDO_AEQUALIS_I32 (t.normales.latitudo, LXIV);
    CREDO_AEQUALIS_I32 (t.physica.altitudo, LXIV);
    CREDO_VERUM (_digestum(&t) == _digestum(&iterum));
    digestum = _digestum(&t);
    imprimere("    digestum %u\n", digestum);
    CREDO_AEQUALIS_I32 (digestum, DIGESTUM_FIXUM);
    q        = p;
    q.semen  = VIII;
    alia     = _generata(piscina, &q);
    CREDO_VERUM (_digestum(&alia) != digestum);
    /* opaca omnia; normalis unitaria et ad spectantem; caeruleum
     * physicae plenum; asperitas numquam speculum */
    per (y = ZEPHYRUM; y < LXIV; y++)
    {
        per (x = ZEPHYRUM; x < LXIV; x++)
        {
            s32 nx = _octetus(&t.normales, x, y, ZEPHYRUM) * II - CCLV;
            s32 ny = _octetus(&t.normales, x, y, I) * II - CCLV;
            s32 n_z = _octetus(&t.normales, x, y, II) * II - CCLV;
            s32 quadrata = nx * nx + ny * ny + n_z * n_z;

            si (   _octetus(&t.color, x, y, III)  != CCLV
                || _octetus(&t.physica, x, y, II) != CCLV
                || n_z                            <= ZEPHYRUM
                || quadrata < CCXL * CCXL || quadrata > CCLXX * CCLXX
                || _octetus(&t.physica, x, y, I) < XL)
            {
                CREDO_VERUM (FALSUM);
                x = LXIV;
                y = LXIV;
            }
        }
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_repetitio (
    CredoContextus* c)
{
                       Piscina* piscina = _piscina();
    GranitumSuperficiesPetitio  p;
                 TexturaGenita  t;
                           f32  v[GRANITUM_PARAMETRA];
                           f32  intus;
                           f32  trans;

    (vacuum)c;
    /* grana grossa (VI pixela) et crystalli: sutura, si esset,
     * differentiam trans marginem augeret supra interiorem */
    _ordinarii(v);
    v[GRANITUM_GRANUM]             = 1.0f;
    v[GRANITUM_CRYSTALLI]          = 0.3f;
    v[GRANITUM_CRYSTALLI_MENSURA]  = 3.0f;
    v[GRANITUM_COLOR_ORTHOCLASII]  = 4.0f;
    _parva(v, &p);
    p.latus   = CXXVIII;
    p.tegula  = 24.0f;
    t         = _generata(piscina, &p);
    intus  = (_differentia_columnarum(&t.color, XL, XLI)
        + _differentia_columnarum(&t.color, LXX, LXXI)
        + _differentia_columnarum(&t.color, C, CI)) / 3.0f;
    trans  = _differentia_columnarum(&t.color, CXXVII, ZEPHYRUM);
    imprimere("    columnae: intus %.2f, trans %.2f\n", (duplex)intus,
        (duplex)trans);
    CREDO_VERUM (intus > 1.0f);
    CREDO_VERUM (trans < intus * 1.6f);
    /* columnae longinquae multo magis differunt: mensura valet */
    CREDO_VERUM (_differentia_columnarum(&t.color, X, LXXIV)
        > intus * 1.8f);
    intus  = (_differentia_ordinum(&t.color, XL, XLI)
        + _differentia_ordinum(&t.color, LXX, LXXI)
        + _differentia_ordinum(&t.color, C, CI)) / 3.0f;
    trans  = _differentia_ordinum(&t.color, CXXVII, ZEPHYRUM);
    imprimere("    ordines: intus %.2f, trans %.2f\n", (duplex)intus,
        (duplex)trans);
    CREDO_VERUM (trans < intus * 1.6f);
    CREDO_VERUM (_differentia_ordinum(&t.color, X, LXXIV)
        > intus * 1.8f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_strata (
    CredoContextus* c)
{
                       Piscina* piscina = _piscina();
    GranitumSuperficiesPetitio  p;
                 TexturaGenita  nuda;
                 TexturaGenita  tonus;
                 TexturaGenita  grana;
                 TexturaGenita  subtilis;
                           f32  v[GRANITUM_PARAMETRA];
                           f32  medius[III];
                           i32  x;
                           i32  y;
                           i32  k;
                           b32  aequalis = VERUM;

    (vacuum)c;
    _ordinarii(v);
    v[GRANITUM_GRANUM] = 0.2f;
    granitum_color_medius(v, medius);
    /* CXX grana per latus: discrimen plenum, XIV milia granorum */
    granitum_superficies_ordinaria(v, &p);
    p.latus   = CCLVI;
    p.tegula  = 24.0f;
    p.semen   = III;
    /* nullum stratum: color medius ubique, relevum planum */
    p.strata  = ZEPHYRUM;
    nuda      = _generata(piscina, &p);
    per (y = ZEPHYRUM; y < CCLVI; y += XVII)
    {
        per (x = ZEPHYRUM; x < CCLVI; x += XIII)
        {
            per (k = ZEPHYRUM; k < III; k++)
            {
                s32 d = _octetus(&nuda.color, x, y, k)
                    - (s32)(medius[k] + 0.5f);

                si (d < -I || d > I)
                {
                    aequalis = FALSUM;
                }
            }
            si (   _octetus(&nuda.normales, x, y, ZEPHYRUM) != CXXVIII
                || _octetus(&nuda.normales, x, y, I)        != CXXVIII
                || _octetus(&nuda.normales, x, y, II)       != CCLV)
            {
                aequalis = FALSUM;
            }
        }
    }
    CREDO_VERUM (aequalis);
    CREDO_F32_PROXIMUS (_variantia(&nuda.color), 0.0f, 0.0001f);
    /* tonus solus: variatio lenis circa medium, relevum planum */
    p.strata  = GRANITUM_STRATUM_TONUS;
    tonus     = _generata(piscina, &p);
    CREDO_VERUM (_variantia(&tonus.color) > 0.5f);
    CREDO_VERUM (_variantia(&tonus.color) < 40.0f);
    CREDO_F32_PROXIMUS (_media(&tonus.color, I), medius[I], 4.0f);
    CREDO_VERUM (_differentia_columnarum(&tonus.color, XL, XLI)
        < 0.6f);
    CREDO_AEQUALIS_S32 (_octetus(&tonus.normales, LXX, XC, ZEPHYRUM),
        CXXVIII);
    /* mineralia sola: media imaginis colori medio propinqua (partes
     * mineralium servantur), variatio magna */
    p.strata  = GRANITUM_STRATUM_MINERALIA;
    grana     = _generata(piscina, &p);
    per (k = ZEPHYRUM; k < III; k++)
    {
        imprimere("    canalis %u: media %.1f, color medius %.1f\n", k,
            (duplex)_media(&grana.color, k), (duplex)medius[k]);
        CREDO_F32_PROXIMUS (_media(&grana.color, k), medius[k], 9.0f);
    }
    CREDO_VERUM (_variantia(&grana.color) > 900.0f);
    /* grana subtilia (infra duo pixela): discrimen minuitur, media
     * manet */
    v[GRANITUM_GRANUM]  = 0.02f;
    subtilis            = _generata(piscina, &p);
    imprimere("    variantia: grossa %.0f, subtilis %.0f\n",
        (duplex)_variantia(&grana.color),
        (duplex)_variantia(&subtilis.color));
    CREDO_VERUM (_variantia(&subtilis.color)
        < _variantia(&grana.color) * 0.2f);
    CREDO_VERUM (_variantia(&subtilis.color) > 1.0f);
    CREDO_F32_PROXIMUS (_media(&subtilis.color, I), medius[I], 6.0f);
    /* et relevum subtilis lenius */
    CREDO_VERUM (_variantia(&subtilis.normales)
        < _variantia(&grana.normales));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_mineralia (
    CredoContextus* c)
{
                       Piscina* piscina = _piscina();
    GranitumSuperficiesPetitio  p;
                 TexturaGenita  t;
                 TexturaGenita  u;
                           f32  v[GRANITUM_PARAMETRA];
                           f32  pauca;
                           f32  multa;
                           f32  prismata;

    (vacuum)c;
    _ordinarii(v);
    v[GRANITUM_GRANUM]  = 0.2f;
    v[GRANITUM_MICA]    = 0.0f;
    granitum_superficies_ordinaria(v, &p);
    p.latus   = CCLVI;
    p.tegula  = 24.0f;
    p.strata  = GRANITUM_STRATUM_MINERALIA;
    /* pars obscura imaginis parti mineralium obscurorum respondet:
     * pondera 0.28 0.32 0.30 et obscura 0.02 aut 0.20 */
    v[GRANITUM_OBSCURA]  = 0.02f;
    t                    = _generata(piscina, &p);
    pauca                = _pars_obscura(&t.color, LXX);
    v[GRANITUM_OBSCURA]  = 0.20f;
    t                    = _generata(piscina, &p);
    multa                = _pars_obscura(&t.color, LXX);
    imprimere("    obscura: %.3f (0.022) et %.3f (0.182)\n",
        (duplex)pauca, (duplex)multa);
    CREDO_F32_PROXIMUS (pauca, 0.02f / 0.92f, 0.012f);
    CREDO_F32_PROXIMUS (multa, 0.20f / 1.10f, 0.03f);
    /* prismata viridia: pars eadem, color viridior */
    v[GRANITUM_GENUS_OBSCURORUM]  = 1.0f;
    u                             = _generata(piscina, &p);
    prismata                      = _pars_obscura(&u.color, LXX);
    imprimere("    prismata: %.3f\n", (duplex)prismata);
    CREDO_F32_PROXIMUS (prismata, 0.20f / 1.10f, 0.04f);
    CREDO_VERUM (_pars_mutata(&t.color, &u.color) > 0.1f);
    /* plus quarzi fumosi, imago obscurior; orthoclasium latericium,
     * imago rubrior */
    v[GRANITUM_GENUS_OBSCURORUM]  = 0.0f;
    v[GRANITUM_OBSCURA]           = 0.08f;
    v[GRANITUM_TONUS_QUARZI]      = 0.0f;
    t                             = _generata(piscina, &p);
    v[GRANITUM_TONUS_QUARZI]      = 1.0f;
    u                             = _generata(piscina, &p);
    CREDO_VERUM (_media(&u.color, I) < _media(&t.color, I) - 8.0f);
    v[GRANITUM_COLOR_ORTHOCLASII]  = 4.0f;
    t                              = _generata(piscina, &p);
    CREDO_VERUM (_media(&t.color, ZEPHYRUM) - _media(&t.color, II)
        > _media(&u.color, ZEPHYRUM) - _media(&u.color, II) + 15.0f);
    /* physica: quarzum vitreum est, ergo plus quarzi asperitatem
     * mediam minuit */
    v[GRANITUM_QUARZUM]       = 0.20f;
    v[GRANITUM_ORTHOCLASIUM]  = 0.50f;
    t                         = _generata(piscina, &p);
    v[GRANITUM_QUARZUM]       = 0.40f;
    v[GRANITUM_ORTHOCLASIUM]  = 0.20f;
    u                         = _generata(piscina, &p);
    CREDO_VERUM (_media(&u.physica, I) < _media(&t.physica, I) - 6.0f);
    /* aequalitas minor: grana maiora immixta, variatio longior */
    v[GRANITUM_AEQUALITAS]  = 1.0f;
    t                       = _generata(piscina, &p);
    v[GRANITUM_AEQUALITAS]  = 0.0f;
    u                       = _generata(piscina, &p);
    CREDO_VERUM (_differentia_columnarum(&u.color, XL, XLI)
        < _differentia_columnarum(&t.color, XL, XLI));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_crystalli (
    CredoContextus* c)
{
                       Piscina* piscina = _piscina();
    GranitumSuperficiesPetitio  p;
                 TexturaGenita  sine;
                 TexturaGenita  cum;
                 TexturaGenita  plures;
                 TexturaGenita  orae;
                           f32  v[GRANITUM_PARAMETRA];
                           f32  pars;
                           f32  pars_maior;

    (vacuum)c;
    _ordinarii(v);
    v[GRANITUM_GRANUM]             = 0.2f;
    v[GRANITUM_COLOR_ORTHOCLASII]  = 4.0f;
    v[GRANITUM_CRYSTALLI_MENSURA]  = 2.0f;
    granitum_superficies_ordinaria(v, &p);
    p.latus   = CCLVI;
    p.tegula  = 24.0f;
    /* pars nulla: stratum crystallorum nihil pingit */
    p.strata  = GRANITUM_STRATA_OMNIA;
    cum       = _generata(piscina, &p);
    p.strata  = GRANITUM_STRATA_OMNIA & ~GRANITUM_STRATUM_CRYSTALLI;
    sine      = _generata(piscina, &p);
    CREDO_VERUM (_digestum(&cum) == _digestum(&sine));
    /* pars 0.15 et 0.40: pixela mutata parti respondent (lata
     * tolerantia: forma et margo variant) */
    p.strata               = GRANITUM_STRATA_OMNIA;
    v[GRANITUM_CRYSTALLI]  = 0.15f;
    cum                    = _generata(piscina, &p);
    pars                   = _pars_mutata(&sine.color, &cum.color);
    v[GRANITUM_CRYSTALLI]  = 0.40f;
    plures                 = _generata(piscina, &p);
    pars_maior             = _pars_mutata(&sine.color, &plures.color);
    imprimere("    crystalli: %.3f (0.15) et %.3f (0.40)\n",
        (duplex)pars, (duplex)pars_maior);
    CREDO_F32_PROXIMUS (pars, 0.15f, 0.07f);
    CREDO_F32_PROXIMUS (pars_maior, 0.40f, 0.14f);
    CREDO_VERUM (pars_maior > pars * 1.8f);
    /* crystalli latericii: imago rubrior */
    CREDO_VERUM (_media(&plures.color, ZEPHYRUM)
            - _media(&plures.color, II)
        > _media(&sine.color, ZEPHYRUM) - _media(&sine.color, II)
            + 6.0f);
    /* stratum omissum eos tollit */
    p.strata  = GRANITUM_STRATA_OMNIA & ~GRANITUM_STRATUM_CRYSTALLI;
    cum       = _generata(piscina, &p);
    CREDO_VERUM (_digestum(&cum) == _digestum(&sine));
    /* orae: rotundi cum ora pallida (plagioclasium): imago minus
     * rubra quam sine oris, forma alia */
    p.strata          = GRANITUM_STRATA_OMNIA;
    v[GRANITUM_ORAE]  = 1.0f;
    orae              = _generata(piscina, &p);
    CREDO_VERUM (_digestum(&orae) != _digestum(&plures));
    CREDO_VERUM (_pars_mutata(&orae.color, &plures.color) > 0.05f);
    /* mensura maior: crystalli pauciores et maiores, pars similis */
    v[GRANITUM_ORAE] = 0.0f;
    v[GRANITUM_CRYSTALLI_MENSURA] = 4.0f;
    cum = _generata(piscina, &p);
    pars = _pars_mutata(&sine.color, &cum.color);
    imprimere("    crystalli magni: %.3f\n", (duplex)pars);
    CREDO_F32_PROXIMUS (pars, 0.40f, 0.16f);
    CREDO_VERUM (_differentia_columnarum(&cum.color, XL, XLI)
        < _differentia_columnarum(&plures.color, XL, XLI) + 4.0f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_parametra (
    CredoContextus* c)
{
                       Piscina* piscina = _piscina();
    GranitumSuperficiesPetitio  p;
                 TexturaGenita  imum;
                 TexturaGenita  summum;
                 TexturaGenita  extra;
                           f32  v[GRANITUM_PARAMETRA];
                           i32  k;

    (vacuum)c;
    /* quodque parametrum aliquid mutat, et extra fines cogitur.
     * Crystalli adsunt, ut mensura, ordo et orae appareant; grana
     * pingi possunt */
    per (k = ZEPHYRUM; k < GRANITUM_PARAMETRA_CORPORIS; k++)
    {
        constans GenitorParametrum* par
            = &GRANITUM_FAMILIA.parametra[k];

        _ordinarii(v);
        v[GRANITUM_GRANUM]     = 0.2f;
        v[GRANITUM_CRYSTALLI]  = 0.2f;
        _parva(v, &p);
        p.latus   = CXXVIII;
        p.tegula  = 24.0f;
        v[k]      = par->minimum;
        imum      = _generata(piscina, &p);
        v[k]      = par->maximum;
        summum    = _generata(piscina, &p);
        si (_digestum(&imum) == _digestum(&summum))
        {
            imprimere("    parametrum %s nihil mutat\n", par->titulus);
        }
        CREDO_VERUM (_digestum(&imum) != _digestum(&summum));
        v[k]   = par->maximum + 7.5f;
        extra  = _generata(piscina, &p);
        CREDO_VERUM (_digestum(&extra) == _digestum(&summum));
        v[k]   = par->minimum - 3.0f;
        extra  = _generata(piscina, &p);
        CREDO_VERUM (_digestum(&extra) == _digestum(&imum));
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "interfacies", _sectio_interfacies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "imagines", _sectio_imagines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "repetitio", _sectio_repetitio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "strata", _sectio_strata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mineralia", _sectio_mineralia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "crystalli", _sectio_crystalli, NIHIL, NIHIL, NIHIL, NIHIL },
    { "parametra", _sectio_parametra, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("granitum_superficies", SECTIONES);
}
