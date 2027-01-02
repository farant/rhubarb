/* conclave_supellex.c - vide conclave_supellex.h */

#include "conclave_supellex.h"
#include "conclave_tinctae.h"
#include <math.h>

#define PI                3.1415927f
#define FOCI_ALTITUDO     0.34f
#define FOCULI_ALTITUDO   0.5f

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)CONCLAVE_UNITAS;
}

interior vacuum
_crura (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta,
                       f32  r)
{
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 t = (k & I ? 1.0f : -1.0f) * (semi - r);
        f32 d = (k & II ? 1.0f : -1.0f) * (prof - r);

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - r, t + r, 0.0f, alta,
            d - r, d + r);
    }
}

/* vas rotundum: venter et collum */
interior vacuum
_vas (
    constans ConclaveForma* f,
                       s32  color,
                       f32  t,
                       f32  y,
                       f32  d,
                       f32  r,
                       f32  alta)
{
    conclave_tubus(f, color, t, y, d, r * 0.62f, t, y + alta * 0.45f, d,
        r, X, FALSUM);
    conclave_tubus(f, color, t, y + alta * 0.45f, d, r, t, y + alta
        * 0.8f, d, r * 0.5f, X, FALSUM);
    conclave_tubus(f, color, t, y + alta * 0.8f, d, r * 0.5f, t, y
        + alta, d, r * 0.62f, X, FALSUM);
}

/* catinus: patet sursum */
interior vacuum
_catinus (
    constans ConclaveForma* f,
                       s32  color,
                       s32  plenus,
                       f32  t,
                       f32  y,
                       f32  d,
                       f32  r)
{
    conclave_tubus(f, color, t, y, d, r * 0.5f, t, y + r * 0.6f, d, r,
        XII, FALSUM);
    conclave_discus(f, plenus, t, y + r * 0.42f, d, r * 0.86f, r
        * 0.86f, 0.0f, ZEPHYRUM);
}

interior vacuum
_libri (
    constans ConclaveForma* f,
                       f32  a,
                       f32  b,
                       f32  y,
                       f32  prof,
                       i32  index)
{
    f32 t = a;
    i32 k;

    per (k = ZEPHYRUM; t < b - 0.09f; k++)
    {
        f32 w = 0.05f + 0.045f * conclave_fors(f, index + k * III);
        f32 h = 0.2f + 0.09f * conclave_fors(f, index + k * III + I);
        f32 q = conclave_fors(f, index + k * III + II);
        s32 c = q < 0.3f ? TINCTA_LANA : q < 0.5f ? TINCTA_LANA + II : q
            < 0.75f ? TINCTA_CORTEX : TINCTA_SACCUS;

        si (q > 0.94f)
        {
            t += w * 2.0f;
            perge;
        }
        conclave_capsa(f, c, t, t + w, y, y + h, -prof + 0.03f, prof
            - 0.04f);
        t += w + 0.006f;
    }
}

interior vacuum
_focus (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  tectum)
{
    s32 k;

    conclave_capsa(f, TINCTA_LAPIS, -semi, semi, 0.0f, FOCI_ALTITUDO
        - 0.07f, -prof, prof);
    conclave_capsa(f, TINCTA_LAPIS_CLARUS, -semi - 0.04f, semi + 0.04f,
        FOCI_ALTITUDO - 0.07f, FOCI_ALTITUDO, -prof, prof + 0.05f);
    conclave_capsa(f, TINCTA_FULIGO, -semi + 0.18f, semi - 0.18f,
        FOCI_ALTITUDO, 1.75f, -prof, -prof + 0.06f);
    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * (semi - 0.12f);

        conclave_capsa(f, TINCTA_LAPIS, t - 0.12f, t + 0.12f,
            FOCI_ALTITUDO, 1.5f, -prof, prof - 0.2f);
        conclave_capsa(f, TINCTA_LAPIS_CLARUS, t - 0.14f, t + 0.14f,
            1.5f, 1.62f, -prof, prof - 0.1f);
    }
    /* trabs, vasa super eam, tegimen fumi */
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi - 0.06f, semi + 0.06f,
        1.62f, 1.8f, -prof, prof - 0.04f);
    conclave_truncus(f, TINCTA_CALX, -semi + 0.02f, semi - 0.02f, 1.8f,
        2.7f, -prof, prof - 0.24f, 0.3f);
    conclave_capsa(f, TINCTA_CALX, -semi + 0.32f, semi - 0.32f, 1.8f,
        tectum, -prof - 0.05f, -prof + 0.45f);
    conclave_capsa(f, TINCTA_ATRUM, -semi + 0.32f, semi - 0.32f, tectum,
        tectum + 0.03f, -prof - 0.05f, -prof + 0.45f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 t = -semi + 0.2f + (2.0f * semi - 0.4f) * (f32)k / 3.0f;

        _vas(f, k & I ? TINCTA_AES_RUBRUM : TINCTA_FICTILE, t, 1.8f,
            prof - 0.14f, 0.075f, 0.14f + 0.1f * conclave_fors(f, 70u
            + (i32)k));
    }
    /* ligna ardentia, olla e catena */
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 a = -0.34f + 0.12f * (f32)k;

        conclave_tubus(f, TINCTA_CORTEX, a, FOCI_ALTITUDO + 0.06f, -0.2f
            + 0.14f * (f32)k, 0.06f, a + 0.56f, FOCI_ALTITUDO + 0.1f,
            0.04f - 0.1f * (f32)k, 0.055f, VII, VERUM);
    }
    conclave_tubus(f, TINCTA_FERRUM, 0.0f, 0.98f, -0.05f, 0.014f, 0.0f,
        1.62f, -0.05f, 0.014f, V, FALSUM);
    conclave_tubus(f, TINCTA_FERRUM, 0.0f, 0.68f, -0.05f, 0.13f, 0.0f,
        0.82f, -0.05f, 0.2f, XII, VERUM);
    conclave_tubus(f, TINCTA_FERRUM, 0.0f, 0.82f, -0.05f, 0.2f, 0.0f,
        0.98f, -0.05f, 0.16f, XII, FALSUM);
}

