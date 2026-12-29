/* partes_faber.c - vide partes_faber.h */

#include "partes_faber.h"
#include <math.h>
#include <string.h>

#define PI  3.14159265f

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

b32
partes_fabrum_parare (
    PartesFaber* f,
        Piscina* piscina,
            i32  semen)
{
    memset(f, ZEPHYRUM, magnitudo(*f));
    f->s = statua_structor_creare(piscina);
    sors_seminare(&f->sors, (i64)semen, VII);
    redde f->s != NIHIL;
}

PartesColor
partes_color (
    PartesFaber* f,
            f32  r,
            f32  g,
            f32  b,
            f32  variatio)
{
    PartesColor c;
            i32 k;

    c.prima = -I;
    per (k = ZEPHYRUM; k < PARTES_COLORES; k++)
    {
        f32 u = 1.0f + variatio * ((f32)k * 2.0f
            / (f32)(PARTES_COLORES - I) - 1.0f);
        s32 m = statua_structor_materia(f->s, r * u, g * u, b * u,
            FALSUM);

        si (k == ZEPHYRUM)
        {
            c.prima = m;
        }
    }
    redde c;
}

s32
partes_lucem (
    PartesFaber* f,
            f32  r,
            f32  g,
            f32  b)
{
    s32 m = statua_structor_materia(f->s, r, g, b, FALSUM);

    si (m >= ZEPHYRUM && f->lucentium < PARTES_LUCENTES_MAXIMAE)
    {
        f->lucentes[f->lucentium] = m;
        f->lucentium++;
    }
    redde m;
}

s32
partes_materia (
    PartesFaber* f,
    PartesColor  color)
{
    redde color.prima + (s32)sors_intra(&f->sors, PARTES_COLORES);
}

f32
partes_tremor (
    PartesFaber* f,
            f32  a)
{
    redde (sors_f32(&f->sors) * 2.0f - 1.0f) * a;
}

vacuum
partes_triangulum (
           PartesFaber* f,
           PartesColor  color,
           PartesColor  summus,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  intus)
{
    f32 ux   = b.x - a.x;
    f32 uy   = b.y - a.y;
    f32 uz   = b.z - a.z;
    f32 vx   = c.x - a.x;
    f32 vy   = c.y - a.y;
    f32 vz   = c.z - a.z;
    f32 nx   = uy * vz - uz * vy;
    f32 ny   = uz * vx - ux * vz;
    f32 n_z  = ux * vy - uy * vx;
    f32 l    = (f32)sqrt((f64)(nx * nx + ny * ny + n_z * n_z));
    b32 sursum;

    si (l < 0.000001f)
    {
        redde;
    }
    ny      = ny < 0.0f ? -ny : ny;
    sursum  = ny / l > 0.72f
        && (a.y + b.y + c.y) / 3.0f > intus.y;
    statua_structor_triangulum(f->s, partes_materia(f, sursum ? summus
        : color), a, b, c, intus, NIHIL);
}

