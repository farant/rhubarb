/* oppidum_supellex_statua.c - vide oppidum_supellex_statua.h */
#include "oppidum_supellex_statua.h"
#include "fixus.h"
#include "stereometria.h"
#include <math.h>

#define RIVUS_FORMAE   109u
#define DUO_PI         6.2831853f

enumeratio {
    TINCTA_TESTA = 0,       /* II */
    TINCTA_HUMUS = 2,
    TINCTA_FOLIA,           /* III */
    TINCTA_FLOS = 6,        /* III */
    TINCTA_LAPIS = 9,
    TINCTA_LIGNUM,
    TINCTA_CORTEX,
    TINCTA_SECTUM,          /* finis ligni */
    TINCTA_CUPRESSUS,
    TINCTA_FUNIS,
    TINCTA_AQUA,
    TINCTA_LINTEUM,         /* IV, utrimque pinguntur */
    TINCTAE = 20
};

/* axes rei: t secundum parietem, d a pariete */
nomen structura {
        StatuaStructor* s;
                   s32  materia;
    StereometriaVector  pes;
                   f32  t_x;
                   f32  t_z;
                   f32  d_x;
                   f32  d_z;
                   i32  semen;
} Forma;

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)OPPIDUM_UNITAS;
}

/* 0 .. 1 */
interior f32
_fors (
    i32 semen,
    i32 index)
{
    redde (f32)fixus_fortuitum(index, RIVUS_FORMAE, semen)
        / (f32)FIXUS_UNUM;
}

interior StereometriaVector
_ad (
    constans Forma* f,
               f32  t,
               f32  y,
               f32  d)
{
    redde stereometria_vector(f->pes.x + f->t_x * t + f->d_x * d,
        f->pes.y + y, f->pes.z + f->t_z * t + f->d_z * d);
}

interior vacuum
_quadrangulum (
          constans Forma* f,
                     s32  color,
    StereometriaVector a,
    StereometriaVector b,
    StereometriaVector c,
    StereometriaVector d,
    StereometriaVector intus)
{
    statua_structor_triangulum(f->s, f->materia + color, a, b, c, intus,
        NIHIL);
    statua_structor_triangulum(f->s, f->materia + color, a, c, d, intus,
        NIHIL);
}

/* capsa secundum axes rei; imum non pingitur */
interior vacuum
_capsa (
    constans Forma* f,
               s32  color,
               f32  t0,
               f32  t1,
               f32  y0,
               f32  y1,
               f32  d0,
               f32  d1)
{
    StereometriaVector p[VIII];
    StereometriaVector intus = _ad(f, (t0 + t1) * 0.5f, (y0 + y1)
        * 0.5f, (d0 + d1) * 0.5f);
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        s32 q = k & III;

        p[k] = _ad(f, q == I || q == II ? t1 : t0, k < IV ? y0 : y1, q
            < II ? d0 : d1);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 j = (k + I) & III;

        _quadrangulum(f, color, p[k], p[j], p[j + IV], p[k + IV],
            intus);
    }
    _quadrangulum(f, color, p[IV], p[V], p[VI], p[VII], intus);
}

