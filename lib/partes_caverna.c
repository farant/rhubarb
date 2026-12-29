/* partes_caverna.c - vide partes_caverna.h */

#include "partes_caverna.h"
#include "partes_faber.h"
#include "partes_ornatus.h"
#include <math.h>

#define PI  3.14159265f

nomen structura {
    PartesColor petra;        /* latera */
    PartesColor dorsum;       /* summa saxi */
    PartesColor humus;
    PartesColor humus_alia;
    PartesColor muscus;
    PartesColor lignum;
} Colores;

nomen structura {
    f32 z;
    f32 y;
} Punctum;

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

    c.petra       = partes_color(f, 86.0f, 84.0f, 108.0f, 0.16f);
    c.dorsum      = partes_color(f, 132.0f, 128.0f, 142.0f, 0.10f);
    c.humus       = partes_color(f, 124.0f, 108.0f, 100.0f, 0.06f);
    c.humus_alia  = partes_color(f, 106.0f, 96.0f, 96.0f, 0.06f);
    c.muscus      = partes_color(f, 92.0f, 116.0f, 78.0f, 0.10f);
    c.lignum      = partes_color(f, 142.0f, 100.0f, 64.0f, 0.16f);
    redde c;
}


/* ==================================================
 * Forma producta: linea sectionis secundum x tracta
 * ================================================== */

#define SECTIO_MAXIMA    XIV
#define STATIO           0.5f

/* @sectio: puncta (z, y) ordine continuo; @tremor per punctum fines
 * tractus non tangit: partes vicinae congruunt. @summa: quantum y
 * punctorum quae supra @limen stant variet */
interior vacuum
_trahere (
         PartesFaber* f,
         PartesColor  color,
         PartesColor  summus,
    constans Punctum* sectio,
                 i32  punctorum,
                 f32  longitudo,
                 f32  tremor,
                 f32  limen,
                 f32  summa,
                 f32  intus_z,
                 f32  intus_y,
                 b32  clausa)
{
    StereometriaVector prior[SECTIO_MAXIMA];
    StereometriaVector hic[SECTIO_MAXIMA];
                   i32 stationum  = (i32)(longitudo / STATIO + 0.5f);
                   f32 statio     = longitudo / (f32)stationum;
                   i32 j;
                   i32 k;
                   f32 tumor = 0.0f;

    per (k = ZEPHYRUM; k <= stationum; k++)
    {
        b32 finis  = k == ZEPHYRUM || k == stationum;
        f32 x      = -longitudo * 0.5f + (f32)k * statio;
        f32 crista;

        /* tumor lente variat: moles magnae, non rugae */
        tumor   = tumor * 0.5f + partes_tremor(f, tremor);
        crista  = (sors_f32(&f->sors) * 1.3f - 0.3f) * summa;
        per (j = ZEPHYRUM; j < punctorum; j++)
        {
            f32 z = sectio[j].z;
            f32 y = sectio[j].y;
            f32 u = x;

            si (!finis)
            {
                z += tumor + partes_tremor(f, tremor);
                u += partes_tremor(f, statio * 0.32f);
                y += y > limen ? crista + partes_tremor(f, summa * 0.3f)
                    : partes_tremor(f, tremor * 0.8f);
            }
            hic[j] = _v(u, y, z);
        }
        per (j = ZEPHYRUM; j + I < punctorum && k > ZEPHYRUM; j++)
        {
            StereometriaVector intus = _v(x - statio * 0.5f, intus_y,
                intus_z);

            partes_triangulum(f, color, summus, prior[j], hic[j],
                hic[j + I], intus);
            partes_triangulum(f, color, summus, prior[j], hic[j + I],
                prior[j + I], intus);
        }
        per (j = I; clausa && finis && j + I < punctorum; j++)
        {
            partes_triangulum(f, color, color, hic[ZEPHYRUM], hic[j],
                hic[j + I], _v(0.0f, intus_y, intus_z));
        }
        per (j = ZEPHYRUM; j < punctorum; j++)
        {
            prior[j] = hic[j];
        }
    }
}

