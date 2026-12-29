/* partes_cisterna.c - vide partes_cisterna.h */

#include "partes_cisterna.h"
#include "partes_faber.h"
#include "partes_lapidea.h"
#include "partes_ornatus.h"
#include <math.h>

#define PI                3.14159265f
#define FORNIX_INTERVALLUM 2.75f    /* inter pilas muri */
#define FORNIX_CUNEI      IX
#define PILA_LATA         0.5f
#define MURI_FRONS        0.3f      /* lateres; pilae ad 0.5 */
#define LACUNAE_LIBRA     (-0.07f)  /* ubi lapis soli deest */
#define AQUAE_NITOR       0.82f

nomen structura {
    PartesColor later;
    PartesColor marmor;
    PartesColor lapis;        /* soli */
    PartesColor uvidum;       /* infra libram et prope eam */
    PartesColor umbra;        /* sub arcubus, in rimis */
    PartesColor muscus;
    PartesColor aqua;
    PartesColor vadum;
    PartesColor lacuna;       /* tenuis: non pro alta habeatur */
} Colores;

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior Colores
_colores (
    PartesFaber* f)
{
    Colores c;

    c.later   = partes_color(f, 146.0f, 98.0f, 80.0f, 0.13f);
    c.marmor  = partes_color(f, 182.0f, 175.0f, 156.0f, 0.06f);
    c.lapis   = partes_color(f, 136.0f, 131.0f, 118.0f, 0.10f);
    c.uvidum  = partes_color(f, 82.0f, 98.0f, 78.0f, 0.14f);
    c.umbra   = partes_color(f, 40.0f, 44.0f, 50.0f, 0.08f);
    c.muscus  = partes_color(f, 96.0f, 134.0f, 70.0f, 0.14f);
    c.aqua    = partes_color(f, 22.0f, 94.0f, 106.0f, 0.10f);
    c.vadum   = partes_color(f, 34.0f, 120.0f, 128.0f, 0.08f);
    c.lacuna  = partes_color(f, 104.0f, 132.0f, 126.0f, 0.05f);
    redde c;
}

/* arcus cuneorum ante murum: @radius interior, crassus 0.24 */
interior vacuum
_arcum (
         PartesFaber* f,
    constans Colores* c,
                 f32  x,
                 f32  y,
                 f32  radius)
{
    i32 k;

    per (k = ZEPHYRUM; k < FORNIX_CUNEI; k++)
    {
        PartesColor color = k == FORNIX_CUNEI / II ? c->marmor : c->later;
        f32 a  = (f32)k * PI / (f32)FORNIX_CUNEI + 0.012f;
        f32 b  = (f32)(k + I) * PI / (f32)FORNIX_CUNEI - 0.012f;
        f32 r  = radius + 0.24f;
        f32 z  = MURI_FRONS + 0.1f + sors_f32(&f->sors) * 0.03f;
        StereometriaVector p[IV];
        StereometriaVector q[IV];
        StereometriaVector medium;
                       i32 j;

        p[ZEPHYRUM] = _v(x + radius * (f32)cos((f64)a), y + radius
            * (f32)sin((f64)a), z);
        p[I] = _v(x + r * (f32)cos((f64)a), y + r * (f32)sin((f64)a), z);
        p[II] = _v(x + r * (f32)cos((f64)b), y + r * (f32)sin((f64)b),
            z);
        p[III] = _v(x + radius * (f32)cos((f64)b), y + radius
            * (f32)sin((f64)b), z);
        medium = _v((p[ZEPHYRUM].x + p[II].x) * 0.5f, (p[ZEPHYRUM].y
            + p[II].y) * 0.5f, MURI_FRONS - 0.05f);
        per (j = ZEPHYRUM; j < IV; j++)
        {
            q[j]    = p[j];
            q[j].z  = MURI_FRONS - 0.05f;
        }
        partes_triangulum(f, color, color, p[ZEPHYRUM], p[I], p[II],
            medium);
        partes_triangulum(f, color, color, p[ZEPHYRUM], p[II], p[III],
            medium);
        per (j = ZEPHYRUM; j < IV; j++)
        {
            i32 n = (j + I) % IV;

            partes_triangulum(f, color, color, p[j], p[n], q[n], medium);
            partes_triangulum(f, color, color, p[j], q[n], q[j], medium);
        }
        /* umbra sub cuneo, usque ad medium arcus */
        partes_triangulum(f, c->umbra, c->umbra, _v(x, y, MURI_FRONS
            + 0.015f), _v(x + (radius + 0.05f) * (f32)cos((f64)(a
            - 0.02f)), y + (radius + 0.05f) * (f32)sin((f64)(a - 0.02f)),
            MURI_FRONS + 0.015f), _v(x + (radius + 0.05f)
            * (f32)cos((f64)(b + 0.02f)), y + (radius + 0.05f)
            * (f32)sin((f64)(b + 0.02f)), MURI_FRONS + 0.015f),
            _v(x, y, 0.0f));
    }
}