interior vacuum
_ollam (
    constans Forma* f,
               f32  radius)
{
    s32 testa  = TINCTA_TESTA + (_fors(f->semen, I) < 0.6f ? ZEPHYRUM
        : I);
    f32 y      = radius * (1.5f + 0.5f * _fors(f->semen, II));
    f32 coma   = radius * (1.1f + 0.7f * _fors(f->semen, III));
    s32 folia  = TINCTA_FOLIA + (s32)(_fors(f->semen, IV) * 2.99f);
    s32 k;

    statua_structor_tubus(f->s, f->materia + testa, _ad(f, 0.0f, 0.0f,
        0.0f), radius * 0.66f, _ad(f, 0.0f, y, 0.0f), radius * 0.94f,
        VIII, 0.0f, 1.0f, FALSUM);
    statua_structor_tubus(f->s, f->materia + testa, _ad(f, 0.0f, y
        - 0.09f, 0.0f), radius, _ad(f, 0.0f, y, 0.0f), radius, VIII,
        0.0f, 1.0f, FALSUM);
    statua_structor_tubus(f->s, f->materia + TINCTA_HUMUS, _ad(f, 0.0f,
        y - 0.1f, 0.0f), radius * 0.99f, _ad(f, 0.0f, y - 0.03f, 0.0f),
        radius * 0.98f, VIII, 0.0f, 1.0f, VERUM);
    si (_fors(f->semen, V) < 0.25f)
    {
        /* arbuscula tonsa: citrus aut laurus */
        statua_structor_tubus(f->s, f->materia + TINCTA_CORTEX, _ad(f,
            0.0f, y - 0.1f, 0.0f), 0.05f, _ad(f, 0.0f, y + 0.9f, 0.0f),
            0.04f, V, 0.0f, 1.0f, FALSUM);
        statua_structor_gleba(f->s, f->materia + folia, _ad(f, 0.0f, y
            + 1.15f, 0.0f), stereometria_vector(coma * 1.15f, coma
            * 1.15f, coma * 1.15f), 0.25f, f->semen);
        redde;
    }
    statua_structor_gleba(f->s, f->materia + folia, _ad(f, 0.0f, y
        + coma * 0.45f, 0.0f), stereometria_vector(coma, coma * 0.8f,
        coma), 0.5f, f->semen);
    si (_fors(f->semen, VI) < 0.65f)
    {
        s32 flos = TINCTA_FLOS + (s32)(_fors(f->semen, VII) * 2.99f);

        per (k = ZEPHYRUM; k < VI; k++)
        {
            f32 angulus = DUO_PI * ((f32)k + _fors(f->semen, X + (i32)k))
                / 6.0f;
            f32 r = coma * (k & I ? 0.85f : 0.5f);

            statua_structor_gleba(f->s, f->materia + flos, _ad(f, r
                * (f32)cos(angulus), y + coma * (k & I
                ? 0.8f : 1.1f), r * (f32)sin(angulus)),
                stereometria_vector(0.08f, 0.07f, 0.08f), 0.3f, f->semen
                + (i32)k);
        }
    }
}

interior vacuum
_scamnum (
    constans Forma* f,
               f32  semi,
               f32  radius,
               f32  altitudo)
{
    s32 color = _fors(f->semen, I) < 0.5f ? TINCTA_LAPIS
        : TINCTA_LIGNUM;
    f32 pes = semi * 0.66f;

    _capsa(f, color, -semi, semi, altitudo - 0.1f, altitudo, -radius,
        radius);
    _capsa(f, TINCTA_LAPIS, -pes - 0.11f, -pes + 0.11f, -0.4f, altitudo
        - 0.1f, -radius * 0.8f, radius * 0.8f);
    _capsa(f, TINCTA_LAPIS, pes - 0.11f, pes + 0.11f, -0.4f, altitudo
        - 0.1f, -radius * 0.8f, radius * 0.8f);
}

interior vacuum
_struem (
    constans Forma* f,
               f32  semi,
               f32  radius)
{
    s32 ordo;
    s32 k;

    per (ordo = ZEPHYRUM; ordo < IV; ordo++)
    {
        s32 n = V - (ordo & I);

        per (k = ZEPHYRUM; k < n; k++)
        {
            i32 q = (i32)(ordo * X + k);
            f32 r = 0.15f + 0.02f * _fors(f->semen, q + XX);
            f32 t = ((f32)k - (f32)(n - I) * 0.5f) * 0.31f;
            f32 y = 0.14f + 0.265f * (f32)ordo;
            f32 d = radius * (0.85f + 0.15f * _fors(f->semen, q + LX));

            si (t < -semi || t > semi)
            {
                perge;
            }
            statua_structor_tubus(f->s, f->materia + TINCTA_CORTEX,
                _ad(f, t, y, -radius), r, _ad(f, t, y, d), r, VI, 0.0f,
                1.0f, FALSUM);
            statua_structor_tubus(f->s, f->materia + TINCTA_SECTUM,
                _ad(f, t, y, d - 0.03f), r * 0.97f, _ad(f, t, y, d
                + 0.004f), r * 0.93f, VI, 0.0f, 1.0f, VERUM);
        }
    }
}