interior vacuum
_foculus (
    constans ConclaveForma* f)
{
    s32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 a = PI * 2.0f * (f32)k / 3.0f;

        conclave_tubus(f, TINCTA_FERRUM, 0.24f * (f32)cos((f64)a), 0.0f,
            0.24f * (f32)sin((f64)a), 0.022f, 0.16f * (f32)cos((f64)a),
            FOCULI_ALTITUDO - 0.12f, 0.16f * (f32)sin((f64)a), 0.022f,
            V, FALSUM);
    }
    conclave_tubus(f, TINCTA_AES_RUBRUM, 0.0f, FOCULI_ALTITUDO - 0.14f,
        0.0f, 0.16f, 0.0f, FOCULI_ALTITUDO + 0.02f, 0.0f, 0.3f, XIV,
        VERUM);
    conclave_discus(f, TINCTA_CINIS, 0.0f, FOCULI_ALTITUDO + 0.024f,
        0.0f, 0.26f, 0.26f, 0.0f, ZEPHYRUM);
}

vacuum
conclave_focum_accendere (
    constans ConclaveForma* f,
      constans ConclaveRes* r)
{
    b32 foculus  = r->genus == CONCLAVE_FOCULUS;
    f32 y        = foculus ? FOCULI_ALTITUDO + 0.02f
        : r->genus == CONCLAVE_FORNAX ? _f(r->altitudo) : FOCI_ALTITUDO;
    f32 lata     = foculus ? 0.18f : 0.34f;
    s32 k;

    per (k = ZEPHYRUM; k < XII; k++)
    {
        f32 t = lata * (2.0f * conclave_fors(f, 300u + (i32)k) - 1.0f);
        f32 d = (foculus ? lata : 0.2f) * (2.0f * conclave_fors(f, 330u
            + (i32)k) - 1.0f);

        conclave_gleba(f, TINCTA_FLAMMA + II, t, y + 0.03f, d, 0.06f,
            0.04f, 0.06f, 0.5f, f->semen + (i32)k);
    }
    per (k = ZEPHYRUM; k < (foculus ? II : V); k++)
    {
        f32 t = lata * (foculus ? (f32)k - 0.5f : (f32)k * 0.4f - 0.8f);
        f32 h = (foculus ? 0.14f : 0.26f) + 0.16f * conclave_fors(f,
            360u + (i32)k);

        conclave_tubus(f, TINCTA_FLAMMA + (k & I), t, y + 0.03f, 0.0f
            - 0.08f * (f32)(k & I), 0.075f, t + 0.03f, y + h, -0.04f,
            0.0f, VI, FALSUM);
    }
}

interior vacuum
_mensa_cenae (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    _crura(f, semi - 0.1f, prof - 0.05f, alta - 0.06f, 0.05f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 a = -prof + 2.0f * prof * (f32)k / 3.0f;

        conclave_capsa(f, k & I ? TINCTA_LIGNUM : TINCTA_SECTUM, -semi,
            semi, alta - 0.06f, alta, a + 0.004f, a + prof * 0.6667f
            - 0.004f);
    }
    conclave_capsa(f, TINCTA_LINUM, -0.16f, 0.2f, alta, alta + 0.008f,
        -prof - 0.004f, prof + 0.004f);
    conclave_capsa(f, TINCTA_LINUM, -0.16f, 0.2f, alta - 0.2f, alta
        + 0.008f, prof, prof + 0.012f);
    /* cena: panis, caseus, urceus, catini */
    conclave_gleba(f, TINCTA_PANIS, -0.44f, alta + 0.07f, 0.12f, 0.17f,
        0.09f, 0.13f, 0.12f, f->semen);
    conclave_tubus(f, TINCTA_CERA, -0.1f, alta + 0.008f, -0.18f, 0.12f,
        -0.1f, alta + 0.1f, -0.18f, 0.12f, XII, VERUM);
    _vas(f, TINCTA_FICTILE, 0.1f, alta, 0.02f, 0.1f, 0.27f);
    _catinus(f, TINCTA_FICTILE, TINCTA_PANIS + II, -0.46f, alta, -0.24f,
        0.11f);
    _catinus(f, TINCTA_FICTILE, TINCTA_PANIS + II, 0.5f, alta, 0.24f,
        0.11f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        conclave_gleba(f, k & I ? TINCTA_LANA : TINCTA_CERA, 0.58f
            + 0.08f * (f32)(k & I), alta + 0.045f, -0.24f + 0.07f
            * (f32)k, 0.045f, 0.045f, 0.045f, 0.0f, (i32)k);
    }
}

