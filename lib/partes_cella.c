/* partes_cella.c - vide partes_cella.h */

#include "partes_cella.h"
#include "partes_faber.h"
#include "partes_lapidea.h"
#include "partes_ornatus.h"
#include <math.h>

#define PI  3.14159265f

nomen structura {
    PartesColor lapis;
    PartesColor corona;       /* lapides summi, clariores */
    PartesColor solum;
    PartesColor ferrum;
} Colores;

interior Colores
_colores (
    PartesFaber* f)
{
    Colores c;

    c.lapis   = partes_color(f, 92.0f, 104.0f, 122.0f, 0.13f);
    c.corona  = partes_color(f, 124.0f, 134.0f, 150.0f, 0.07f);
    c.solum   = partes_color(f, 78.0f, 96.0f, 104.0f, 0.12f);
    c.ferrum  = partes_color(f, 70.0f, 78.0f, 92.0f, 0.06f);
    redde c;
}

interior vacuum
_columnam (
         PartesFaber* f,
    constans Colores* c,
                 f32  altitudo,
                 b32  fracta)
{
    PartesAnulus anuli[II];

    partes_lapis(f, c->corona, 0.0f, -0.1f, 0.0f, 1.2f, 0.34f, 1.2f);
    anuli[ZEPHYRUM].y       = 0.2f;
    anuli[ZEPHYRUM].radius  = 0.46f;
    anuli[I].y              = altitudo;
    anuli[I].radius         = 0.41f;
    partes_tornus(f, c->lapis, c->corona, 0.0f, 0.0f, anuli, II, X,
        fracta ? 0.05f : 0.0f);
    si (!fracta)
    {
        partes_lapis(f, c->corona, 0.0f, altitudo, 0.0f, 1.06f, 0.24f,
            1.06f);
    }
}

interior vacuum
_pontem (
         PartesFaber* f,
    constans Colores* c,
                 f32  l,
                 f32  b)
{
    i32 k;

    partes_pavimentum(f, c->solum, l, b - 0.5f, 0.0f, 0.02f);
    partes_lapis(f, c->ferrum, 0.0f, -0.4f, 0.0f, l, 0.28f, b - 0.4f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 z = k ? b * 0.5f - 0.12f : -b * 0.5f + 0.12f;

        partes_ordines(f, c->corona, c->corona, l, -0.42f, 0.2f, z, 0.24f);
    }
}

interior vacuum
_aquam (
    PartesFaber* f,
            f32  l,
            f32  b)
{
    PartesColor alta  = partes_color(f, 38.0f, 84.0f, 92.0f, 0.08f);
    PartesColor vada  = partes_color(f, 48.0f, 104.0f, 108.0f, 0.06f);

    partes_planum(f, alta, vada, l, b, PARTES_AQUAE_LIBRA, 0.05f);
}

Statua*
partes_cellam_struere (
                 Piscina* piscina,
    constans PartisForma* forma)
{
    PartesFaber f;
        Colores c;
            f32 l = (f32)forma->longitudo * PARTES_QUARTA;
            f32 b = (f32)forma->latitudo * PARTES_QUARTA;
            f32 imum = (f32)forma->imum * PARTES_QUARTA;
            f32 h = (f32)forma->summum * PARTES_QUARTA;
            i32 k;

    si (!partes_fabrum_parare(&f, piscina, forma->varietas * XXXI
        + (i32)forma->genus))
    {
        redde NIHIL;
    }
    c = _colores(&f);
    commutatio (forma->genus)
    {
        casus PARS_SOLUM:
            partes_corpus(&f, c.lapis, c.ferrum, l, b, imum, -0.16f);
            partes_pavimentum(&f, c.solum, l, b, 0.0f, 0.03f);
            frange;
        casus PARS_AQUA:
            _aquam(&f, l, b);
            frange;
        casus PARS_MURUS:
            partes_ordines(&f, c.lapis, c.corona, l, PARTES_MURI_IMUM,
                PARTES_MURI_ALTITUDO, 0.0f, 1.0f);
            frange;
        casus PARS_OSTIUM:
            per (k = ZEPHYRUM; k < II; k++)
            {
                f32 x = k ? 1.75f : -1.75f;

                partes_lapis(&f, c.lapis, x, PARTES_MURI_IMUM, 0.0f,
                    0.5f, 2.8f, 1.12f);
                partes_lapis(&f, c.corona, x, 1.8f, 0.0f, 0.66f, 0.2f,
                    1.26f);
            }
            frange;
        casus PARS_ANGULUS:
            partes_lapis(&f, c.lapis, 0.0f, PARTES_MURI_IMUM, 0.0f,
                1.1f, 2.5f, 1.1f);
            partes_lapis(&f, c.corona, 0.0f, 1.5f, 0.0f, 1.22f, 0.18f,
                1.22f);
            frange;
        casus PARS_COLUMNA:
            _columnam(&f, &c, 2.1f, FALSUM);
            frange;
        casus PARS_STALAGMITAE:
            _columnam(&f, &c, 0.95f, VERUM);
            partes_lapis(&f, c.lapis, 0.62f, -0.05f, 0.5f, 0.5f, 0.3f,
                0.4f);
            partes_saxum(&f, c.lapis, -0.6f, -0.05f, 0.55f, 0.2f);
            frange;
        casus PARS_SUGGESTUS:
            partes_corpus(&f, c.lapis, c.ferrum, l, b, imum - 0.1f, h - 0.16f);
            partes_pavimentum(&f, c.corona, l, b, h, 0.0f);
            frange;
        casus PARS_MOLES:
            partes_corpus(&f, c.lapis, c.ferrum, l, b, imum - 0.1f, h - 0.16f);
            partes_pavimentum(&f, c.corona, l, b, h, 0.12f);
            frange;
        casus PARS_PONS:
            _pontem(&f, &c, l, b);
            frange;
        casus PARS_RIPA:
            partes_ordines(&f, c.lapis, c.corona, l, -1.4f, 0.02f, 0.1f,
                0.44f);
            frange;
        casus PARS_RIPAE_ANGULUS:
            partes_lapis(&f, c.corona, 0.05f, -1.4f, 0.05f, 0.6f, 1.44f,
                0.6f);
            frange;
        casus PARS_FUNGI:
            partes_fungos_pallidos(&f);
            frange;
        casus PARS_RUDERA:
            per (k = ZEPHYRUM; k < VII; k++)
            {
                partes_lapis(&f, k % III ? c.lapis : c.corona,
                    partes_tremor(&f, 0.6f), k < V ? -0.05f : 0.2f,
                    partes_tremor(&f, 0.6f), 0.3f + sors_f32(&f.sors)
                    * 0.35f, 0.28f, 0.28f + sors_f32(&f.sors) * 0.2f);
            }
            frange;
        casus PARS_DOLIUM:
            partes_dolium(&f);
            frange;
        casus PARS_ARCA:
            partes_arca(&f);
            frange;
        casus PARS_ARA:
            partes_aram_lapideam(&f, c.lapis, c.corona);
            frange;
        casus PARS_CRYSTALLI:
            partes_crystallos(&f, forma->varietas);
            frange;
        casus PARS_OSSA:
            partes_ossa(&f);
            frange;
        casus PARS_FILICES:
            partes_filices(&f);
            frange;
        casus PARS_AMPHORAE:
            partes_amphoras(&f);
            frange;
        casus PARS_NYMPHAEAE:
            partes_nymphaeas(&f, forma->varietas);
            frange;
        ordinarius:
            redde NIHIL;
    }
    redde partes_finire(&f);
}