interior vacuum
_hederam (
    constans Forma* f,
               f32  semi,
               f32  radius,
               f32  altitudo)
{
    s32 n = (s32)(altitudo * 4.0f);
    s32 k;

    statua_structor_tubus(f->s, f->materia + TINCTA_CORTEX, _ad(f, 0.0f,
        -0.3f, 0.0f), 0.07f, _ad(f, semi * 0.2f, altitudo * 0.7f,
        -radius), 0.03f, V, 0.0f, 1.0f, FALSUM);
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 q = (i32)k * III + X;
        f32 y = altitudo * ((f32)k + 0.4f) / (f32)n;
        /* angusta ad pedem, lata in medio */
        f32 lata = semi * (0.35f + 1.1f * y / altitudo * (1.3f - y
            / altitudo));
        f32 r = 0.26f + 0.2f * _fors(f->semen, q);
        /* gleba plana axes mundi sequitur: tenuis in d si paries fere
         * secundum x iacet, ut omnes domus */
        statua_structor_gleba(f->s, f->materia + TINCTA_FOLIA + (s32)(
            _fors(f->semen, q + I) * 2.99f), _ad(f, lata * (2.0f
            * _fors(f->semen, q + II) - 1.0f), y, -radius * 0.4f),
            stereometria_vector(r, r * 0.85f, 0.15f), 0.6f, f->semen
            + q);
    }
}

interior vacuum
_cupressum (
    constans Forma* f,
               f32  altitudo)
{
    f32 r = altitudo * (0.1f + 0.03f * _fors(f->semen, I));
    f32 inclinatio = 0.25f * (_fors(f->semen, II) - 0.5f);
    f32 y0 = 0.45f;
    s32 k;

    statua_structor_tubus(f->s, f->materia + TINCTA_CORTEX, _ad(f, 0.0f,
        -0.6f, 0.0f), 0.17f, _ad(f, 0.0f, 0.9f, 0.0f), 0.14f, VI, 0.0f,
        1.0f, FALSUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        hic_manens constans f32 PARTES[V] = { 0.0f, 0.16f, 0.42f, 0.74f,
            1.0f };
        hic_manens constans f32 RADII[V] = { 0.45f, 1.0f, 0.92f, 0.52f,
            0.0f };

        statua_structor_tubus(f->s, f->materia + TINCTA_CUPRESSUS,
            _ad(f, inclinatio * PARTES[k], y0 + (altitudo - y0)
            * PARTES[k], 0.0f), r * RADII[k], _ad(f, inclinatio
            * PARTES[k + I], y0 + (altitudo - y0) * PARTES[k + I],
            0.0f), r * RADII[k + I], VII, 0.0f, 1.0f, FALSUM);
    }
}

