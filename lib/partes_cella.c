/* partes_cella.c - vide partes_cella.h */

#include "partes_cella.h"
#include "partes_faber.h"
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

/* ordines lapidum quadratorum ab @imum ad @summum, crassitudo @longa */
interior vacuum
_ordines (
    PartesFaber* f,
    PartesColor  color,
    PartesColor  corona,
            f32  longitudo,
            f32  imum,
            f32  summum,
            f32  z,
            f32  longa)
{
    i32 linea = ZEPHYRUM;
    f32 y;

    per (y = imum; y < summum - 0.01f; y += 0.5f)
    {
        f32 alta  = summum - y < 0.5f ? summum - y : 0.5f;
        f32 u     = -longitudo * 0.5f;

        dum (u < longitudo * 0.5f - 0.01f)
        {
            f32 l = linea % II && u < -longitudo * 0.5f + 0.01f ? 0.55f
                : 0.9f + sors_f32(&f->sors) * 0.5f;

            si (u + l > longitudo * 0.5f - 0.4f)
            {
                l = longitudo * 0.5f - u;
            }
            partes_lapis(f, y + alta > summum - 0.01f ? corona : color,
                u + l * 0.5f, y, z, l - 0.05f, alta - 0.04f, longa
                - sors_f32(&f->sors) * 0.06f);
            u += l;
        }
        linea++;
    }
}

/* corpus lapideum: latera ordinibus tecta */
interior vacuum
_corpus (
         PartesFaber* f,
    constans Colores* c,
                 f32  l,
                 f32  b,
                 f32  imum,
                 f32  summum)
{
    f32 y;
    i32 k;

    partes_lapis(f, c->ferrum, 0.0f, imum, 0.0f, l - 0.1f, summum
        - imum, b - 0.1f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 signum = k ? 1.0f : -1.0f;

        _ordines(f, c->lapis, c->lapis, l, imum, summum, signum * (b
            * 0.5f - 0.2f), 0.4f);
        per (y = imum; y < summum - 0.01f; y += 0.5f)
        {
            f32 alta  = summum - y < 0.5f ? summum - y : 0.5f;
            i32 n     = (i32)((b - 0.8f) / 1.1f + 0.5f);
            f32 q;
            i32 j;

            n = n < I ? I : n;
            q = (b - 0.8f) / (f32)n;
            per (j = ZEPHYRUM; j < n; j++)
            {
                partes_lapis(f, c->lapis, signum * (l * 0.5f - 0.2f), y,
                    ((f32)j + 0.5f) * q - (b - 0.8f) * 0.5f, 0.4f
                    - sors_f32(&f->sors) * 0.05f, alta - 0.04f, q
                    - 0.04f);
            }
        }
    }
}

/* lapides circiter I x I, ad mensuram aptati */
interior vacuum
_pavimentum (
    PartesFaber* f,
    PartesColor  color,
            f32  l,
            f32  b,
            f32  y,
            f32  cavum)
{
    i32 nx   = (i32)(l + 0.5f);
    i32 n_z  = (i32)(b + 0.5f);
    i32 x;
    i32 z;

    nx   = nx < I ? I : nx;
    n_z  = n_z < I ? I : n_z;
    per (x = ZEPHYRUM; x < nx; x++)
    {
        per (z = ZEPHYRUM; z < n_z; z++)
        {
            partes_lapis(f, color, ((f32)x + 0.5f) * l / (f32)nx - l
                * 0.5f, y - 0.16f, ((f32)z + 0.5f) * b / (f32)n_z - b
                * 0.5f, l / (f32)nx - 0.05f, 0.16f - sors_f32(&f->sors)
                * cavum, b / (f32)n_z - 0.05f);
        }
    }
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

    _pavimentum(f, c->solum, l, b - 0.5f, 0.0f, 0.02f);
    partes_lapis(f, c->ferrum, 0.0f, -0.4f, 0.0f, l, 0.28f, b - 0.4f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 z = k ? b * 0.5f - 0.12f : -b * 0.5f + 0.12f;

        _ordines(f, c->corona, c->corona, l, -0.42f, 0.2f, z, 0.24f);
    }
}