interior vacuum
_armarium (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, 0.08f, alta
        - 0.08f, -prof, prof - 0.03f);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, 0.0f, 0.1f,
        -prof, prof);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi - 0.05f, semi + 0.05f,
        alta - 0.08f, alta, -prof, prof + 0.05f);
    per (k = -I; k <= I; k += II)
    {
        f32 a = k < ZEPHYRUM ? -semi + 0.03f : 0.01f;
        f32 b = k < ZEPHYRUM ? -0.01f : semi - 0.03f;

        conclave_capsa(f, TINCTA_LIGNUM, a, b, 0.12f, alta - 0.1f, prof
            - 0.03f, prof);
        conclave_capsa(f, TINCTA_LANA + II, a + 0.09f, b - 0.09f, alta
            * 0.55f, alta - 0.2f, prof, prof + 0.012f);
        conclave_capsa(f, TINCTA_LANA + II, a + 0.09f, b - 0.09f, 0.22f,
            alta * 0.55f - 0.1f, prof, prof + 0.012f);
        conclave_gleba(f, TINCTA_AES_RUBRUM, (f32)k * 0.05f, alta * 0.5f
            , prof + 0.02f, 0.022f, 0.022f, 0.022f, 0.0f, I);
    }
    /* supra: corbis et urceus */
    conclave_tubus(f, TINCTA_FUNIS, -semi * 0.4f, alta, 0.0f, 0.13f,
        -semi * 0.4f, alta + 0.17f, 0.0f, 0.18f, X, VERUM);
    _vas(f, TINCTA_FICTILE, semi * 0.5f, alta, 0.0f, 0.11f, 0.28f);
}

/* plutei: vasa aut libri */
interior vacuum
_plutei (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta,
                       b32  libri)
{
    s32 k;
    s32 j;

    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * (semi - 0.03f);

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - 0.03f, t + 0.03f,
            0.0f, alta, -prof, prof);
    }
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, alta, alta
        + 0.05f, -prof, prof + 0.03f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 y = 0.12f + (alta - 0.12f) * (f32)k / 4.0f;
        s32 n = (s32)(semi * 2.0f / 0.27f);

        conclave_capsa(f, TINCTA_LIGNUM, -semi + 0.06f, semi - 0.06f, y,
            y + 0.04f, -prof, prof);
        si (libri)
        {
            _libri(f, -semi + 0.05f, semi - 0.05f, y + 0.04f, prof,
                (i32)k * 90u + 400u);
            perge;
        }
        per (j = ZEPHYRUM; j < n; j++)
        {
            f32 q = conclave_fors(f, 80u + (i32)(k * XVI + j));
            f32 t = -semi + 0.17f + (2.0f * semi - 0.34f) * ((f32)j
                + 0.5f) / (f32)n;

            si (q < 0.12f)
            {
                perge;
            }
            si (k & I)
            {
                /* patinae erectae */
                conclave_tubus(f, q < 0.5f ? TINCTA_LINUM
                    : TINCTA_FICTILE, t, y + 0.17f, -prof + 0.05f,
                    0.125f, t, y + 0.17f, -prof + 0.08f, 0.115f, XII,
                    VERUM);
                conclave_tubus(f, TINCTA_LANA + II, t, y + 0.17f, -prof
                    + 0.08f, 0.06f, t, y + 0.17f, -prof + 0.084f, 0.06f,
                    X, VERUM);
            }
            alioquin
            {
                _vas(f, q < 0.35f ? TINCTA_SACCUS : TINCTA_FICTILE, t, y
                    + 0.04f, 0.0f, 0.1f, 0.18f + 0.1f * q);
            }
        }
    }
}

interior vacuum
_scrinium (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    _crura(f, semi, prof, alta - 0.05f, 0.05f);
    conclave_capsa(f, TINCTA_LIGNUM, -semi, semi, alta - 0.05f, alta,
        -prof, prof);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi + 0.08f, semi - 0.08f,
        alta - 0.2f, alta - 0.05f, -prof + 0.04f, prof - 0.05f);
    /* charta, liber apertus, atramentum cum penna, libri iacentes */
    conclave_capsa(f, TINCTA_FARINA, -0.18f, 0.0f, alta, alta + 0.03f,
        -0.04f, 0.24f);
    conclave_capsa(f, TINCTA_FARINA, 0.006f, 0.18f, alta, alta + 0.03f,
        -0.04f, 0.24f);
    conclave_capsa(f, TINCTA_LANA, -0.2f, 0.2f, alta, alta + 0.012f,
        -0.06f, 0.26f);
    conclave_capsa(f, TINCTA_LINUM, 0.26f, 0.44f, alta, alta + 0.006f,
        0.0f, 0.24f);
    conclave_tubus(f, TINCTA_ATRUM, 0.32f, alta, -0.16f, 0.045f, 0.32f,
        alta + 0.07f, -0.16f, 0.03f, VIII, VERUM);
    conclave_tubus(f, TINCTA_FARINA, 0.32f, alta + 0.05f, -0.16f,
        0.006f, 0.42f, alta + 0.32f, -0.2f, 0.022f, V, FALSUM);
    conclave_capsa(f, TINCTA_CORTEX, -semi + 0.06f, -semi + 0.32f, alta,
        alta + 0.07f, -prof + 0.06f, 0.0f);
    conclave_capsa(f, TINCTA_LANA + II, -semi + 0.08f, -semi + 0.31f,
        alta + 0.07f, alta + 0.12f, -prof + 0.08f, -0.02f);
}