/* aqua ex ore aeneo in murum infixo cadens */
interior vacuum
_salientem (
         PartesFaber* f,
    constans Colores* c,
                 f32  x)
{
    PartesColor aes  = partes_color(f, 176.0f, 136.0f, 70.0f, 0.08f);
    PartesColor spuma = partes_color(f, 206.0f, 238.0f, 236.0f, 0.05f);

    partes_lapis(f, aes, x, 0.62f, MURI_FRONS + 0.04f, 0.36f, 0.36f,
        0.12f);
    partes_lapis(f, aes, x, 0.7f, MURI_FRONS + 0.16f, 0.16f, 0.14f,
        0.2f);
    partes_lapis(f, c->vadum, x, 0.02f, MURI_FRONS + 0.27f, 0.11f, 0.72f,
        0.06f);
    partes_lapis(f, spuma, x + 0.03f, 0.02f, MURI_FRONS + 0.31f, 0.035f,
        0.7f, 0.03f);
    partes_lapis(f, spuma, x, -0.02f, MURI_FRONS + 0.29f, 0.34f, 0.06f,
        0.2f);
    partes_lapis(f, c->vadum, x, -0.02f, MURI_FRONS + 0.3f, 0.62f, 0.035f,
        0.38f);
}

interior vacuum
_murum (
         PartesFaber* f,
    constans Colores* c,
                 f32  l)
{
    i32 n  = (i32)(l / FORNIX_INTERVALLUM + 0.5f);
    f32 q;
    f32 radius;
    i32 fons;
    i32 k;

    n       = n < I ? I : n;
    q       = l / (f32)n;
    radius  = q * 0.5f - PILA_LATA * 0.5f - 0.14f;
    radius  = radius > 0.96f ? 0.96f : radius;
    fons    = sors_intra(&f->sors, n + I);
    partes_ordines(f, c->uvidum, c->uvidum, l, PARTES_MURI_IMUM, 0.0f,
        -0.1f, 0.8f);
    partes_ordines(f, c->later, c->later, l, 0.0f, 1.26f, -0.1f, 0.8f);
    partes_ordines(f, c->marmor, c->marmor, l, 1.26f,
        PARTES_MURI_ALTITUDO, 0.0f, 1.0f);
    per (k = ZEPHYRUM; k <= n; k++)
    {
        /* pilae: in finibus dimidiae */
        f32 lata = k == ZEPHYRUM || k == n ? PILA_LATA * 0.5f : PILA_LATA;
        f32 x    = -l * 0.5f + (f32)k * q + (k == ZEPHYRUM ? lata * 0.5f
            : k == n ? -lata * 0.5f : 0.0f);

        partes_lapis(f, c->uvidum, x, PARTES_MURI_IMUM, 0.36f, lata,
            1.1f, 0.2f);
        partes_lapis(f, c->marmor, x, 0.1f, 0.36f, lata * 0.86f, 0.98f,
            0.18f);
        partes_lapis(f, c->marmor, x, 1.08f, 0.38f, lata, 0.18f, 0.22f);
    }
    per (k = ZEPHYRUM; radius > 0.3f && k < n; k++)
    {
        f32 x = ((f32)k + 0.5f) * q - l * 0.5f;

        _arcum(f, c, x, 0.0f, radius);
        partes_lapis(f, c->umbra, x, PARTES_MURI_IMUM, MURI_FRONS
            - 0.01f, radius * 2.0f, 1.0f, 0.05f);
        si (k == fons)
        {
            _salientem(f, c, x);
        }
    }
    /* muscus de corona pendens */
    n = (i32)(l * 0.6f) + I;
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 x = partes_tremor(f, l * 0.5f - 0.3f);
        f32 a = 0.12f + sors_f32(&f->sors) * 0.3f;

        partes_lapis(f, c->muscus, x, 1.5f - a, 0.49f, 0.16f
            + sors_f32(&f->sors) * 0.3f, a, 0.05f);
    }
}