vacuum
partes_tornus (
              PartesFaber* f,
              PartesColor  color,
              PartesColor  summus,
                      f32  x,
                      f32  z,
    constans PartesAnulus* anuli,
                      i32  anulorum,
                      i32  latera,
                      f32  asperitas)
{
    StereometriaVector prior[PARTES_LATERA_MAXIMA];
    StereometriaVector hic[PARTES_LATERA_MAXIMA];
                   f32 initium = sors_f32(&f->sors) * PI;
                   i32 j;
                   i32 k;

    si (latera < III || latera > PARTES_LATERA_MAXIMA)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < anulorum; k++)
    {
        f32 altitudo = k > ZEPHYRUM ? anuli[k].y - anuli[k
            - I].y : 0.0f;

        per (j = ZEPHYRUM; j < latera; j++)
        {
            f32 angulus  = initium + ((f32)j + partes_tremor(f,
                asperitas)) * 2.0f * PI / (f32)latera;
            f32 radius   = anuli[k].radius * (1.0f + partes_tremor(f,
                asperitas));

            hic[j] = _v(x + radius * (f32)cos((f64)angulus),
                anuli[k].y + partes_tremor(f, asperitas * 0.5f
                    * altitudo), z + radius * (f32)sin((f64)angulus));
        }
        per (j = ZEPHYRUM; j < latera && k > ZEPHYRUM; j++)
        {
                           i32 n      = (j + I) % latera;
            StereometriaVector intus  = _v(x, (anuli[k].y
                + anuli[k - I].y) * 0.5f, z);

            /* anulus superior latior infra tegit, angustior supra */
            intus.y += (anuli[k].radius - anuli[k - I].radius) * 0.5f;
            partes_triangulum(f, color, summus, prior[j], prior[n],
                hic[n], intus);
            partes_triangulum(f, color, summus, prior[j], hic[n],
                hic[j],
                intus);
        }
        memcpy(prior, hic, magnitudo(prior));
    }
    si (anulorum > ZEPHYRUM)
    {
        f32 y = anuli[anulorum - I].y;

        per (j = ZEPHYRUM; j < latera; j++)
        {
            partes_triangulum(f, color, summus, prior[j],
                prior[(j + I) % latera], _v(x, y, z), _v(x, y - 1.0f,
                z));
        }
    }
}

/* locus puncti (k, j) plani: ex sorte puncti ipsius, non ex ordine,
 * ut quaeque cella puncta eadem legat */
interior StereometriaVector
_punctum_plani (
    constans Sors* parens,
              i32  k,
              i32  j,
              i32  nx,
              i32  n_z,
              f32  longitudo,
              f32  latitudo,
              f32  y,
              f32  cavum)
{
    Sors s      = sors_derivare(parens, (i64)k * M + (i64)j);
     f32 gx     = longitudo / (f32)nx;
     f32 gz     = latitudo / (f32)n_z;
     f32 a      = sors_f32(&s) - 0.5f;
     f32 b      = sors_f32(&s) - 0.5f;
     f32 h      = sors_f32(&s) * cavum;
     b32 margo  = k == ZEPHYRUM || k == nx || j == ZEPHYRUM || j == n_z;

    /* margo rectus et planus: plana vicina congruunt */
    si (margo)
    {
        a = 0.0f;
        b = 0.0f;
        h = 0.0f;
    }
    redde _v(((f32)k + a * 0.6f) * gx - longitudo * 0.5f, y - h,
        ((f32)j + b * 0.6f) * gz - latitudo * 0.5f);
}

vacuum
partes_planum (
           PartesFaber* f,
           PartesColor  color,
           PartesColor  alter,
                   f32  longitudo,
                   f32  latitudo,
                   f32  y,
                   f32  cavum)
{
    StereometriaVector infra   = _v(0.0f, y - 100.0f, 0.0f);
                  Sors parens  = f->sors;
                   i32 nx      = (i32)(longitudo / 0.7f + 0.5f);
                   i32 n_z     = (i32)(latitudo / 0.7f + 0.5f);
                   i32 j;
                   i32 k;
                   i32 q;

    nx   = nx < I ? I : nx;
    n_z  = n_z < I ? I : n_z;
    per (k = ZEPHYRUM; k < nx; k++)
    {
        per (j = ZEPHYRUM; j < n_z; j++)
        {
            StereometriaVector p[IV];
                   PartesColor c = sors_casu(&f->sors, I, VII) ? alter
                       : color;
                           b32 versa = sors_casu(&f->sors, I, II);

            /* ordine circum cellam */
            per (q = ZEPHYRUM; q < IV; q++)
            {
                p[q] = _punctum_plani(&parens, k + (q == I || q == II
                    ? I : ZEPHYRUM), j + q / II, nx, n_z, longitudo,
                    latitudo, y, cavum);
            }
            partes_triangulum(f, c, c, p[versa ? I : ZEPHYRUM],
                p[versa ? II : I], p[versa ? III : II], infra);
            partes_triangulum(f, color, color, p[versa ? I : ZEPHYRUM],
                p[versa ? III : II], p[versa ? ZEPHYRUM : III], infra);
        }
    }
}