/* tela erecta: iugum, stamen, textum dimidium, radius in manu nulla */
interior vacuum
_tela (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * (semi - 0.05f);

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - 0.05f, t + 0.05f,
            0.0f, alta, -0.05f, 0.05f);
        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - 0.05f, t + 0.05f,
            0.0f, 0.1f, -prof, prof);
    }
    conclave_tubus(f, TINCTA_LIGNUM, -semi, alta - 0.1f, 0.0f, 0.06f,
        semi, alta - 0.1f, 0.0f, 0.06f, VIII, VERUM);
    conclave_tubus(f, TINCTA_LIGNUM, -semi, 0.45f, 0.0f, 0.06f, semi,
        0.45f, 0.0f, 0.06f, VIII, VERUM);
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 t = -semi + 0.16f + (2.0f * semi - 0.32f) * (f32)k / 15.0f;

        conclave_capsa(f, TINCTA_LINUM, t - 0.007f, t + 0.007f, 0.45f,
            alta - 0.1f, 0.03f, 0.042f);
    }
    per (k = ZEPHYRUM; k < IX; k++)
    {
        f32 y = 0.48f + 0.085f * (f32)k;

        conclave_capsa(f, k % IV == I ? TINCTA_LANA + I : k % IV == III
            ? TINCTA_LANA + II : TINCTA_LANA, -semi + 0.14f, semi
            - 0.14f, y, y + 0.085f, 0.028f, 0.05f);
    }
    conclave_capsa(f, TINCTA_SECTUM, -semi - 0.04f, semi + 0.04f, 1.32f,
        1.38f, 0.04f, 0.1f);
    /* scamnum ante eam humile */
    conclave_capsa(f, TINCTA_LIGNUM, -0.32f, 0.32f, 0.3f, 0.35f, prof
        - 0.1f, prof + 0.12f);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -0.28f, -0.22f, 0.0f, 0.3f,
        prof - 0.06f, prof + 0.08f);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, 0.22f, 0.28f, 0.0f, 0.3f,
        prof - 0.06f, prof + 0.08f);
}

interior vacuum
_lanae (
    constans ConclaveForma* f,
                       f32  semi)
{
    s32 k;
    s32 j;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 t = (k ? 1.0f : -1.0f) * semi * 0.48f;

        conclave_tubus(f, TINCTA_FUNIS, t, 0.0f, 0.0f, 0.2f, t, 0.36f,
            0.0f, 0.27f, XII, FALSUM);
        per (j = ZEPHYRUM; j < V; j++)
        {
            f32 a = PI * 2.0f * (f32)j / 5.0f;

            conclave_gleba(f, j == IV ? TINCTA_LINUM : TINCTA_LANA + (j
                + k) % III, t + 0.13f * (f32)cos((f64)a), 0.36f, 0.13f
                * (f32)sin((f64)a), 0.1f, 0.1f, 0.1f, 0.06f, f->semen
                + (i32)j);
        }
    }
}

interior vacuum
_cupa (
    constans ConclaveForma* f,
                       f32  t,
                       f32  y,
                       f32  prof,
                       f32  r)
{
    s32 k;

    conclave_tubus(f, TINCTA_LIGNUM, t, y, -prof, r * 0.84f, t, y, 0.0f,
        r, XIV, FALSUM);
    conclave_tubus(f, TINCTA_LIGNUM, t, y, 0.0f, r, t, y, prof, r
        * 0.84f, XIV, FALSUM);
    conclave_tubus(f, TINCTA_SECTUM, t, y, prof - 0.05f, r * 0.8f, t, y,
        prof - 0.02f, r * 0.8f, XIV, VERUM);
    per (k = -I; k <= I; k += II)
    {
        f32 d = (f32)k * prof * 0.6f;

        conclave_tubus(f, TINCTA_FERRUM, t, y, d - 0.03f, r * 0.93f, t,
            y, d + 0.03f, r * 0.93f, XIV, FALSUM);
    }
    conclave_tubus(f, TINCTA_AES_RUBRUM, t, y - r * 0.5f, prof - 0.03f,
        0.025f, t, y - r * 0.5f, prof + 0.09f, 0.02f, VI, VERUM);
}

interior vacuum
_cupae (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    f32 r = alta * 0.4f;
    s32 k;

    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, 0.0f, 0.12f,
        -prof * 0.7f, -prof * 0.4f);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, 0.0f, 0.12f,
        prof * 0.4f, prof * 0.7f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _cupa(f, (k ? 1.0f : -1.0f) * semi * 0.5f, 0.1f + r, prof
            - 0.02f, r < semi * 0.48f ? r : semi * 0.48f);
    }
    _vas(f, TINCTA_FICTILE, 0.0f, 0.0f, prof + 0.12f, 0.1f, 0.26f);
}