interior vacuum
_puteum (
    constans Forma* f,
               f32  radius)
{
    s32 k;

    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 a = DUO_PI * (f32)k / 10.0f;
        f32 b = DUO_PI * (f32)(k + I) / 10.0f;
        f32 c_a = (f32)cos(a);
        f32 s_a = (f32)sin(a);
        f32 c_b = (f32)cos(b);
        f32 s_b = (f32)sin(b);
        f32 r = radius * 0.97f;
        f32 i = radius * 0.68f;
        StereometriaVector medium = _ad(f, (c_a + c_b) * 0.41f * radius,
            0.3f, (s_a + s_b) * 0.41f * radius);

        _quadrangulum(f, TINCTA_LAPIS, _ad(f, r * c_a, -0.3f, r * s_a),
            _ad(f, r * c_b, -0.3f, r * s_b), _ad(f, r * c_b, 0.95f, r
            * s_b), _ad(f, r * c_a, 0.95f, r * s_a), medium);
        _quadrangulum(f, TINCTA_LAPIS, _ad(f, r * c_a, 0.95f, r * s_a),
            _ad(f, r * c_b, 0.95f, r * s_b), _ad(f, i * c_b, 0.95f, i
            * s_b), _ad(f, i * c_a, 0.95f, i * s_a), medium);
        _quadrangulum(f, TINCTA_LAPIS, _ad(f, i * c_a, 0.1f, i * s_a),
            _ad(f, i * c_b, 0.1f, i * s_b), _ad(f, i * c_b, 0.95f, i
            * s_b), _ad(f, i * c_a, 0.95f, i * s_a), medium);
        statua_structor_triangulum(f->s, f->materia + TINCTA_AQUA,
            _ad(f, 0.0f, 0.3f, 0.0f), _ad(f, i * c_a, 0.3f, i * s_a),
            _ad(f, i * c_b, 0.3f, i * s_b), _ad(f, 0.0f, -1.0f, 0.0f),
            NIHIL);
    }
    /* postes et trabs, situla pendens */
    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * radius * 0.82f;

        _capsa(f, TINCTA_LIGNUM, t - 0.08f, t + 0.08f, 0.9f, 2.7f,
            -0.08f, 0.08f);
    }
    _capsa(f, TINCTA_LIGNUM, -radius * 1.05f, radius * 1.05f, 2.6f,
        2.78f, -0.09f, 0.09f);
    statua_structor_tubus(f->s, f->materia + TINCTA_FUNIS, _ad(f, 0.0f,
        1.5f, 0.0f), 0.02f, _ad(f, 0.0f, 2.62f, 0.0f), 0.02f, IV, 0.0f,
        1.0f, FALSUM);
    statua_structor_tubus(f->s, f->materia + TINCTA_LIGNUM, _ad(f, 0.0f,
        1.2f, 0.0f), 0.15f, _ad(f, 0.0f, 1.55f, 0.0f), 0.19f, VII, 0.0f,
        1.0f, VERUM);
}

/* punctum funis pendentis: catena fere parabola */
interior StereometriaVector
_in_fune (
    StereometriaVector a,
    StereometriaVector b,
                   f32 u)
{
    redde stereometria_vector(a.x + (b.x - a.x) * u, a.y + (b.y - a.y)
        * u - 0.28f * 4.0f * u * (1.0f - u), a.z + (b.z - a.z) * u);
}

interior vacuum
_lintea (
         constans Forma* f,
    constans OppidumRes* e)
{
    StereometriaVector a = f->pes;
    StereometriaVector b = stereometria_vector(_f(e->finis_x),
        _f(e->finis_y), _f(e->finis_z));
    f32 l = stereometria_longitudo(stereometria_vector(b.x - a.x,
        b.y - a.y, b.z - a.z));
    f32 u = 0.4f + 0.3f * _fors(f->semen, I);
    s32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        statua_structor_tubus(f->s, f->materia + TINCTA_FUNIS,
            _in_fune(a, b, (f32)k / 6.0f), 0.018f, _in_fune(a, b, (f32)(k
            + I) / 6.0f), 0.018f, III, 0.0f, 1.0f, FALSUM);
    }
    per (k = ZEPHYRUM; k < X; k++)
    {
        i32 q     = (i32)k * V + X;
        f32 lata  = 0.45f + 0.6f * _fors(f->semen, q);
        f32 longa = 0.6f + 0.75f * _fors(f->semen, q + I);
        /* ventus lenis: imum paulum a fune declinat */
        f32 ventus = 0.12f * (_fors(f->semen, q + II) - 0.3f);
        s32 color = TINCTA_LINTEUM + (_fors(f->semen, q + III) < 0.55f
            ? ZEPHYRUM : I + (s32)(_fors(f->semen, q + IV) * 2.99f));
        StereometriaVector p;
        StereometriaVector r;
        StereometriaVector p_imum;
        StereometriaVector r_imum;

        si (u + lata > l - 0.35f)
        {
            frange;
        }
        p       = _in_fune(a, b, u / l);
        r       = _in_fune(a, b, (u + lata) / l);
        p_imum  = stereometria_vector(p.x + f->t_x * ventus, p.y
            - longa, p.z + f->t_z * ventus);
        r_imum  = stereometria_vector(r.x + f->t_x * ventus, r.y
            - longa, r.z + f->t_z * ventus);
        _quadrangulum(f, color, p, r, r_imum, p_imum,
            stereometria_vector(p.x - f->t_x, p.y, p.z - f->t_z));
        u += lata + 0.08f + 0.3f * _fors(f->semen, q + V);
    }
}