interior vacuum
_aram (
         PartesFaber* f,
    constans Colores* c)
{
    PartesColor crux = partes_color(f, 226.0f, 186.0f, 96.0f, 0.05f);
    PartesColor cera = partes_color(f, 232.0f, 222.0f, 196.0f, 0.04f);
    PartesColor linteum = partes_color(f, 214.0f, 210.0f, 200.0f,
        0.03f);
            s32 lux = partes_lucem(f, 255.0f, 206.0f, 120.0f);
            i32 k;

    partes_lapis(f, c->lapis, 0.0f, -0.05f, 0.0f, 2.7f, 0.25f, 2.3f);
    partes_lapis(f, c->lapis, 0.0f, 0.2f, 0.0f, 1.5f, 0.66f, 0.76f);
    partes_lapis(f, c->corona, 0.0f, 0.86f, 0.0f, 1.76f, 0.14f, 0.96f);
    partes_lapis(f, linteum, 0.0f, 0.52f, 0.0f, 0.6f, 0.5f, 1.0f);
    partes_lapis(f, crux, 0.0f, 1.0f, -0.2f, 0.4f, 0.1f, 0.3f);
    partes_lapis(f, crux, 0.0f, 1.1f, -0.2f, 0.12f, 1.0f, 0.12f);
    partes_lapis(f, crux, 0.0f, 1.66f, -0.2f, 0.62f, 0.12f, 0.12f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = (k % II ? 0.62f : 0.4f) * (k / II ? 1.0f : -1.0f);

        partes_candela(f, cera, lux, x, 1.0f, -0.12f, k % II ? 0.26f
            : 0.38f);
    }
    partes_candela(f, cera, lux, -1.1f, 0.2f, 0.85f, 0.4f);
    partes_candela(f, cera, lux, 1.1f, 0.2f, 0.85f, 0.4f);
}

/* fungi pallidi in rimis: eidem loci, minus lucis */
interior vacuum
_fungos (
    PartesFaber* f)
{
    PartesColor stipes = partes_color(f, 190.0f, 184.0f, 168.0f,
        0.05f);
    PartesColor pileus = partes_color(f, 172.0f, 120.0f, 84.0f, 0.1f);
            i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        PartesAnulus anuli[III];
                 f32 a = (f32)k * PI / 3.0f + partes_tremor(f,
                     0.4f);
                 f32 d = k ? 0.36f
                     + sors_f32(&f->sors) * 0.2f : 0.0f;
                 f32 alta  = k ? 0.22f + sors_f32(&f->sors) * 0.3f
                     : 0.7f;
                 f32 x = d * (f32)cos((f64)a);
                 f32 z = d * (f32)sin((f64)a);

        anuli[ZEPHYRUM].y       = -0.03f;
        anuli[ZEPHYRUM].radius  = alta * 0.12f;
        anuli[I].y              = alta * 0.7f;
        anuli[I].radius         = alta * 0.09f;
        partes_tornus(f, stipes, stipes, x, z, anuli, II, VI, 0.05f);
        anuli[ZEPHYRUM].y       = alta * 0.62f;
        anuli[ZEPHYRUM].radius  = alta * 0.38f;
        anuli[I].y              = alta * 0.85f;
        anuli[I].radius         = alta * 0.28f;
        anuli[II].y             = alta;
        anuli[II].radius        = alta * 0.08f;
        partes_tornus(f, pileus, pileus, x, z, anuli, III, VII, 0.05f);
    }
}

interior vacuum
_aquam (
    PartesFaber* f,
            f32  l,
            f32  b)
{
    PartesColor alta = partes_color(f, 38.0f, 84.0f, 92.0f, 0.08f);
    PartesColor vada = partes_color(f, 48.0f, 104.0f, 108.0f, 0.06f);

    partes_planum(f, alta, vada, l, b, PARTES_AQUAE_LIBRA, 0.05f);
}

Statua*
partes_cellam_struere (
                 Piscina* piscina,
    constans PartisForma* forma)
{
    PartesFaber f;
        Colores c;
            f32 l     = (f32)forma->longitudo * PARTES_QUARTA;
            f32 b     = (f32)forma->latitudo * PARTES_QUARTA;
            f32 imum  = (f32)forma->imum * PARTES_QUARTA;
            f32 h     = (f32)forma->summum * PARTES_QUARTA;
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
            _corpus(&f, &c, l, b, imum, -0.16f);
            _pavimentum(&f, c.solum, l, b, 0.0f, 0.03f);
            frange;
        casus PARS_AQUA:
            _aquam(&f, l, b);
            frange;
        casus PARS_MURUS:
            _ordines(&f, c.lapis, c.corona, l, PARTES_MURI_IMUM,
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
            _corpus(&f, &c, l, b, imum - 0.1f, h - 0.16f);
            _pavimentum(&f, c.corona, l, b, h, 0.0f);
            frange;
        casus PARS_MOLES:
            _corpus(&f, &c, l, b, imum - 0.1f, h - 0.16f);
            _pavimentum(&f, c.corona, l, b, h, 0.12f);
            frange;
        casus PARS_PONS:
            _pontem(&f, &c, l, b);
            frange;
        casus PARS_RIPA:
            _ordines(&f, c.lapis, c.corona, l, -1.4f, 0.02f, 0.1f,
                0.44f);
            frange;
        casus PARS_RIPAE_ANGULUS:
            partes_lapis(&f, c.corona, 0.05f, -1.4f, 0.05f, 0.6f, 1.44f,
                0.6f);
            frange;
        casus PARS_FUNGI:
            _fungos(&f);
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
            _aram(&f, &c);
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
        ordinarius:
            redde NIHIL;
    }
    redde partes_finire(&f);
}
