/* partes_ornatus.c - vide partes_ornatus.h */

#include "partes_ornatus.h"
#include "partes_forma.h"
#include "stereometria.h"
#include <math.h>

#define PI  3.14159265f

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

/* truncus coni ab @a ad @b; radius @rb zephyrum: acumen. Fines aperti:
 * in solo aut in parte altera latent */
interior vacuum
_virga (
           PartesFaber* f,
           PartesColor  color,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  ra,
                   f32  rb,
                   i32  latera)
{
    StereometriaVector d = _v(b.x - a.x, b.y - a.y, b.z - a.z);
    StereometriaVector medium = _v((a.x + b.x) * 0.5f, (a.y + b.y)
        * 0.5f, (a.z + b.z) * 0.5f);
    StereometriaVector u;
    StereometriaVector w;
                   f32 l = (f32)sqrt((f64)(d.x * d.x + d.y * d.y + d.z
                       * d.z));
                   f32 m;
                   i32 k;

    si (l < 0.001f)
    {
        redde;
    }
    d = _v(d.x / l, d.y / l, d.z / l);
    /* u, w: axes transversi; ab axe minime parallelo */
    u = d.y * d.y < 0.8f ? _v(-d.z, 0.0f, d.x) : _v(0.0f, d.z, -d.y);
    m = (f32)sqrt((f64)(u.x * u.x + u.y * u.y + u.z * u.z));
    u = _v(u.x / m, u.y / m, u.z / m);
    w = _v(d.y * u.z - d.z * u.y, d.z * u.x - d.x * u.z, d.x * u.y
        - d.y * u.x);
    per (k = ZEPHYRUM; k < latera; k++)
    {
        StereometriaVector p[IV];
                       i32 j;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            f32 angulus = (f32)(k + (j == I || j == II ? I : ZEPHYRUM))
                * 2.0f * PI / (f32)latera;
                           f32 r = j < II ? ra : rb;
                           f32 c =
                               (f32)cos((f64)angulus) * r;
                           f32 s =
                               (f32)sin((f64)angulus) * r;
            StereometriaVector o = j < II ? a : b;

            p[j] = _v(o.x + u.x * c + w.x * s, o.y + u.y * c + w.y * s,
                o.z + u.z * c + w.z * s);
        }
        partes_triangulum(f, color, color, p[ZEPHYRUM], p[I], p[II],
            medium);
        si (rb > 0.001f)
        {
            partes_triangulum(f, color, color, p[ZEPHYRUM], p[II],
                p[III], medium);
        }
    }
}

vacuum
partes_crystallos (
    PartesFaber* f,
            i32  varietas)
{
    /* claritates diversae: facies lucentes aliter confunderentur */
    hic_manens constans f32 CLARITAS[PARTES_COLORES] = {
        0.62f, 0.76f, 0.88f, 1.0f
    };
            b32 rosea = varietas % II;
    PartesColor lux;
            i32 n = V + sors_intra(&f->sors, III);
            i32 k;

    lux.prima = ZEPHYRUM;
    per (k = ZEPHYRUM; k < PARTES_COLORES; k++)
    {
        f32 c = CLARITAS[k];
        s32 m = partes_lucem(f, (rosea ? 236.0f : 96.0f) * c, (rosea
            ? 128.0f : 206.0f) * c, (rosea ? 214.0f : 244.0f) * c);

        lux.prima = k ? lux.prima : m;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
                       f32 angulus = (f32)k * 2.0f * PI / (f32)n
                           + partes_tremor(f, 0.35f);
                       f32 c = (f32)cos((f64)angulus);
                       f32 s = (f32)sin((f64)angulus);
                       f32 d = k ? 0.26f : 0.0f;
                       f32 h = k ? 0.4f + sors_f32(&f->sors) * 0.4f
                           : 1.15f;
                       f32 r       = k ? 0.1f : 0.17f;
                       f32 casura  = k ? 0.45f : 0.08f;
        StereometriaVector a       = _v(c * d, -0.1f, s * d);
        StereometriaVector b = _v(c * (d + casura * h * 0.8f), h * 0.8f,
            s * (d + casura * h * 0.8f));
        StereometriaVector t = _v(c * (d + casura * h), h, s * (d
            + casura * h));

        _virga(f, lux, a, b, r, r * 1.15f, V);
        _virga(f, lux, b, t, r * 1.15f, 0.0f, V);
    }
}