interior vacuum
_cunae (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * (semi - 0.04f);

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - 0.03f, t + 0.03f,
            0.06f, k < ZEPHYRUM ? alta : alta - 0.14f, -prof, prof);
        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - 0.03f, t + 0.03f,
            0.0f, 0.06f, -prof - 0.06f, prof + 0.06f);
        conclave_capsa(f, TINCTA_LIGNUM, -semi + 0.07f, semi - 0.07f,
            0.12f, 0.42f, (f32)k * (prof - 0.02f) - 0.02f, (f32)k
            * (prof - 0.02f) + 0.02f);
    }
    conclave_capsa(f, TINCTA_LINUM, -semi + 0.06f, semi - 0.06f, 0.14f,
        0.32f, -prof + 0.04f, prof - 0.04f);
    conclave_gleba(f, TINCTA_CORPUS, -semi + 0.17f, 0.37f, 0.0f, 0.065f,
        0.06f, 0.06f, 0.0f, I);
    conclave_gleba(f, TINCTA_LANA + II, 0.05f, 0.34f, 0.0f,
        semi - 0.16f, 0.1f, prof - 0.06f, 0.06f, II);
}

/* sella cum dorso, pulvino */
interior vacuum
_sella (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  alta)
{
    s32 k;

    _crura(f, semi, semi, 0.44f, 0.03f);
    conclave_capsa(f, TINCTA_FUNIS, -semi, semi, 0.44f, 0.49f, -semi,
        semi);
    conclave_truncus(f, TINCTA_LANA, -semi + 0.03f, semi - 0.03f, 0.49f,
        0.56f, -semi + 0.05f, semi - 0.02f, 0.03f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 t = (k ? 1.0f : -1.0f) * (semi - 0.03f);

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - 0.03f, t + 0.03f,
            0.49f, alta, -semi, -semi + 0.06f);
        conclave_capsa(f, TINCTA_LIGNUM, -semi + 0.06f, semi - 0.06f,
            alta - 0.12f - 0.18f * (f32)k, alta - 0.03f
            - 0.18f * (f32)k, -semi + 0.01f, -semi + 0.05f);
    }
}

/* ligo, rastrum, falx: ad parietem */
interior vacuum
_instrumenta (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof)
{
    f32 d = -prof + 0.1f;
    f32 t;
    s32 k;

    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, 1.5f, 1.58f,
        -prof, -prof + 0.06f);
    t = -semi * 0.66f;
    conclave_tubus(f, TINCTA_LIGNUM, t, 0.0f, d + 0.14f, 0.024f, t,
        1.85f, d, 0.024f, VI, VERUM);
    conclave_capsa(f, TINCTA_FERRUM, t - 0.09f, t + 0.09f, 1.78f, 1.82f,
        d, d + 0.28f);
    t = 0.0f;
    conclave_tubus(f, TINCTA_LIGNUM, t, 0.0f, d + 0.14f, 0.024f, t,
        1.7f, d, 0.024f, VI, VERUM);
    conclave_capsa(f, TINCTA_FERRUM, t - 0.16f, t + 0.16f, 1.68f, 1.72f,
        d - 0.02f, d + 0.02f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 a = t - 0.14f + 0.0933f * (f32)k;

        conclave_tubus(f, TINCTA_FERRUM, a, 1.7f, d, 0.014f, a, 2.02f, d
            + 0.02f, 0.006f, V, FALSUM);
    }
    t = semi * 0.66f;
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 a = PI * (0.1f + 0.14f * (f32)k);
        f32 b = PI * (0.1f + 0.14f * (f32)(k + I));

        conclave_tubus(f, TINCTA_FERRUM, t + 0.17f * (f32)cos((f64)a),
            1.4f + 0.17f * (f32)sin((f64)a), d, 0.026f - 0.003f
            * (f32)k, t + 0.17f * (f32)cos((f64)b), 1.4f + 0.17f
            * (f32)sin((f64)b), d, 0.023f - 0.003f * (f32)k, V, FALSUM);
    }
    conclave_tubus(f, TINCTA_LIGNUM, t + 0.16f, 1.45f, d, 0.028f, t
        + 0.18f, 1.2f, d, 0.028f, VI, VERUM);
}

interior vacuum
_herbae (
    constans ConclaveForma* f,
                       f32  semi)
{
    s32 k;

    conclave_tubus(f, TINCTA_LIGNUM_VETUS, -semi, 0.62f, 0.08f, 0.022f,
        semi, 0.62f, 0.08f, 0.022f, VI, VERUM);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 t = -semi + 0.14f + (2.0f * semi - 0.28f) * (f32)k / 4.0f;
        f32 h = 0.3f + 0.14f * conclave_fors(f, 20u + (i32)k);

        conclave_tubus(f, k == II ? TINCTA_LANA : k & I ? TINCTA_AQUA
            : TINCTA_FUNIS, t, 0.6f, 0.08f, 0.025f, t, 0.6f - h * 0.6f,
            0.08f, 0.09f, VII, FALSUM);
        conclave_tubus(f, k == II ? TINCTA_LANA : k & I ? TINCTA_AQUA
            : TINCTA_FUNIS, t, 0.6f - h * 0.6f, 0.08f, 0.09f, t, 0.6f
            - h, 0.08f, 0.03f, VII, VERUM);
    }
}