interior vacuum
_murum (
             PartesFaber* f,
        constans Colores* c,
    constans PartisForma* forma)
{
    hic_manens constans Punctum SECTIO[] = {
        { 0.56f, -1.0f }, { 0.52f, 0.0f }, { 0.44f, 0.4f },
        { 0.50f, 0.85f }, { 0.40f, 1.25f }, { 0.20f, 1.5f },
        { -0.20f, 1.5f }, { -0.40f, 1.25f }, { -0.50f, 0.85f },
        { -0.44f, 0.4f }, { -0.52f, 0.0f }, { -0.56f, -1.0f }
    };
    f32 l = (f32)forma->longitudo * PARTES_QUARTA;
    i32 k;

    _trahere(f, c->petra, c->dorsum, SECTIO, XII, l, 0.07f, 1.1f,
        0.42f, 0.0f, 0.4f, VERUM);
    /* saxa ad pedem, utrimque */
    per (k = ZEPHYRUM; k < forma->longitudo / IV; k++)
    {
        f32 z = sors_casu(&f->sors, I, II) ? 0.55f : -0.55f;
        f32 r = 0.12f + sors_f32(&f->sors) * 0.16f;

        si (sors_casu(&f->sors, II, III))
        {
            partes_saxum(f, sors_casu(&f->sors, I, III) ? c->muscus
                : c->petra, partes_tremor(f, l * 0.5f - 0.3f), -0.04f,
                z, r);
        }
    }
}

interior vacuum
_ostium (
         PartesFaber* f,
    constans Colores* c)
{
    hic_manens constans PartesAnulus POSTIS[] = {
        { -1.0f, 0.62f }, { 0.0f, 0.58f }, { 0.6f, 0.47f },
        { 1.2f, 0.50f }, { 1.75f, 0.38f }, { 2.05f, 0.16f }
    };
    i32 k;

    /* saxa duo erecta: ostium a longe videtur, nihil supra pendet */
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = k ? 1.95f : -1.95f;

        partes_tornus(f, c->petra, c->dorsum, x, 0.0f, POSTIS, VI, VII,
            0.12f);
        partes_saxum(f, c->muscus, x * 0.92f, -0.05f, k ? 0.6f : -0.6f,
            0.2f);
        partes_saxum(f, c->petra, x, -0.05f, 0.65f, 0.17f);
    }
}

interior vacuum
_angulum (
         PartesFaber* f,
    constans Colores* c)
{
    hic_manens constans PartesAnulus ANULI[] = {
        { -1.0f, 0.78f }, { 0.0f, 0.74f }, { 0.5f, 0.64f },
        { 1.1f, 0.66f }, { 1.6f, 0.46f }, { 1.85f, 0.2f }
    };

    partes_tornus(f, c->petra, c->dorsum, 0.0f, 0.0f, ANULI, VI, VIII,
        0.10f);
}

interior vacuum
_columnam (
         PartesFaber* f,
    constans Colores* c)
{
    hic_manens constans PartesAnulus ANULI[] = {
        { -0.1f, 0.86f }, { 0.18f, 0.66f }, { 0.55f, 0.47f },
        { 1.05f, 0.38f }, { 1.6f, 0.42f }, { 2.1f, 0.56f },
        { 2.35f, 0.5f }
    };
    i32 k;

    partes_tornus(f, c->petra, c->dorsum, 0.0f, 0.0f, ANULI, VII, IX,
        0.09f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 a = (f32)k * 1.257f + partes_tremor(f, 0.4f);

        partes_saxum(f, k % II ? c->petra : c->muscus,
            0.78f * (f32)cos((f64)a), -0.05f, 0.78f * (f32)sin((f64)a),
            0.1f + sors_f32(&f->sors) * 0.12f);
    }
}