/* columna alba: basis, scapus gracilescens, capitulum */
interior vacuum
_columnam (
         PartesFaber* f,
    constans Colores* c,
                 f32  altitudo,
                 b32  fracta)
{
    PartesAnulus anuli[IV];

    partes_lapis(f, c->marmor, 0.0f, -0.1f, 0.0f, 1.08f, 0.24f, 1.08f);
    anuli[ZEPHYRUM].y       = 0.12f;
    anuli[ZEPHYRUM].radius  = 0.49f;
    anuli[I].y              = 0.24f;
    anuli[I].radius         = 0.49f;
    anuli[II].y             = 0.32f;
    anuli[II].radius        = 0.4f;
    partes_tornus(f, c->uvidum, c->uvidum, 0.0f, 0.0f, anuli, III, XII,
        0.0f);
    anuli[ZEPHYRUM].y       = 0.3f;
    anuli[ZEPHYRUM].radius  = 0.385f;
    anuli[I].y              = altitudo;
    anuli[I].radius         = 0.33f;
    partes_tornus(f, c->marmor, c->marmor, 0.0f, 0.0f, anuli, II, XII,
        fracta ? 0.05f : 0.0f);
    si (!fracta)
    {
        anuli[ZEPHYRUM].y       = altitudo - 0.02f;
        anuli[ZEPHYRUM].radius  = 0.33f;
        anuli[I].y              = altitudo + 0.26f;
        anuli[I].radius         = 0.5f;
        partes_tornus(f, c->marmor, c->marmor, 0.0f, 0.0f, anuli, II,
            VIII, 0.02f);
        partes_lapis(f, c->marmor, 0.0f, altitudo + 0.24f, 0.0f, 1.04f,
            0.16f, 1.04f);
    }
}

/* lapides soli, quorum aliqui desunt: ibi aqua stat */
interior vacuum
_pavimentum (
         PartesFaber* f,
    constans Colores* c,
                 f32  l,
                 f32  b)
{
    i32 nx  = (i32)(l + 0.5f);
    i32 n_z  = (i32)(b + 0.5f);
    f32 q_x;
    f32 q_z;
    i32 x;
    i32 z;

    nx  = nx < I ? I : nx;
    n_z  = n_z < I ? I : n_z;
    q_x  = l / (f32)nx;
    q_z  = b / (f32)n_z;
    per (x = ZEPHYRUM; x < nx; x++)
    {
        per (z = ZEPHYRUM; z < n_z; z++)
        {
            f32 u      = ((f32)x + 0.5f) * q_x - l * 0.5f;
            f32 w      = ((f32)z + 0.5f) * q_z - b * 0.5f;
            b32 margo  = x == ZEPHYRUM || z == ZEPHYRUM || x == nx - I
                || z == n_z - I;

            si (!margo && sors_casu(&f->sors, I, XII))
            {
                partes_lapis(f, c->lacuna, u, -0.17f, w, q_x + 0.02f, 0.17f
                    + LACUNAE_LIBRA, q_z + 0.02f);
                /* frustum lapidis fracti interdum manet */
                si (sors_casu(&f->sors, I, II))
                {
                    partes_lapis(f, c->uvidum, u + q_x * 0.24f, -0.16f,
                        w - q_z * 0.22f, q_x * 0.45f, 0.14f, q_z * 0.5f);
                }
                perge;
            }
            partes_lapis(f, sors_casu(&f->sors, I, IX) ? c->uvidum
                : c->lapis, u, -0.16f, w, q_x - 0.05f, 0.16f
                - sors_f32(&f->sors) * 0.03f, q_z - 0.05f);
        }
    }
}

/* pila in aqua stans: infra solum uvida, supra latericia */
interior vacuum
_pilam (
         PartesFaber* f,
    constans Colores* c,
                 f32  l,
                 f32  b,
                 f32  imum,
                 f32  h,
                 f32  cavum)
{
    si (imum < 0.0f)
    {
        partes_corpus(f, c->uvidum, c->umbra, l, b, imum - 0.1f, h
            - 0.16f < 0.0f ? h - 0.16f : 0.0f);
    }
    si (h > 0.17f)
    {
        partes_corpus(f, c->later, c->umbra, l, b, imum < 0.0f ? 0.0f
            : imum - 0.1f, h - 0.16f);
    }
    partes_pavimentum(f, c->marmor, l, b, h, cavum);
}