/* in orbem voluta dormit */
interior vacuum
_felis (
    constans ConclaveForma* f)
{
    s32 c = TINCTA_LAPIS_OBSCURUS;
    s32 k;

    c = conclave_fors(f, I) < 0.4f ? TINCTA_FERRUM : conclave_fors(f, I)
        < 0.75f ? TINCTA_AES_RUBRUM : TINCTA_CINIS;
    conclave_gleba(f, c, 0.0f, 0.1f, 0.0f, 0.2f, 0.11f, 0.15f, 0.04f,
        I);
    conclave_gleba(f, c, 0.13f, 0.12f, 0.1f, 0.075f, 0.065f, 0.07f,
        0.0f, II);
    per (k = ZEPHYRUM; k < II; k++)
    {
        conclave_tubus(f, c, 0.1f + 0.06f * (f32)k, 0.165f, 0.1f,
            0.022f, 0.095f + 0.07f * (f32)k, 0.215f, 0.1f, 0.0f, IV,
                FALSUM);
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 a = PI * (1.1f - 0.2f * (f32)k);
        f32 b = PI * (1.1f - 0.2f * (f32)(k + I));

        conclave_tubus(f, c, 0.2f * (f32)cos((f64)a), 0.04f, 0.18f
            * (f32)sin((f64)a), 0.032f, 0.2f * (f32)cos((f64)b), 0.04f,
            0.18f * (f32)sin((f64)b), 0.028f, VI, VERUM);
    }
}

/* fornax fabri: rupes alta, tegimen, follis ad latus */
interior vacuum
_fornax (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta,
                       f32  tectum)
{
    s32 k;

    conclave_capsa(f, TINCTA_LAPIS_OBSCURUS, -semi, semi, 0.0f, alta
        - 0.08f, -prof, prof);
    conclave_capsa(f, TINCTA_LAPIS, -semi, semi, alta - 0.08f, alta,
        -prof, prof);
    /* labrum ignis */
    conclave_capsa(f, TINCTA_FULIGO, -0.46f, 0.46f, alta, alta + 0.02f,
        -prof + 0.1f, prof - 0.12f);
    per (k = -I; k <= I; k += II)
    {
        conclave_capsa(f, TINCTA_LATER + I, (f32)k * 0.5f - 0.06f,
            (f32)k * 0.5f + 0.06f, alta, alta + 0.14f, -prof,
                prof - 0.06f);
        conclave_capsa(f, TINCTA_FERRUM, (f32)k * (semi - 0.08f)
            - 0.035f, (f32)k * (semi - 0.08f) + 0.035f, alta, 1.95f,
            prof - 0.12f, prof - 0.05f);
    }
    conclave_capsa(f, TINCTA_FULIGO, -semi + 0.04f, semi - 0.04f, alta,
        1.95f, -prof, -prof + 0.06f);
    conclave_capsa(f, TINCTA_FERRUM, -semi - 0.03f, semi + 0.03f, 1.92f,
        2.02f, -prof, prof + 0.02f);
    conclave_truncus(f, TINCTA_CALX, -semi + 0.02f, semi - 0.02f, 2.02f,
        2.85f, -prof, prof - 0.04f, 0.4f);
    conclave_capsa(f, TINCTA_CALX, -0.42f, 0.42f, 2.02f, tectum, -prof
        - 0.05f, -prof + 0.6f);
    conclave_capsa(f, TINCTA_ATRUM, -0.42f, 0.42f, tectum, tectum
        + 0.03f, -prof - 0.05f, -prof + 0.6f);
    /* follis: corium inter tabulas, vectis */
    conclave_truncus(f, TINCTA_CORTEX, -semi + 0.06f, -0.56f, alta,
        alta + 0.3f, -0.34f, 0.3f, 0.02f);
    conclave_capsa(f, TINCTA_LIGNUM, -semi + 0.04f, -0.54f, alta
        + 0.3f, alta + 0.35f, -0.38f, 0.34f);
    conclave_tubus(f, TINCTA_LIGNUM, -semi + 0.2f, alta + 0.36f, 0.2f,
        0.022f, -semi + 0.2f, alta + 0.62f, prof + 0.3f, 0.022f, VI,
        VERUM);
}

interior vacuum
_incus (
    constans ConclaveForma* f,
                       f32  alta)
{
    f32 y = alta - 0.3f;

    conclave_tubus(f, TINCTA_CORTEX, 0.0f, 0.0f, 0.0f, 0.24f, 0.0f, y,
        0.0f, 0.21f, X, FALSUM);
    conclave_tubus(f, TINCTA_SECTUM, 0.0f, y - 0.02f, 0.0f, 0.21f, 0.0f,
        y, 0.0f, 0.21f, X, VERUM);
    conclave_truncus(f, TINCTA_FERRUM, -0.17f, 0.17f, y, y + 0.1f,
        -0.12f, 0.12f, 0.05f);
    conclave_capsa(f, TINCTA_FERRUM, -0.1f, 0.1f, y + 0.1f, y + 0.16f,
        -0.065f, 0.065f);
    conclave_capsa(f, TINCTA_FERRUM, -0.22f, 0.18f, y + 0.16f, alta,
        -0.1f, 0.1f);
    conclave_tubus(f, TINCTA_FERRUM, 0.18f, alta - 0.06f, 0.0f, 0.07f,
        0.42f, alta - 0.03f, 0.0f, 0.012f, VIII, FALSUM);
    /* malleus et ferrum in opere */
    conclave_capsa(f, TINCTA_FERRUM, -0.16f, -0.08f, alta, alta + 0.07f,
        -0.09f, 0.07f);
    conclave_tubus(f, TINCTA_LIGNUM, -0.12f, alta + 0.035f, 0.05f,
        0.014f, -0.1f, alta + 0.035f, 0.36f, 0.014f, V, VERUM);
}