interior vacuum
_stalagmitas (
         PartesFaber* f,
    constans Colores* c)
{
    i32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        PartesAnulus anuli[V];
                 f32 alta = k == ZEPHYRUM ? 1.55f + partes_tremor(f,
                     0.15f) : 0.4f + sors_f32(&f->sors) * 0.65f;
                 f32 r = 0.13f + alta * 0.15f;
                 f32 a = (f32)k * 1.571f + partes_tremor(f, 0.5f);
                 f32 d = k == ZEPHYRUM ? 0.0f : 0.5f
                     + sors_f32(&f->sors) * 0.14f;

        anuli[ZEPHYRUM].y       = -0.05f;
        anuli[ZEPHYRUM].radius  = r * 1.3f;
        anuli[I].y              = alta * 0.12f;
        anuli[I].radius         = r;
        anuli[II].y             = alta * 0.45f;
        anuli[II].radius        = r * 0.62f;
        anuli[III].y            = alta * 0.8f;
        anuli[III].radius       = r * 0.27f;
        anuli[IV].y             = alta;
        anuli[IV].radius        = 0.02f;
        partes_tornus(f, k % II ? c->petra : c->dorsum, c->dorsum,
            d * (f32)cos((f64)a), d * (f32)sin((f64)a), anuli, V, VI,
            0.1f);
    }
}


/* ==================================================
 * Suggestus: ora summa plana, latera aspera
 * ================================================== */

#define ORA_MAXIMA    176
#define SUGGESTI_ANULI V

/* puncta orae circum rectangulum, angulis sectis */
interior i32
_oram (
    f32  a,
    f32  b,
    f32* x,
    f32* z)
{
    f32 sectio  = 0.35f;
    i32 na      = (i32)((a * 2.0f - sectio * 2.0f) / 0.6f + 0.5f);
    i32 nb      = (i32)((b * 2.0f - sectio * 2.0f) / 0.6f + 0.5f);
    i32 n       = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k <= na && n < ORA_MAXIMA; k++, n++)
    {
        x[n] = -a + sectio + (f32)k * (a - sectio) * 2.0f / (f32)na;
        z[n] = -b;
    }
    per (k = ZEPHYRUM; k <= nb && n < ORA_MAXIMA; k++, n++)
    {
        x[n] = a;
        z[n] = -b + sectio + (f32)k * (b - sectio) * 2.0f / (f32)nb;
    }
    per (k = ZEPHYRUM; k <= na && n < ORA_MAXIMA; k++, n++)
    {
        x[n] = a - sectio - (f32)k * (a - sectio) * 2.0f / (f32)na;
        z[n] = b;
    }
    per (k = ZEPHYRUM; k <= nb && n < ORA_MAXIMA; k++, n++)
    {
        x[n] = -a;
        z[n] = b - sectio - (f32)k * (b - sectio) * 2.0f / (f32)nb;
    }
    redde n;
}

/* SUGGESTUS et MOLES. @planus: in summo statur; aliter summum asperum
 * est et altitudinem datam superare potest */