vacuum
partes_ossa (
    PartesFaber* f)
{
    PartesColor os     = partes_color(f, 214.0f, 204.0f, 180.0f, 0.08f);
    PartesColor umbra  = partes_color(f, 44.0f, 38.0f, 42.0f, 0.02f);
            i32 k;
            i32 j;

    /* spina */
    _virga(f, os, _v(-0.62f, 0.06f, 0.0f), _v(0.42f, 0.1f, 0.0f), 0.05f,
        0.06f, V);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 x = -0.5f + (f32)k * 0.21f;
        f32 r = 0.3f + 0.05f * (f32)(k < III ? k : IV - k);

        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 s = j ? 1.0f : -1.0f;
            f32 h = r + partes_tremor(f, 0.05f);

            /* costa una fracta est */
            _virga(f, os, _v(x, 0.08f, 0.0f), _v(x + 0.03f, h * 0.7f,
                s * r), 0.035f, 0.04f, IV);
            si (k != I || j)
            {
                _virga(f, os, _v(x + 0.03f, h * 0.7f, s * r), _v(x
                    + 0.08f, h * 1.6f, s * r * 0.62f), 0.04f, 0.0f, IV);
            }
        }
    }
    /* calvaria, orbitae ad +z */
    partes_saxum(f, os, 0.68f, 0.02f, 0.12f, 0.2f);
    partes_lapis(f, os, 0.68f, 0.0f, 0.26f, 0.18f, 0.12f, 0.16f);
    partes_lapis(f, umbra, 0.61f, 0.13f, 0.3f, 0.07f, 0.07f, 0.08f);
    partes_lapis(f, umbra, 0.75f, 0.13f, 0.3f, 0.07f, 0.07f, 0.08f);
    _virga(f, os, _v(-0.1f, 0.04f, 0.68f), _v(0.38f, 0.05f, 0.56f),
        0.04f, 0.055f, V);
}

vacuum
partes_filices (
    PartesFaber* f)
{
    PartesColor folium = partes_color(f, 74.0f, 132.0f, 92.0f, 0.16f);
    PartesColor caulis = partes_color(f, 92.0f, 108.0f, 78.0f, 0.10f);
    PartesColor gemma;
            i32 n = VII + sors_intra(&f->sors, III);
            i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
                       f32 angulus = (f32)k * 2.0f * PI / (f32)n
                           + partes_tremor(f, 0.3f);
                       f32 l = 0.5f + sors_f32(&f->sors) * 0.28f;
                       f32 h = 0.42f + sors_f32(&f->sors) * 0.32f;
                       f32 c = (f32)cos((f64)angulus) * l;
                       f32 s = (f32)sin((f64)angulus) * l;
        StereometriaVector a = _v(c * 0.1f, -0.04f, s * 0.1f);
        StereometriaVector b = _v(c * 0.5f, h, s * 0.5f);
        StereometriaVector t = _v(c, h * 0.62f, s);

        _virga(f, folium, a, b, 0.035f, 0.085f, III);
        _virga(f, folium, b, t, 0.085f, 0.0f, III);
    }
    gemma.prima = partes_lucem(f, 246.0f, 214.0f, 128.0f);
    per (k = I; k < PARTES_COLORES; k++)
    {
        (vacuum)partes_lucem(f, 246.0f, 214.0f - (f32)k * 8.0f, 128.0f);
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 angulus  = (f32)k * 2.1f + partes_tremor(f, 0.4f);
        f32 x        = 0.2f * (f32)cos((f64)angulus);
        f32 z        = 0.2f * (f32)sin((f64)angulus);
        f32 h        = 0.7f + sors_f32(&f->sors) * 0.25f;

        _virga(f, caulis, _v(x * 0.3f, -0.04f, z * 0.3f), _v(x, h, z),
            0.02f, 0.02f, III);
        _virga(f, gemma, _v(x, h + 0.05f, z), _v(x, h - 0.06f, z),
            0.055f, 0.0f, V);
        _virga(f, gemma, _v(x, h + 0.05f, z), _v(x, h + 0.13f, z),
            0.055f, 0.0f, V);
    }
}