interior vacuum
_lacus (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    conclave_capsa(f, TINCTA_LAPIS_OBSCURUS, -semi, semi, 0.0f, 0.1f,
        -prof, prof);
    conclave_capsa(f, TINCTA_LAPIS, -semi, semi, 0.1f, alta, -prof,
        -prof + 0.08f);
    conclave_capsa(f, TINCTA_LAPIS, -semi, semi, 0.1f, alta, prof
        - 0.08f, prof);
    conclave_capsa(f, TINCTA_LAPIS, -semi, -semi + 0.08f, 0.1f, alta,
        -prof, prof);
    conclave_capsa(f, TINCTA_LAPIS, semi - 0.08f, semi, 0.1f, alta,
        -prof, prof);
    conclave_capsa(f, TINCTA_AQUA, -semi + 0.08f, semi - 0.08f, 0.1f,
        alta - 0.09f, -prof + 0.08f, prof - 0.08f);
    conclave_tubus(f, TINCTA_FERRUM, 0.02f, alta - 0.12f, 0.1f, 0.018f,
        0.2f, alta + 0.34f, 0.3f, 0.018f, V, VERUM);
}

interior vacuum
_carbones (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    conclave_gleba(f, TINCTA_ATRUM, 0.0f, 0.08f, -prof * 0.2f, semi
        * 0.86f, alta * 0.8f, prof * 0.8f, 0.2f, f->semen);
    per (k = ZEPHYRUM; k < XXIV; k++)
    {
        f32 t = (2.0f * conclave_fors(f, 10u + (i32)k) - 1.0f) * semi;
        f32 d = (2.0f * conclave_fors(f, 40u + (i32)k) - 1.0f) * prof;
        f32 q = 1.0f - t * t / (semi * semi) * 0.8f - d * d / (prof
            * prof) * 0.6f;

        conclave_gleba(f, k % III ? TINCTA_FULIGO : TINCTA_FERRUM, t
            * 0.94f, q > 0.1f ? alta * 0.8f * q : 0.05f, d * 0.9f,
            0.09f, 0.075f, 0.085f, 0.4f, f->semen + (i32)k);
    }
    /* pala */
    conclave_tubus(f, TINCTA_LIGNUM, semi * 0.5f, 0.3f, prof * 0.6f,
        0.024f, semi * 0.7f, 1.6f, -prof + 0.1f, 0.024f, VI, VERUM);
}

/* forcipes, mallei, soleae: pendent e regulis duabus */
interior vacuum
_ferramenta (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof)
{
    f32 d = -prof + 0.08f;
    s32 n = (s32)(semi * 2.0f / 0.24f);
    s32 k;
    s32 j;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 y = 1.95f - 0.75f * (f32)k;

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, y,
            y + 0.08f, -prof, -prof + 0.05f);
        per (j = ZEPHYRUM; j < n; j++)
        {
            f32 t = -semi + 0.12f + (2.0f * semi - 0.24f) * ((f32)j
                + 0.5f) / (f32)n;
            f32 h = 0.34f + 0.14f * conclave_fors(f, 60u + (i32)(k * XX
                + j));
            s32 q = (j + k) % III;
            s32 i;

            si (q == ZEPHYRUM)
            {
                /* forceps */
                conclave_tubus(f, TINCTA_FERRUM, t - 0.03f, y, d,
                    0.012f, t + 0.035f, y - h, d, 0.014f, V, FALSUM);
                conclave_tubus(f, TINCTA_FERRUM, t + 0.03f, y, d,
                    0.012f, t - 0.035f, y - h, d, 0.014f, V, FALSUM);
            }
            alioquin si (q == I)
            {
                conclave_tubus(f, TINCTA_LIGNUM, t, y + 0.02f, d,
                    0.016f, t, y - h, d, 0.016f, VI, VERUM);
                conclave_capsa(f, TINCTA_FERRUM, t - 0.085f, t + 0.085f,
                    y - 0.02f, y + 0.06f, d - 0.035f, d + 0.045f);
            }
            alioquin
            {
                per (i = ZEPHYRUM; i < VI; i++)
                {
                    f32 a = PI * (0.85f + 0.2167f * (f32)i);
                    f32 b = PI * (0.85f + 0.2167f * (f32)(i + I));

                    conclave_tubus(f, TINCTA_FERRUM, t + 0.08f
                        * (f32)cos((f64)a), y - 0.08f + 0.1f
                        * (f32)sin((f64)a), d, 0.018f, t + 0.08f
                        * (f32)cos((f64)b), y - 0.08f + 0.1f
                        * (f32)sin((f64)b), d, 0.018f, V, FALSUM);
                }
            }
        }
    }
}