interior vacuum
_suggestum (
             PartesFaber* f,
        constans Colores* c,
    constans PartisForma* forma,
                     b32  planus)
{
    /* pars altitudinis, quantum extra oram emineat */
    hic_manens constans f32 ANULI[SUGGESTI_ANULI][II] = {
        { 0.0f, 0.10f }, { 0.3f, -0.02f }, { 0.62f, 0.03f },
        { 0.9f, 0.02f }, { 1.0f, -0.05f }
    };
    StereometriaVector p[SUGGESTI_ANULI + I][ORA_MAXIMA];
                   f32 x[ORA_MAXIMA];
                   f32 z[ORA_MAXIMA];
                   f32 a = (f32)forma->longitudo * PARTES_QUARTA * 0.5f;
                   f32 b = (f32)forma->latitudo * PARTES_QUARTA * 0.5f;
                   f32 imum = (f32)forma->imum * PARTES_QUARTA - 0.1f;
                   f32 h = (f32)forma->summum * PARTES_QUARTA;
                   f32 ora = -0.4f;
                   i32 n = _oram(a, b, x, z);
                   i32 j;
                   i32 k;

    per (k = ZEPHYRUM; k <= SUGGESTI_ANULI; k++)
    {
        per (j = ZEPHYRUM; j < n; j++)
        {
            b32 summus  = k + I >= SUGGESTI_ANULI;
            f32 extra   = k == SUGGESTI_ANULI ? ora : ANULI[k][I];
            f32 t       = summus ? 0.03f : 0.07f;
            f32 u       = k == SUGGESTI_ANULI ? 1.0f
                : ANULI[k][ZEPHYRUM];
            f32 y       = imum + (h - imum) * u;

            si (k == SUGGESTI_ANULI && !planus)
            {
                y -= 0.12f;      /* medium asperum hic incipit */
            }
            alioquin si (k > ZEPHYRUM && !(summus && planus))
            {
                y += partes_tremor(f, 0.07f);

                /* suggestus humilis: latus super summum ne emineat */
                si (planus && y > h - 0.02f)
                {
                    y = h - 0.02f;
                }
            }
            p[k][j] = _v(x[j] * (1.0f + extra / a) + partes_tremor(f,
                t), y, z[j] * (1.0f + extra / b) + partes_tremor(f, t));
        }
    }
    per (k = I; k <= SUGGESTI_ANULI; k++)
    {
        /* ora clara: ubi stari possit, a longe legitur */
        PartesColor color = k == SUGGESTI_ANULI ? c->dorsum : c->petra;

        per (j = ZEPHYRUM; j < n; j++)
        {
                           i32 q      = (j + I) % n;
            StereometriaVector intus  = _v(x[j] * 0.3f, (imum + h)
                * 0.5f, z[j] * 0.3f);

            partes_triangulum(f, color, c->dorsum, p[k - I][j],
                p[k - I][q], p[k][q], intus);
            partes_triangulum(f, color, c->dorsum, p[k - I][j], p[k][q],
                p[k][j], intus);
        }
    }
    /* medium summi: planum sub ora paulo latens */
    si (planus)
    {
        partes_planum(f, c->humus, c->muscus, a * 2.0f - 0.6f,
            b * 2.0f - 0.6f, h - 0.012f, 0.03f);
        redde;
    }
    partes_planum(f, c->dorsum, c->petra, a * 2.0f - 0.6f, b * 2.0f
        - 0.6f, h - 0.14f, -0.5f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        partes_saxum(f, k ? c->petra : c->muscus, partes_tremor(f, a
            * 0.6f), h - 0.1f, partes_tremor(f, b * 0.6f), 0.18f
            + sors_f32(&f->sors) * 0.16f);
    }
}

/* lamina soli: summum tectum, latera rupes usque ad imum. Margo summus
 * rectus est, ut laminae vicinae sine rima iungantur */
interior vacuum
_solum (
             PartesFaber* f,
        constans Colores* c,
    constans PartisForma* forma)
{
    f32 l     = (f32)forma->longitudo * PARTES_QUARTA;
    f32 b     = (f32)forma->latitudo * PARTES_QUARTA;
    f32 imum  = (f32)forma->imum * PARTES_QUARTA;
    i32 k;
    i32 latus;

    partes_planum(f, c->humus, c->humus_alia, l, b, 0.0f, 0.07f);
    per (k = ZEPHYRUM; k < (i32)(l * b / 6.0f); k++)
    {
        partes_saxum(f, c->dorsum, partes_tremor(f, l * 0.45f), -0.05f,
            partes_tremor(f, b * 0.45f), 0.05f + sors_f32(&f->sors)
            * 0.05f);
    }
    per (latus = ZEPHYRUM; latus < IV; latus++)
    {
                       b32 secundum_x  = latus < II;
                       f32 signum      = latus % II ? 1.0f : -1.0f;
                       f32 longa       = secundum_x ? l : b;
                       f32 trans       = (secundum_x ? b : l) * 0.5f;
                       i32 n           = (i32)(longa / 0.6f + 0.5f);
        StereometriaVector prior[III];
        StereometriaVector hic[III];
                       i32 j;

        per (k = ZEPHYRUM; k <= n; k++)
        {
            b32 finis = k == ZEPHYRUM || k == n;

            per (j = ZEPHYRUM; j < III; j++)
            {
                f32 u = -longa * 0.5f + longa * (f32)k / (f32)n;
                f32 w = trans;
                f32 y = imum * (f32)j * 0.5f;

                si (!finis && j > ZEPHYRUM)
                {
                    u += partes_tremor(f, 0.15f);
                    w -= sors_f32(&f->sors) * 0.3f;
                    y += partes_tremor(f, 0.12f);
                }
                hic[j] = secundum_x ? _v(u, y, w * signum)
                    : _v(w * signum, y, u);
            }
            per (j = I; j < III && k > ZEPHYRUM; j++)
            {
                StereometriaVector intus = _v(secundum_x ? hic[j].x
                    : 0.0f, imum * 0.5f, secundum_x ? 0.0f : hic[j].z);

                partes_triangulum(f, c->petra, c->petra, prior[j - I],
                    hic[j - I], hic[j], intus);
                partes_triangulum(f, c->petra, c->petra, prior[j - I],
                    hic[j], prior[j], intus);
            }
            per (j = ZEPHYRUM; j < III; j++)
            {
                prior[j] = hic[j];
            }
        }
    }
}