s32
oppidum_supellectilis_colores (
    StatuaStructor* s)
{
    hic_manens constans f32 COLORES[TINCTAE][III] = {
        { 186.0f, 104.0f, 66.0f }, { 204.0f, 132.0f, 90.0f },
        { 74.0f, 54.0f, 40.0f },
        { 92.0f, 126.0f, 58.0f }, { 74.0f, 108.0f, 56.0f },
        { 118.0f, 142.0f, 76.0f },
        { 200.0f, 62.0f, 54.0f }, { 226.0f, 138.0f, 152.0f },
        { 238.0f, 224.0f, 196.0f },
        { 196.0f, 176.0f, 144.0f },
        { 126.0f, 94.0f, 64.0f },
        { 104.0f, 80.0f, 60.0f },
        { 208.0f, 172.0f, 122.0f },
        { 52.0f, 78.0f, 50.0f },
        { 176.0f, 160.0f, 128.0f },
        { 46.0f, 66.0f, 74.0f },
        { 240.0f, 234.0f, 220.0f }, { 196.0f, 100.0f, 84.0f },
        { 126.0f, 154.0f, 178.0f }, { 224.0f, 190.0f, 112.0f }
    };
    s32 prima = -I;
    s32 k;

    per (k = ZEPHYRUM; k < TINCTAE; k++)
    {
        s32 m = statua_structor_materia(s, COLORES[k][ZEPHYRUM],
            COLORES[k][I], COLORES[k][II], k >= TINCTA_LINTEUM);

        si (m < ZEPHYRUM)
        {
            redde -I;
        }
        prima = k == ZEPHYRUM ? m : prima;
        (vacuum)statua_structor_materia_ubique(s, m, VERUM);
    }
    redde prima;
}

vacuum
oppidum_rem_pingere (
         StatuaStructor* pictura,
                    s32  materia,
         StatuaStructor* gressus,
    constans OppidumRes* e)
{
    Forma f;
      f32 semi;
      f32 radius;

    si (!pictura || !e || materia < ZEPHYRUM)
    {
        redde;
    }
    f.s        = pictura;
    f.materia  = materia;
    f.pes      = stereometria_vector(_f(e->x), _f(e->y), _f(e->z));
    f.d_x      = (f32)e->d_x / (f32)OPPIDUM_RETIS_DIRECTIO;
    f.d_z      = (f32)e->d_z / (f32)OPPIDUM_RETIS_DIRECTIO;
    f.t_x      = -f.d_z;
    f.t_z      = f.d_x;
    f.semen    = e->semen;
    semi       = _f(e->semi);
    radius     = _f(e->radius);
    commutatio (e->genus)
    {
        casus OPPIDUM_RES_OLLA:
            _ollam(&f, radius);
            frange;
        casus OPPIDUM_RES_SCAMNUM:
            _scamnum(&f, semi, radius, _f(e->altitudo));
            frange;
        casus OPPIDUM_RES_STRUES:
            _struem(&f, semi, radius);
            frange;
        casus OPPIDUM_RES_HEDERA:
            _hederam(&f, semi, radius, _f(e->altitudo));
            frange;
        casus OPPIDUM_RES_CUPRESSUS:
            _cupressum(&f, _f(e->altitudo));
            frange;
        casus OPPIDUM_RES_PUTEUS:
            _puteum(&f, radius);
            frange;
        ordinarius:
            /* lintea secundum viam a vento moventur */
            f.t_x  = f.d_x;
            f.t_z  = f.d_z;
            _lintea(&f, e);
            frange;
    }
    si (   gressus && e->genus != OPPIDUM_RES_HEDERA && e->genus
        != OPPIDUM_RES_LINTEA)
    {
        f.s        = gressus;
        f.materia  = ZEPHYRUM;
        _capsa(&f, ZEPHYRUM, -semi, semi, -0.3f, e->genus
            == OPPIDUM_RES_CUPRESSUS ? 3.0f : _f(e->altitudo), -radius,
            radius);
    }
}
