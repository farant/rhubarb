/* probatio_oppidum_locatio.c - oppidum in mundo verti et poni */

#include "latina.h"
#include "credo.h"
#include "oppidum_locatio.h"
#include "oppidum_situs.h"
#include "stereometria.h"
#include <string.h>

/* ora oppidi: CLXXVI unitates */
#define ORA           (176 * OPPIDUM_LOCATIO_UNITAS)
/* passus impar, ut partes omnes occurrant */
#define PASSUS        1021

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

interior vacuum
_sectio_initium (
    CredoContextus* c)
{
        OppidumLocatio l       = oppidum_locatio(ZEPHYRUM, ZEPHYRUM,
            ZEPHYRUM, ZEPHYRUM);
    StereometriaVector v       = stereometria_vector(3.1f, -2.7f, 9.3f);
    StereometriaVector w       = oppidum_locatio_solem_in_oppidum(&l,
        v);
    StereometriaMatrix m       = oppidum_locatio_matrix(&l);
    StereometriaMatrix eadem   = stereometria_identitas();
                   s32 mutata  = ZEPHYRUM;
                   s32 x;
                   s32 z;

    (vacuum)c;
    CREDO_GRADUS("directio 0 sine loco: bita eadem");
    per (z = -ORA; z <= ORA; z += PASSUS)
    {
        per (x = -ORA; x <= ORA; x += PASSUS)
        {
            s32 a;
            s32 b;

            oppidum_locatio_in_mundum(&l, x, z, &a, &b);
            mutata += a != x || b != z ? I : ZEPHYRUM;
            oppidum_locatio_in_oppidum(&l, x, z, &a, &b);
            mutata += a != x || b != z ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32(mutata, ZEPHYRUM);
    CREDO_VERUM(memcmp(&v, &w, magnitudo(v)) == ZEPHYRUM);
    CREDO_VERUM(memcmp(&m, &eadem, magnitudo(m)) == ZEPHYRUM);
    CREDO_GRADUS("directio ad XVI redigitur");
    CREDO_AEQUALIS_S32(oppidum_locatio(I, II, III, XVI).directio,
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(oppidum_locatio(I, II, III, -I).directio, XV);
}

/* z deorsum, x ad dextram: ordo axium idem in omni directione */
interior vacuum
_sectio_quadrantes (
    CredoContextus* c)
{
    /* directio, z oppidi in mundo, x oppidi in mundo */
    hic_manens constans s32 QUADRANTES[IV][V] = {
        { 0, 0, 1, 1, 0 },
        { 4, 1, 0, 0, -1 },
        { 8, 0, -1, -1, 0 },
        { 12, -1, 0, 0, 1 }
    };
    s32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < IV; k++)
    {
          constans s32* q      = QUADRANTES[k];
        OppidumLocatio  l      = oppidum_locatio(292, 1436, ZEPHYRUM,
            q[ZEPHYRUM]);
                   s32 fracta = ZEPHYRUM;
                   s32 a;
                   s32 b;
                   s32 n;

        oppidum_locatio_in_mundum(&l, ZEPHYRUM, 7777, &a, &b);
        CREDO_AEQUALIS_S32(a, 292 * 64 + 7777 * q[I]);
        CREDO_AEQUALIS_S32(b, 1436 * 64 + 7777 * q[II]);
        oppidum_locatio_in_mundum(&l, 7777, ZEPHYRUM, &a, &b);
        CREDO_AEQUALIS_S32(a, 292 * 64 + 7777 * q[III]);
        CREDO_AEQUALIS_S32(b, 1436 * 64 + 7777 * q[IV]);
        per (n = -176; n <= 176; n++)
        {
            oppidum_locatio_in_mundum(&l, n * 64, (n / II) * 64, &a,
                &b);
            fracta += a % 64 != ZEPHYRUM || b % 64 != ZEPHYRUM ? I
                : ZEPHYRUM;
        }
        CREDO_AEQUALIS_S32(fracta, ZEPHYRUM);
    }
}

interior vacuum
_sectio_retro (
    CredoContextus* c)
{
    s32 d;

    (vacuum)c;
    per (d = ZEPHYRUM; d < OPPIDUM_LOCATIO_DIRECTIONES; d++)
    {
        OppidumLocatio l = oppidum_locatio(-1203, 877, 6400, d);
                   s32 limes = d % IV == ZEPHYRUM ? ZEPHYRUM : I;
                   s32 maximum = ZEPHYRUM;
                   s32 longissima = ZEPHYRUM;
                   s32 impar = ZEPHYRUM;
                   s32 x;
                   s32 z;
                   s32 s_x;
                   s32 s_z;
                   s32 v_x;
                   s32 v_z;

        per (z = -ORA; z <= ORA; z += PASSUS)
        {
            per (x = -ORA; x <= ORA; x += PASSUS)
            {
                s32 a;
                s32 b;
                s32 p;
                s32 q;
                s64 distantia;

                oppidum_locatio_in_mundum(&l, x, z, &a, &b);
                oppidum_locatio_in_oppidum(&l, a, b, &p, &q);
                maximum = _absolutum(p - x) > maximum ? _absolutum(p
                    - x) : maximum;
                maximum = _absolutum(q - z) > maximum ? _absolutum(q
                    - z) : maximum;
                /* longitudo eadem, ad partem unam et dimidiam */
                a -= l.x * OPPIDUM_LOCATIO_UNITAS;
                b -= l.z * OPPIDUM_LOCATIO_UNITAS;
                distantia = (s64)a * a + (s64)b * b - (s64)x * x
                    - (s64)z * z;
                longissima += distantia > (s64)III * (_absolutum(x)
                        + _absolutum(z) + I) || distantia < -(s64)III
                    * (_absolutum(x) + _absolutum(z) + I) ? I
                    : ZEPHYRUM;
                /* dimidium a nihilo: signum utrumque pariter */
                oppidum_locatio_vectorem_in_mundum(&l, -x, -z, &p, &q);
                impar += p != -a || q != -b ? I : ZEPHYRUM;
            }
        }
        CREDO_MINOR_AUT_AEQUALIS_S32(maximum, limes);
        CREDO_AEQUALIS_S32(longissima, ZEPHYRUM);
        CREDO_AEQUALIS_S32(impar, ZEPHYRUM);

        /* directiones eaedem quas oppidum_situs dicit */
        CREDO_NECESSE(oppidum_situs_directio(d, &s_x, &s_z));
        oppidum_locatio_vectorem_in_mundum(&l, ZEPHYRUM, 1024, &v_x,
            &v_z);
        CREDO_MINOR_AUT_AEQUALIS_S32(_absolutum(v_x - s_x), I);
        CREDO_MINOR_AUT_AEQUALIS_S32(_absolutum(v_z - s_z), I);
    }
}

/* matrix, puncta fluitantia et integra idem dicunt */
interior vacuum
_sectio_matrix (
    CredoContextus* c)
{
    s32 d;

    (vacuum)c;
    per (d = ZEPHYRUM; d < OPPIDUM_LOCATIO_DIRECTIONES; d++)
    {
            OppidumLocatio l = oppidum_locatio(292, 1436, 6643, d);
        StereometriaMatrix m = oppidum_locatio_matrix(&l);
        StereometriaVector v = stereometria_vector(37.5f, 4.0f, 91.25f);
        StereometriaVector a = oppidum_locatio_punctum_in_mundum(&l, v);
        StereometriaVector b = stereometria_punctum_transformare(m, v,
            NIHIL);
        StereometriaVector r = oppidum_locatio_punctum_in_oppidum(&l,
            a);
        StereometriaVector s = oppidum_locatio_solem_in_oppidum(&l,
            stereometria_directionem_transformare(m,
                stereometria_vector(0.6f, 0.0f, 0.8f)));
                       s32 x;
                       s32 z;

        CREDO_F32_PROXIMUS(a.x, b.x, 0.001f);
        CREDO_F32_PROXIMUS(a.y, b.y, 0.001f);
        CREDO_F32_PROXIMUS(a.z, b.z, 0.001f);
        CREDO_F32_PROXIMUS(a.y, 4.0f + 6643.0f / 64.0f, 0.001f);
        CREDO_F32_PROXIMUS(r.x, v.x, 0.002f);
        CREDO_F32_PROXIMUS(r.y, v.y, 0.002f);
        CREDO_F32_PROXIMUS(r.z, v.z, 0.002f);
        CREDO_F32_PROXIMUS(s.x, 0.6f, 0.001f);
        CREDO_F32_PROXIMUS(s.z, 0.8f, 0.001f);
        oppidum_locatio_in_mundum(&l, 2400, 5840, &x, &z);
        CREDO_F32_PROXIMUS((f32)x / 64.0f, a.x, 0.02f);
        CREDO_F32_PROXIMUS((f32)z / 64.0f, a.z, 0.02f);
    }
}

/* terra mundi: planum quod ad occidentem descendit */
interior s32
_ad_occidentem (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    (vacuum)z;
    redde *(constans s32*)datum + x / II;
}

interior vacuum
_sectio_altitudo (
    CredoContextus* c)
{
                    s32 imum = 6400;
    OppidumLocatioTerra t;

    (vacuum)c;
    t.locatio   = oppidum_locatio(292, 1436, 3200, XII);
    t.altitudo  = _ad_occidentem;
    t.datum     = &imum;
    CREDO_GRADUS("oppidum ad XII versum deorsum descendit");
    CREDO_AEQUALIS_S32(oppidum_locatio_altitudo(&t, ZEPHYRUM,
        ZEPHYRUM), 6400 + 292 * 32 - 3200);
    CREDO_AEQUALIS_S32(oppidum_locatio_altitudo(&t, ZEPHYRUM, 6400),
        6400 + 292 * 32 - 3200 - 3200);
    CREDO_AEQUALIS_S32(oppidum_locatio_altitudo(&t, 6400, ZEPHYRUM),
        6400 + 292 * 32 - 3200);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "initium", _sectio_initium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quadrantes", _sectio_quadrantes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "retro", _sectio_retro, NIHIL, NIHIL, NIHIL, NIHIL },
    { "matrix", _sectio_matrix, NIHIL, NIHIL, NIHIL, NIHIL },
    { "altitudo", _sectio_altitudo, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_locatio", SECTIONES);
}