/* ==================================================
 * Pons, ripa
 * ================================================== */

/* funis pendens inter duo puncta, @flexus in medio */
interior vacuum
_funem (
    PartesFaber* f,
    PartesColor  color,
            f32  longitudo,
            f32  z,
            f32  y,
            f32  flexus)
{
    i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 u = (f32)k / 8.0f;
        f32 w = (f32)(k + I) / 8.0f;

        statua_structor_tubus(f->s, partes_materia(f, color),
            _v((u - 0.5f) * longitudo, y - flexus * 4.0f * u
                * (1.0f - u), z), 0.035f, _v((w - 0.5f) * longitudo,
            y - flexus * 4.0f * w * (1.0f - w), z), 0.035f, V, 0.0f,
            1.0f, FALSUM);
    }
}

interior vacuum
_pontem (
             PartesFaber* f,
        constans Colores* c,
    constans PartisForma* forma)
{
    PartesColor funis  = partes_color(f, 190.0f, 164.0f, 116.0f, 0.1f);
            f32 l      = (f32)forma->longitudo * PARTES_QUARTA;
            f32 b      = (f32)forma->latitudo * PARTES_QUARTA;
            i32 n      = (i32)(l / 0.4f + 0.5f);
            i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        partes_lapis(f, c->lignum, ((f32)k + 0.5f) * l / (f32)n
            - l * 0.5f, -0.11f, partes_tremor(f, 0.06f), l / (f32)n
            - 0.06f, 0.1f + partes_tremor(f, 0.012f), b - 0.1f
            + partes_tremor(f, 0.1f));
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 z = k ? b * 0.39f : -b * 0.39f;

        partes_lapis(f, c->lignum, 0.0f, -0.24f, z, l + 0.3f, 0.13f,
            0.14f);
        partes_lapis(f, c->lignum, -l * 0.5f - 0.1f, -0.3f, z * 1.25f,
            0.18f, 1.05f, 0.18f);
        partes_lapis(f, c->lignum, l * 0.5f + 0.1f, -0.3f, z * 1.25f,
            0.18f, 1.05f, 0.18f);
        _funem(f, funis, l + 0.2f, z * 1.25f, 0.68f, 0.05f * l);
    }
}

interior vacuum
_ripam (
             PartesFaber* f,
        constans Colores* c,
    constans PartisForma* forma)
{
    hic_manens constans Punctum SECTIO[] = {
        { -0.25f, 0.0f }, { 0.02f, 0.015f }, { 0.2f, -0.1f },
        { 0.16f, -0.45f }, { 0.3f, -0.8f }, { 0.38f, -1.4f }
    };
    f32 l = (f32)forma->longitudo * PARTES_QUARTA;
    i32 k;

    _trahere(f, c->petra, c->dorsum, SECTIO, VI, l, 0.06f, 100.0f, 0.0f,
        -0.4f, -1.4f, FALSUM);
    per (k = ZEPHYRUM; k < forma->longitudo / IV; k++)
    {
        partes_saxum(f, sors_casu(&f->sors, I, IV) ? c->muscus
            : c->petra, partes_tremor(f, l * 0.5f - 0.3f),
            sors_casu(&f->sors, I, II) ? -0.1f : -0.5f, 0.2f
            + sors_f32(&f->sors) * 0.2f, 0.1f + sors_f32(&f->sors)
            * 0.14f);
    }
}


/* ==================================================
 * Res
 * ================================================== */