vacuum
partes_fungos_pallidos (
    PartesFaber* f)
{
    PartesColor stipes  = partes_color(f, 190.0f, 184.0f, 168.0f, 0.05f);
    PartesColor pileus  = partes_color(f, 172.0f, 120.0f, 84.0f, 0.1f);
            i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        PartesAnulus anuli[III];
                 f32 a     = (f32)k * PI / 3.0f + partes_tremor(f, 0.4f);
                 f32 d     = k ? 0.36f + sors_f32(&f->sors) * 0.2f : 0.0f;
                 f32 alta  = k ? 0.22f + sors_f32(&f->sors) * 0.3f
                     : 0.7f;
                 f32 x     = d * (f32)cos((f64)a);
                 f32 z     = d * (f32)sin((f64)a);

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

vacuum
partes_amphoras (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus ANULI[] = {
        { -0.02f, 0.07f }, { 0.22f, 0.2f }, { 0.42f, 0.22f },
        { 0.58f, 0.09f }, { 0.7f, 0.08f }, { 0.74f, 0.12f }
    };
    PartesColor testa  = partes_color(f, 188.0f, 112.0f, 76.0f, 0.09f);
    PartesColor umbra  = partes_color(f, 62.0f, 40.0f, 36.0f, 0.05f);
            i32 k;

    partes_tornus(f, testa, umbra, -0.12f, -0.1f, ANULI, VI, VIII,
        0.02f);
    /* ansae */
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? 1.0f : -1.0f;

        _virga(f, testa, _v(-0.12f + s * 0.19f, 0.46f, -0.1f), _v(-0.12f
            + s * 0.2f, 0.66f, -0.1f), 0.025f, 0.025f, IV);
        _virga(f, testa, _v(-0.12f + s * 0.2f, 0.66f, -0.1f), _v(-0.12f
            + s * 0.08f, 0.68f, -0.1f), 0.025f, 0.025f, IV);
    }
    /* altera iacet, collo aperto */
    _virga(f, testa, _v(0.0f, 0.15f, 0.34f), _v(0.2f, 0.17f, 0.36f),
        0.05f, 0.18f, VIII);
    _virga(f, testa, _v(0.2f, 0.17f, 0.36f), _v(0.42f, 0.17f, 0.38f),
        0.18f, 0.17f, VIII);
    _virga(f, testa, _v(0.42f, 0.17f, 0.38f), _v(0.54f, 0.15f, 0.39f),
        0.17f, 0.08f, VIII);
    _virga(f, umbra, _v(0.54f, 0.15f, 0.39f), _v(0.62f, 0.14f, 0.4f),
        0.08f, 0.1f, VIII);
    partes_lapis(f, testa, -0.42f, -0.01f, 0.3f, 0.16f, 0.05f, 0.1f);
    partes_lapis(f, testa, -0.3f, -0.01f, 0.46f, 0.1f, 0.05f, 0.13f);
}

/* folium planum cum incisura, paulo supra libram aquae */
interior vacuum
_folium_nymphaeae (
    PartesFaber* f,
    PartesColor  color,
            f32  x,
            f32  z,
            f32  radius)
{
                   f32 initium = sors_f32(&f->sors) * 2.0f * PI;
                   f32 y       = PARTES_AQUAE_LIBRA + 0.03f
                       + sors_f32(&f->sors) * 0.015f;
    StereometriaVector infra   = _v(x, y - 1.0f, z);
                   i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 a  = initium + (f32)k * 0.7f;
        f32 b  = a + 0.7f;

        partes_triangulum(f, color, color, _v(x, y - 0.012f, z), _v(x
            + radius * (f32)cos((f64)a), y, z + radius
            * (f32)sin((f64)a)), _v(x + radius * (f32)cos((f64)b), y, z
            + radius * (f32)sin((f64)b)), infra);
    }
}

vacuum
partes_nymphaeas (
    PartesFaber* f,
            i32  varietas)
{
    PartesColor folium  = partes_color(f, 72.0f, 138.0f, 84.0f, 0.14f);
            b32 rosea   = varietas % II;
    PartesColor flos    = partes_color(f, 238.0f, rosea ? 156.0f
        : 230.0f, rosea ? 196.0f : 214.0f, 0.05f);
    PartesColor medium;
            i32 n = III + sors_intra(&f->sors, III);
            f32 x = 0.0f;
            f32 z = 0.0f;
            i32 k;
            i32 j;

    medium.prima = partes_lucem(f, 250.0f, 214.0f, 110.0f);
    per (k = I; k < PARTES_COLORES; k++)
    {
        (vacuum)partes_lucem(f, 250.0f, 214.0f - (f32)k * 6.0f, 110.0f);
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 angulus  = (f32)k * 2.0f * PI / (f32)n + partes_tremor(f,
            0.4f);
        f32 r        = 0.24f + sors_f32(&f->sors) * 0.16f;

        x  = 0.46f * (f32)cos((f64)angulus);
        z  = 0.46f * (f32)sin((f64)angulus);
        _folium_nymphaeae(f, folium, x, z, r);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 alta    = k ? 0.2f : 0.12f;
        f32 latior  = k ? 0.09f : 0.19f;

        per (j = ZEPHYRUM; j < VI; j++)
        {
            f32 a  = ((f32)j + (f32)k * 0.5f) * PI / 3.0f;
            f32 c  = (f32)cos((f64)a);
            f32 s  = (f32)sin((f64)a);

            _virga(f, flos, _v(x + c * 0.03f, PARTES_AQUAE_LIBRA + 0.04f,
                z + s * 0.03f), _v(x + c * latior * 0.7f,
                PARTES_AQUAE_LIBRA + alta * 0.6f, z + s * latior
                * 0.7f), 0.015f, 0.055f, III);
            _virga(f, flos, _v(x + c * latior * 0.7f, PARTES_AQUAE_LIBRA
                + alta * 0.6f, z + s * latior * 0.7f), _v(x + c
                * latior, PARTES_AQUAE_LIBRA + alta, z + s * latior),
                0.055f, 0.0f, III);
        }
    }
    _virga(f, medium, _v(x, PARTES_AQUAE_LIBRA + 0.05f, z), _v(x,
        PARTES_AQUAE_LIBRA + 0.15f, z), 0.045f, 0.0f, V);
}