vacuum
partes_lapis (
    PartesFaber* f,
    PartesColor  color,
            f32  x,
            f32  y,
            f32  z,
            f32  lata,
            f32  alta,
            f32  longa)
{
    statua_structor_capsa(f->s, partes_materia(f, color), _v(x, y, z),
        _v(lata, alta, longa));
}

vacuum
partes_saxum (
    PartesFaber* f,
    PartesColor  color,
            f32  x,
            f32  y,
            f32  z,
            f32  radius)
{
    statua_structor_gleba(f->s, partes_materia(f, color), _v(x,
        y + radius * 0.35f, z), _v(radius * (1.0f + partes_tremor(f,
            0.25f)), radius * (0.7f + partes_tremor(f, 0.15f)),
        radius * (1.0f + partes_tremor(f, 0.25f))), 0.3f,
        sors_intra(&f->sors, M));
}

vacuum
partes_candela (
    PartesFaber* f,
    PartesColor  cera,
            s32  flamma,
            f32  x,
            f32  y,
            f32  z,
            f32  altitudo)
{
    partes_lapis(f, cera, x, y, z, 0.12f, altitudo, 0.12f);
    statua_structor_gleba(f->s, flamma, _v(x, y + altitudo + 0.11f, z),
        _v(0.06f, 0.13f, 0.06f), 0.1f, sors_intra(&f->sors, M));
}

vacuum
partes_dolium (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus ANULI[] = {
        { 0.0f, 0.36f }, { 0.22f, 0.43f }, { 0.5f, 0.46f },
        { 0.78f, 0.43f }, { 1.0f, 0.36f }
    };
    PartesColor lignum  = partes_color(f, 150.0f, 98.0f, 56.0f, 0.14f);
    PartesColor operculum = partes_color(f, 176.0f, 124.0f, 76.0f,
        0.08f);
    PartesColor ferrum = partes_color(f, 74.0f, 76.0f, 88.0f, 0.05f);
            i32 k;

    partes_tornus(f, lignum, operculum, 0.0f, 0.0f, ANULI, V, X, 0.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 y = k ? 0.72f : 0.18f;

        statua_structor_tubus(f->s, partes_materia(f, ferrum), _v(0.0f,
            y, 0.0f), 0.465f, _v(0.0f, y + 0.09f, 0.0f), 0.465f, X,
            0.0f, 1.0f, VERUM);
    }
}

vacuum
partes_arca (
    PartesFaber* f)
{
    PartesColor lignum  = partes_color(f, 142.0f, 88.0f, 50.0f, 0.10f);
    PartesColor aurum   = partes_color(f, 222.0f, 178.0f, 82.0f, 0.06f);
            i32 k;

    partes_lapis(f, lignum, 0.0f, 0.0f, 0.0f, 1.2f, 0.5f, 0.76f);
    partes_lapis(f, lignum, 0.0f, 0.52f, 0.0f, 1.24f, 0.16f, 0.8f);
    partes_lapis(f, lignum, 0.0f, 0.68f, 0.0f, 1.24f, 0.1f, 0.56f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = k ? 0.42f : -0.42f;

        partes_lapis(f, aurum, x, -0.01f, 0.0f, 0.12f, 0.7f, 0.84f);
        partes_lapis(f, aurum, x, 0.69f, 0.0f, 0.12f, 0.11f, 0.6f);
    }
    partes_lapis(f, aurum, 0.0f, 0.38f, 0.39f, 0.2f, 0.26f, 0.08f);
}

Statua*
partes_finire (
    PartesFaber* f)
{
    Statua* statua = statua_structor_finire(f->s);
       i32  k;

    per (k = ZEPHYRUM; statua && k < f->lucentium; k++)
    {
        statua->materiae[f->lucentes[k]].emissiva  = VERUM;
        statua->materiae[f->lucentes[k]].nivalis   = FALSUM;
    }
    redde statua;
}