interior vacuum
_fungum (
    PartesFaber* f,
    PartesColor  stipes,
    PartesColor  pileus,
            s32  lux,
            f32  x,
            f32  z,
            f32  alta)
{
    PartesAnulus anuli[IV];
             f32 r = alta * 0.42f;
             i32 k;

    anuli[ZEPHYRUM].y       = -0.03f;
    anuli[ZEPHYRUM].radius  = alta * 0.13f;
    anuli[I].y              = alta * 0.62f;
    anuli[I].radius         = alta * 0.085f;
    partes_tornus(f, stipes, stipes, x, z, anuli, II, VI, 0.06f);

    anuli[ZEPHYRUM].y       = alta * 0.6f;
    anuli[ZEPHYRUM].radius  = r;
    anuli[I].y              = alta * 0.76f;
    anuli[I].radius         = r * 0.88f;
    anuli[II].y             = alta * 0.93f;
    anuli[II].radius        = r * 0.5f;
    anuli[III].y            = alta;
    anuli[III].radius       = r * 0.12f;
    partes_tornus(f, pileus, pileus, x, z, anuli, IV, VIII, 0.04f);
    /* lamellae lucentes sub pileo, et guttae supra */
    statua_structor_tubus(f->s, lux, _v(x, alta * 0.6f, z), r * 0.98f,
        _v(x, alta * 0.55f, z), r * 0.3f, VIII, 0.0f, 1.0f, VERUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 a = (f32)k * PI * 0.5f + partes_tremor(f, 0.5f);

        statua_structor_gleba(f->s, lux, _v(x + r * 0.62f
            * (f32)cos((f64)a), alta * 0.87f, z + r * 0.62f
            * (f32)sin((f64)a)), _v(alta * 0.055f, alta * 0.035f,
            alta * 0.055f), 0.1f, k + I);
    }
}

interior vacuum
_fungos (
             PartesFaber* f,
    constans PartisForma* forma)
{
    PartesColor stipes = partes_color(f, 196.0f, 190.0f, 176.0f, 0.06f);
    PartesColor pileus = forma->varietas % II ? partes_color(f, 128.0f,
        74.0f, 150.0f, 0.08f) : partes_color(f, 42.0f, 122.0f, 132.0f,
        0.08f);
            s32 lux  = partes_lucem(f, 126.0f, 240.0f, 214.0f);
            i32 n    = III + sors_intra(&f->sors, III);
            i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 a = (f32)k * 2.0f * PI / (f32)n + partes_tremor(f, 0.3f);
        f32 d = k ? 0.42f + sors_f32(&f->sors) * 0.2f : 0.1f;

        _fungum(f, stipes, pileus, lux, d * (f32)cos((f64)a),
            d * (f32)sin((f64)a), k ? 0.28f + sors_f32(&f->sors) * 0.4f
            : 0.95f + sors_f32(&f->sors) * 0.3f);
    }
}

interior vacuum
_rudera (
         PartesFaber* f,
    constans Colores* c)
{
    i32 k;

    per (k = ZEPHYRUM; k < IX; k++)
    {
        f32 a = sors_f32(&f->sors) * 2.0f * PI;
        f32 d = (f32)k * 0.09f;

        partes_saxum(f, k % IV == III ? c->dorsum : c->petra,
            d * (f32)cos((f64)a), -0.05f, d * (f32)sin((f64)a),
            0.36f - (f32)k * 0.03f);
    }
}