interior vacuum
_pontem (
         PartesFaber* f,
    constans Colores* c,
                 f32  l,
                 f32  b)
{
    i32 n = (i32)(l / 0.55f + 0.5f);
    i32 k;

    /* tabulae transversae in trabibus duabus */
    PartesColor lignum = partes_color(f, 138.0f, 100.0f, 66.0f, 0.16f);

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 q = l / (f32)n;

        partes_lapis(f, lignum, ((f32)k + 0.5f) * q - l * 0.5f, -0.12f,
            partes_tremor(f, 0.03f), q - 0.05f, 0.12f - sors_f32(&f->sors)
            * 0.02f, b - 0.08f - sors_f32(&f->sors) * 0.08f);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 z = (k ? 1.0f : -1.0f) * (b * 0.5f - 0.2f);

        partes_lapis(f, c->uvidum, 0.0f, -0.32f, z, l, 0.2f, 0.18f);
        partes_lapis(f, lignum, -l * 0.5f + 0.1f, -0.9f, z, 0.2f, 0.86f,
            0.2f);
        partes_lapis(f, lignum, l * 0.5f - 0.1f, -0.9f, z, 0.2f, 0.86f,
            0.2f);
    }
}

interior vacuum
_ostium (
         PartesFaber* f,
    constans Colores* c)
{
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = k ? 1.75f : -1.75f;

        partes_lapis(f, c->uvidum, x, PARTES_MURI_IMUM, 0.0f, 0.5f, 1.14f,
            1.1f);
        partes_lapis(f, c->marmor, x, 0.14f, 0.0f, 0.42f, 1.5f, 1.0f);
        partes_lapis(f, c->marmor, x, 1.64f, 0.0f, 0.56f, 0.12f, 1.14f);
        partes_lapis(f, c->marmor, x, 1.76f, 0.0f, 0.7f, 0.16f, 1.28f);
    }
}

interior vacuum
_nitere (
         Statua* statua,
    PartesColor  color)
{
    i32 k;

    per (k = ZEPHYRUM; statua && k < PARTES_COLORES; k++)
    {
        statua->materiae[color.prima + (s32)k].nitor = AQUAE_NITOR;
    }
}

Statua*
partes_cisternam_struere (
                 Piscina* piscina,
    constans PartisForma* forma)
{
    PartesFaber f;
        Colores c;
        Statua* statua;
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
            partes_corpus(&f, c.uvidum, c.umbra, l, b, imum, -0.16f);
            _pavimentum(&f, &c, l, b);
            frange;
        casus PARS_AQUA:
            partes_planum(&f, c.aqua, c.vadum, l, b, PARTES_AQUAE_LIBRA,
                0.07f);
            frange;
        casus PARS_MURUS:
            _murum(&f, &c, l);
            frange;
        casus PARS_OSTIUM:
            _ostium(&f, &c);
            frange;
        casus PARS_ANGULUS:
            partes_lapis(&f, c.uvidum, 0.0f, PARTES_MURI_IMUM, 0.0f,
                1.1f, 1.1f, 1.1f);
            partes_lapis(&f, c.marmor, 0.0f, 0.1f, 0.0f, 1.04f, 1.4f,
                1.04f);
            partes_lapis(&f, c.marmor, 0.0f, 1.5f, 0.0f, 1.24f, 0.2f,
                1.24f);
            frange;
        casus PARS_COLUMNA:
            _columnam(&f, &c, 1.94f, FALSUM);
            frange;
        casus PARS_STALAGMITAE:
            _columnam(&f, &c, 0.95f, VERUM);
            partes_saxum(&f, c.marmor, -0.55f, -0.05f, 0.55f, 0.2f);
            partes_lapis(&f, c.muscus, 0.2f, 0.3f, 0.33f, 0.26f, 0.3f,
                0.08f);
            frange;
        casus PARS_SUGGESTUS:
            _pilam(&f, &c, l, b, imum, h, 0.0f);
            frange;
        casus PARS_MOLES:
            _pilam(&f, &c, l, b, imum, h, 0.12f);
            frange;
        casus PARS_PONS:
            _pontem(&f, &c, l, b);
            frange;
        casus PARS_RIPA:
            partes_ordines(&f, c.uvidum, c.marmor, l, -1.4f, 0.02f, 0.1f,
                0.44f);
            frange;
        casus PARS_RIPAE_ANGULUS:
            partes_lapis(&f, c.marmor, 0.05f, -1.4f, 0.05f, 0.6f, 1.44f,
                0.6f);
            frange;
        casus PARS_FUNGI:
            partes_fungos_pallidos(&f);
            frange;
        casus PARS_RUDERA:
            per (k = ZEPHYRUM; k < VII; k++)
            {
                partes_lapis(&f, k % III ? c.later : c.marmor,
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
            partes_aram_lapideam(&f, c.later, c.marmor);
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
    statua = partes_finire(&f);
    _nitere(statua, c.aqua);
    _nitere(statua, c.vadum);
    _nitere(statua, c.lacuna);
    redde statua;
}