interior vacuum
_mensa_fabri (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    _crura(f, semi - 0.04f, prof - 0.03f, alta - 0.1f, 0.07f);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, alta - 0.1f,
        alta, -prof, prof);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi + 0.08f, semi - 0.08f,
        0.22f, 0.27f, -prof + 0.06f, prof - 0.06f);
    /* falces, clavi, ferrum rude */
    per (k = ZEPHYRUM; k < III; k++)
    {
        conclave_capsa(f, TINCTA_FERRUM, -semi + 0.1f, -semi + 0.7f,
            alta + 0.03f * (f32)k, alta + 0.03f * (f32)k + 0.028f, -prof
            + 0.08f + 0.06f * (f32)k, -prof + 0.14f + 0.06f * (f32)k);
        conclave_capsa(f, TINCTA_FERRUM, -0.4f + 0.3f * (f32)k, -0.26f
            + 0.3f * (f32)k, 0.27f, 0.4f, -0.14f, 0.12f);
    }
    conclave_tubus(f, TINCTA_FICTILE, 0.2f, alta, 0.06f, 0.07f, 0.2f,
        alta + 0.09f, 0.06f, 0.12f, X, FALSUM);
    conclave_discus(f, TINCTA_FERRUM, 0.2f, alta + 0.07f, 0.06f, 0.1f,
        0.1f, 0.0f, ZEPHYRUM);
}

/* abacus cauponis: urcei et pocula */
interior vacuum
_abacus (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi + 0.04f, semi - 0.04f,
        0.0f, alta - 0.08f, -prof, prof - 0.05f);
    conclave_capsa(f, TINCTA_SECTUM, -semi, semi, alta - 0.08f, alta,
        -prof, prof + 0.04f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 a = -semi + 0.1f + (2.0f * semi - 0.2f) * (f32)k / 3.0f;
        f32 b = a + (2.0f * semi - 0.2f) / 3.0f - 0.06f;

        conclave_capsa(f, TINCTA_LIGNUM, a, b, 0.12f, alta - 0.18f, prof
            - 0.05f, prof - 0.02f);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        _vas(f, TINCTA_FICTILE, -semi + 0.2f + 0.28f * (f32)k, alta,
            -0.08f, 0.12f, 0.32f);
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        conclave_tubus(f, k & I ? TINCTA_FICTILE : TINCTA_AES_RUBRUM,
            0.1f + 0.14f * (f32)k, alta, 0.05f - 0.13f * (f32)(k & I),
            0.038f, 0.1f + 0.14f * (f32)k, alta + 0.1f, 0.05f - 0.13f
            * (f32)(k & I), 0.05f, VIII, FALSUM);
    }
}

vacuum
conclave_supellectilem_struere (
    constans ConclaveForma* f,
      constans ConclaveRes* r,
                       f32  tectum)
{
    f32 semi = _f(r->semi);
    f32 prof = _f(r->profunda);
    f32 alta = _f(r->altitudo);

    commutatio (r->genus)
    {
        casus CONCLAVE_FOCUS:
            _focus(f, semi, prof, tectum);
            frange;
        casus CONCLAVE_FOCULUS:
            _foculus(f);
            frange;
        casus CONCLAVE_MENSA_CENAE:
            _mensa_cenae(f, semi, prof, alta);
            frange;
        casus CONCLAVE_ARMARIUM:
            _armarium(f, semi, prof, alta);
            frange;
        casus CONCLAVE_VASARIUM:
            _plutei(f, semi, prof, alta, FALSUM);
            frange;
        casus CONCLAVE_LIBRI:
            _plutei(f, semi, prof, alta, VERUM);
            frange;
        casus CONCLAVE_SCRINIUM:
            _scrinium(f, semi, prof, alta);
            frange;
        casus CONCLAVE_TELA:
            _tela(f, semi, prof, alta);
            frange;
        casus CONCLAVE_LANAE:
            _lanae(f, semi);
            frange;
        casus CONCLAVE_CUPAE:
            _cupae(f, semi, prof, alta);
            frange;
        casus CONCLAVE_CUNAE:
            _cunae(f, semi, prof, alta);
            frange;
        casus CONCLAVE_SELLA:
            _sella(f, semi, alta);
            frange;
        casus CONCLAVE_INSTRUMENTA:
            _instrumenta(f, semi, prof);
            frange;
        casus CONCLAVE_HERBAE:
            _herbae(f, semi);
            frange;
        casus CONCLAVE_FELIS:
            _felis(f);
            frange;
        casus CONCLAVE_FORNAX:
            _fornax(f, semi, prof, alta, tectum);
            frange;
        casus CONCLAVE_INCUS:
            _incus(f, alta);
            frange;
        casus CONCLAVE_LACUS:
            _lacus(f, semi, prof, alta);
            frange;
        casus CONCLAVE_CARBONES:
            _carbones(f, semi, prof, alta);
            frange;
        casus CONCLAVE_FERRAMENTA:
            _ferramenta(f, semi, prof);
            frange;
        casus CONCLAVE_MENSA_FABRI:
            _mensa_fabri(f, semi, prof, alta);
            frange;
        casus CONCLAVE_ABACUS:
            _abacus(f, semi, prof, alta);
            frange;
        ordinarius:
            frange;
    }
}