interior vacuum
_aram (
         PartesFaber* f,
    constans Colores* c)
{
    hic_manens constans PartesAnulus GRADUS[] = {
        { -0.05f, 1.42f }, { 0.18f, 1.36f }, { 0.2f, 1.3f }
    };
    hic_manens constans PartesAnulus SAXUM[] = {
        { 0.15f, 0.72f }, { 0.5f, 0.6f }, { 0.85f, 0.62f },
        { 0.95f, 0.54f }
    };
    PartesColor crux  = partes_color(f, 206.0f, 200.0f, 184.0f, 0.05f);
    PartesColor cera  = partes_color(f, 232.0f, 222.0f, 196.0f, 0.04f);
            s32 lux   = partes_lucem(f, 255.0f, 206.0f, 120.0f);
            i32 k;

    partes_tornus(f, c->petra, c->dorsum, 0.0f, 0.0f, GRADUS, III, XII,
        0.03f);
    partes_tornus(f, c->petra, c->dorsum, 0.0f, 0.0f, SAXUM, IV, IX,
        0.06f);
    /* crux lapidea, frons +z */
    partes_lapis(f, crux, 0.0f, 0.9f, 0.0f, 0.18f, 1.25f, 0.16f);
    partes_lapis(f, crux, 0.0f, 1.62f, 0.0f, 0.78f, 0.18f, 0.16f);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 a = 0.35f + (f32)k * 0.41f;

        partes_candela(f, cera, lux, 1.02f * (f32)cos((f64)a), 0.18f,
            1.02f * (f32)sin((f64)a), 0.16f + sors_f32(&f->sors)
            * 0.22f);
    }
    partes_candela(f, cera, lux, -0.36f, 0.93f, 0.2f, 0.2f);
    partes_candela(f, cera, lux, 0.36f, 0.93f, 0.2f, 0.28f);
}

interior vacuum
_aquam (
             PartesFaber* f,
    constans PartisForma* forma)
{
    PartesColor alta  = partes_color(f, 34.0f, 104.0f, 122.0f, 0.10f);
    PartesColor vada  = partes_color(f, 52.0f, 140.0f, 150.0f, 0.06f);
            s32 lux   = partes_lucem(f, 150.0f, 226.0f, 224.0f);
            f32 l     = (f32)forma->longitudo * PARTES_QUARTA;
            f32 b     = (f32)forma->latitudo * PARTES_QUARTA;
            i32 k;

    partes_planum(f, alta, vada, l, b, PARTES_AQUAE_LIBRA, 0.06f);
    per (k = ZEPHYRUM; k < (i32)(l * b * 0.3f); k++)
    {
        statua_structor_capsa(f->s, lux, _v(partes_tremor(f, l * 0.36f),
            PARTES_AQUAE_LIBRA - 0.02f, partes_tremor(f, b * 0.42f)),
            _v(0.25f + sors_f32(&f->sors) * 0.45f, 0.03f, 0.04f));
    }
}

Statua*
partes_cavernam_struere (
                 Piscina* piscina,
    constans PartisForma* forma)
{
    PartesFaber f;
        Colores c;

    si (!partes_fabrum_parare(&f, piscina, forma->varietas * XXXI
        + (i32)forma->genus))
    {
        redde NIHIL;
    }
    c = _colores(&f);
    commutatio (forma->genus)
    {
        casus PARS_SOLUM:
            _solum(&f, &c, forma);
            frange;
        casus PARS_AQUA:
            _aquam(&f, forma);
            frange;
        casus PARS_MURUS:
            _murum(&f, &c, forma);
            frange;
        casus PARS_OSTIUM:
            _ostium(&f, &c);
            frange;
        casus PARS_ANGULUS:
            _angulum(&f, &c);
            frange;
        casus PARS_COLUMNA:
            _columnam(&f, &c);
            frange;
        casus PARS_STALAGMITAE:
            _stalagmitas(&f, &c);
            frange;
        casus PARS_SUGGESTUS:
            _suggestum(&f, &c, forma, VERUM);
            frange;
        casus PARS_MOLES:
            _suggestum(&f, &c, forma, FALSUM);
            frange;
        casus PARS_PONS:
            _pontem(&f, &c, forma);
            frange;
        casus PARS_RIPA:
            _ripam(&f, &c, forma);
            frange;
        casus PARS_RIPAE_ANGULUS:
            partes_saxum(&f, c.petra, 0.05f, -0.25f, 0.05f, 0.42f);
            partes_saxum(&f, c.petra, -0.2f, -0.7f, 0.2f, 0.5f);
            partes_saxum(&f, c.muscus, 0.3f, -0.12f, -0.12f, 0.18f);
            frange;
        casus PARS_FUNGI:
            _fungos(&f, forma);
            frange;
        casus PARS_RUDERA:
            _rudera(&f, &c);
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
