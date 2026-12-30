/* vorago_regio.c - vide vorago_regio.h */

#include "vorago_regio.h"
#include "fauces_pictura.h"
#include "imago_typus.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI               3.14159265f
#define TEXTURAE_LATUS   CXXVIII    /* pixela */
#define PRATI_TEGULA     7.0f       /* metra */
#define SOLI_DIMIDIUM    90.0f
#define ARBORES          CXL
/* lapides strati, pixela */
#define LAPIS_LATUS      XVI
#define IUNCTURA         II

nomen Statua* (*Cinctor) (
    Piscina* piscina,
       Sors* sors,
        f32  campus_radius);

nomen structura {
        f32 solum[III];
        f32 siccum[III];          /* quantum strepitus addat */
        b32 strata;               /* lapides, non terra */
        i32 caespites;
        f32 virides[III][III];
        i32 florum;
        f32 flores[III][III];
    Cinctor cingere;
        b32 saxea;                /* os putei: lapis, non herba */
} Regio;

hic_manens constans FaucesStratum SAXA[] = {
    { 0.0f, 188.0f, 170.0f, 136.0f }, { 0.09f, 152.0f, 134.0f, 104.0f },
    { 0.35f, 128.0f, 108.0f, 82.0f }, { 0.75f, 98.0f, 80.0f, 62.0f },
    { 1.2f, 70.0f, 56.0f, 44.0f }, { 1.8f, 44.0f, 35.0f, 29.0f },
    { 2.5f, 23.0f, 19.0f, 17.0f }, { 3.4f, 9.0f, 8.0f, 8.0f },
    { 8.0f, 0.0f, 0.0f, 0.0f }
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

/* lux lapidis strati: ordines alternis dimidio lapide moti */
interior f32
_strata_lucem (
    i32 x,
    i32 y)
{
    i32 ordo   = y / LAPIS_LATUS;
    i32 motus  = ordo % II ? LAPIS_LATUS / II : ZEPHYRUM;
    i32 u      = (x + motus) % TEXTURAE_LATUS;
    i32 tonus  = (u / LAPIS_LATUS * VII + ordo * XI) % V;

    si (u % LAPIS_LATUS < IUNCTURA || y % LAPIS_LATUS < IUNCTURA)
    {
        redde 0.62f;
    }
    redde 0.9f + 0.05f * (f32)tonus;
}

/* solum et quae in eo crescunt */
interior Statua*
_solum_finire (
    StatuaStructor* s)
{
    Statua* statua = statua_structor_finire(s);
       i32  k;

    si (!statua)
    {
        redde NIHIL;
    }
    fauces_solum_aperire(statua);
    per (k = ZEPHYRUM; k < statua->materiarum; k++)
    {
        statua->materiae[k].sine_umbra = VERUM;
    }
    redde statua;
}

interior vacuum
_quadrum_addere (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus)
{
    statua_structor_triangulum(s, materia, a, b, c, intus, NIHIL);
    statua_structor_triangulum(s, materia, a, c, d, intus, NIHIL);
}


/* ==================================================
 * Pratum
 * ================================================== */

/* strepitus lenis qui in margine texturae se iungit */
interior f32
_strepitus (
    constans f32* retis,
             i32  cellae,
             f32  x,
             f32  y)
{
    i32 a   = (i32)x;
    i32 b   = (i32)y;
    f32 s   = x - (f32)a;
    f32 t   = y - (f32)b;
    i32 an  = (a + I) % cellae;
    i32 bn  = (b + I) % cellae;
    f32 altera;
    f32 prior;

    a %= cellae;
    b %= cellae;
    s = s * s * (3.0f - 2.0f * s);
    t = t * t * (3.0f - 2.0f * t);
    prior    = retis[b * XXXII + a] * (1.0f - s)
        + retis[b * XXXII + an] * s;
    altera  = retis[bn * XXXII + a] * (1.0f - s)
        + retis[bn * XXXII + an] * s;
    redde prior * (1.0f - t) + altera * t;
}

interior b32
_texturam_struere (
           Piscina* piscina,
              Sors* sors,
    constans Regio* regio,
             Imago* imago)
{
    f32 retia[III][XXXII * XXXII];
    i32 k;
    i32 x;
    i32 y;

    per (k = ZEPHYRUM; k < III * XXXII * XXXII; k++)
    {
        retia[k / (XXXII * XXXII)][k % (XXXII * XXXII)]
            = sors_f32(sors);
    }
    imago->latitudo = TEXTURAE_LATUS;
    imago->altitudo = TEXTURAE_LATUS;
    imago->pixela    = (i8*)piscina_allocare(piscina,
        TEXTURAE_LATUS * TEXTURAE_LATUS * IV);
    si (!imago->pixela)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < TEXTURAE_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < TEXTURAE_LATUS; x++)
        {
            f32 u = (f32)x / (f32)TEXTURAE_LATUS;
            f32 w = (f32)y / (f32)TEXTURAE_LATUS;
            f32 lata = _strepitus(retia[ZEPHYRUM], IV, u * 4.0f,
                w * 4.0f);
            f32 media = _strepitus(retia[I], XII, u * 12.0f,
                w * 12.0f);
            f32 parva = _strepitus(retia[II], XXXII, u * 32.0f,
                w * 32.0f);
            f32  sicca  = lata * 0.6f + media * 0.4f;
            f32  lux    = 0.86f + 0.14f * media + 0.12f * parva;
             i8* p      = imago->pixela + (y * TEXTURAE_LATUS + x)
                 * IV;
             i32 k;

            si (regio->strata)
            {
                lux *= _strata_lucem(x, y);
            }
            per (k = ZEPHYRUM; k < III; k++)
            {
                p[k] = (i8)((regio->solum[k] + regio->siccum[k] * sicca)
                    * lux);
            }
            p[III] = 255u;
        }
    }
    redde VERUM;
}

interior Statua*
_solum_struere (
           Piscina* piscina,
              Sors* sors,
    constans Regio* regio)
{
        StatuaStructor* s = statua_structor_creare(piscina);
                 Imago  imago;
                   s32  materia;
                   f32  d      = SOLI_DIMIDIUM;
    StereometriaVector  infra  = _v(0.0f, -10.0f, 0.0f);

    si (!_texturam_struere(piscina, sors, regio, &imago))
    {
        redde NIHIL;
    }
    materia = statua_structor_materia_texturae(s, &imago);
    (vacuum)statua_structor_materiam_proicere(s, materia,
        PRATI_TEGULA);
    si (!regio->strata)
    {
        (vacuum)statua_structor_materiam_miscere(s, materia, 3.7f);
    }
    _quadrum_addere(s, materia, _v(-d, 0.0f, -d), _v(d, 0.0f, -d),
        _v(d, 0.0f, d), _v(-d, 0.0f, d), infra);
    redde _solum_finire(s);
}

interior vacuum
_locum_ducere (
    Sors* sors,
     f32  minimus,
     f32  maximus,
     f32* x,
     f32* z)
{
    f32 angulus  = sors_f32(sors) * 2.0f * PI;
    f32 t        = sors_f32(sors);
    f32 r        = (f32)sqrt((f64)(minimus * minimus
        + t * (maximus * maximus - minimus * minimus)));

    *x = r * (f32)cos((f64)angulus);
    *z = r * (f32)sin((f64)angulus);
}

/* laminae tres per caespitem */
interior vacuum
_caespitem_addere (
    StatuaStructor* s,
               s32  materia,
              Sors* sors)
{
    f32 x;
    f32 z;
    f32 altitudo;
    i32 k;

    _locum_ducere(sors, 0.0f, 40.0f, &x, &z);
    altitudo = 0.10f + sors_f32(sors) * 0.12f;
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 angulus  = sors_f32(sors) * 2.0f * PI;
        f32 iter_x   = (f32)cos((f64)angulus) * 0.045f;
        f32 iter_z   = (f32)sin((f64)angulus) * 0.045f;
        f32 flexus   = altitudo * 24.0f;

        statua_structor_triangulum(s, materia,
            _v(x - iter_x, 0.0f, z - iter_z),
            _v(x + iter_x, 0.0f, z + iter_z),
            _v(x + iter_z * flexus, altitudo, z - iter_x * flexus),
            _v(x - iter_z, -1.0f, z + iter_x), NIHIL);
    }
}

interior Statua*
_herbas_struere (
           Piscina* piscina,
              Sors* sors,
    constans Regio* regio)
{
     StatuaStructor* s = statua_structor_creare(piscina);
                s32  viridis[III];
                s32  flos[III];
                i32  k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        viridis[k] = statua_structor_materia(s,
            regio->virides[k][ZEPHYRUM],
            regio->virides[k][I], regio->virides[k][II], VERUM);
        flos[k] = statua_structor_materia(s, regio->flores[k][ZEPHYRUM],
            regio->flores[k][I], regio->flores[k][II], VERUM);
    }
    per (k = ZEPHYRUM; k < regio->caespites; k++)
    {
        _caespitem_addere(s, viridis[k % III], sors);
    }
    per (k = ZEPHYRUM; k < regio->florum; k++)
    {
        f32 x;
        f32 z;
        f32 y;
        f32 d;

        _locum_ducere(sors, 0.0f, 40.0f, &x, &z);
        y = 0.09f + sors_f32(sors) * 0.07f;
        d = 0.035f + sors_f32(sors) * 0.025f;
        _quadrum_addere(s, flos[k % VII % III], _v(x - d, y, z),
            _v(x, y, z - d), _v(x + d, y, z), _v(x, y, z + d),
            _v(x, -1.0f, z));
    }
    redde _solum_finire(s);
}

/* abietes circa pratum: finem campi monstrant */
interior Statua*
_silvam_struere (
    Piscina* piscina,
       Sors* sors,
        f32  campus_radius)
{
     StatuaStructor* s = statua_structor_creare(piscina);
                s32  truncus = statua_structor_materia(s, 98.0f, 72.0f,
                    52.0f, FALSUM);
                s32 coma[III];
                i32 k;
                i32 j;

    coma[ZEPHYRUM] = statua_structor_materia(s, 58.0f, 104.0f, 66.0f,
        FALSUM);
    coma[I] = statua_structor_materia(s, 74.0f, 118.0f, 62.0f,
        FALSUM);
    coma[II] = statua_structor_materia(s, 48.0f, 92.0f, 70.0f,
        FALSUM);
    per (k = ZEPHYRUM; k < ARBORES; k++)
    {
        f32 x;
        f32 z;
        f32 h;

        _locum_ducere(sors, campus_radius + 6.0f, 62.0f, &x, &z);
        h = 4.0f + sors_f32(sors) * 4.0f;
        statua_structor_tubus(s, truncus, _v(x, 0.0f, z), h * 0.045f,
            _v(x, h * 0.3f, z), h * 0.035f, VI, 0.0f, 1.0f, FALSUM);
        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 y = h * (0.18f + 0.24f * (f32)j);

            statua_structor_tubus(s, coma[(k + j) % III], _v(x, y, z),
                h * (0.27f - 0.07f * (f32)j), _v(x, y + h * 0.36f, z),
                0.0f, IX, 0.0f, 1.0f, FALSUM);
        }
    }
    redde statua_structor_finire(s);
}

/* murus humilis e saxis, porta nulla */
interior vacuum
_murum_addere (
    StatuaStructor* s,
              Sors* sors,
               f32  radius)
{
    s32 saxum[III];
    i32 lapides = (i32)(radius * 2.0f * PI / 0.62f);
    i32 k;

    saxum[ZEPHYRUM]  = statua_structor_materia(s, 150.0f, 146.0f,
        136.0f, FALSUM);
    saxum[I]         = statua_structor_materia(s, 132.0f, 130.0f,
        124.0f, FALSUM);
    saxum[II]        = statua_structor_materia(s, 166.0f, 158.0f,
        142.0f, FALSUM);
    per (k = ZEPHYRUM; k < lapides * II; k++)
    {
        f32 angulus  = ((f32)k + (k < lapides ? 0.0f : 0.5f)) * 2.0f
            * PI / (f32)lapides;
        f32 d        = 0.34f + sors_f32(sors) * 0.08f;

        statua_structor_gleba(s, saxum[k % VII % III],
            _v(radius * (f32)cos((f64)angulus),
            k < lapides ? 0.2f : 0.52f,
            radius * (f32)sin((f64)angulus)), _v(d, 0.26f, d), 0.35f,
            k + I);
    }
}

/* pomarium: murus, post eum arbores similes */
interior Statua*
_pomarium_cingere (
    Piscina* piscina,
       Sors* sors,
        f32  campus_radius)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  truncus = statua_structor_materia(s, 112.0f, 84.0f,
                   62.0f, FALSUM);
               s32 coma[III];
               i32 k;
               i32 j;

    coma[ZEPHYRUM]  = statua_structor_materia(s, 92.0f, 138.0f, 62.0f,
        FALSUM);
    coma[I]         = statua_structor_materia(s, 112.0f, 154.0f, 68.0f,
        FALSUM);
    coma[II]        = statua_structor_materia(s, 78.0f, 124.0f, 60.0f,
        FALSUM);
    _murum_addere(s, sors, campus_radius + 2.0f);
    per (k = ZEPHYRUM; k < ARBORES * III / IV; k++)
    {
        f32 x;
        f32 z;
        f32 h;

        _locum_ducere(sors, campus_radius + 6.0f, 60.0f, &x, &z);
        h = 0.9f + sors_f32(sors) * 0.6f;
        statua_structor_tubus(s, truncus, _v(x, 0.0f, z), h * 0.2f,
            _v(x, h * 1.7f, z), h * 0.12f, VI, 0.0f, 1.0f, FALSUM);
        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 a = sors_f32(sors) * 2.0f * PI;
            f32 d = j == ZEPHYRUM ? 0.0f : h * 0.7f;

            statua_structor_gleba(s, coma[(k + j) % III],
                _v(x + d * (f32)cos((f64)a), h * (2.3f - 0.1f * (f32)j),
                z + d * (f32)sin((f64)a)), stereometria_scalare(
                _v(1.1f, 0.85f, 1.1f), j == ZEPHYRUM ? h : h * 0.75f),
                0.3f, k * III + j);
        }
    }
    redde statua_structor_finire(s);
}

/* ovile: saepes viva, post eam arbores rotundae */
interior Statua*
_ovile_cingere (
    Piscina* piscina,
       Sors* sors,
        f32  campus_radius)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               f32  radius  = campus_radius + 2.4f;
               i32  dumi    = (i32)(radius * 2.0f * PI / 0.9f);
               s32  truncus = statua_structor_materia(s, 104.0f, 82.0f,
                   62.0f, FALSUM);
               s32 coma[III];
               i32 k;

    coma[ZEPHYRUM]  = statua_structor_materia(s, 66.0f, 112.0f, 56.0f,
        FALSUM);
    coma[I]         = statua_structor_materia(s, 82.0f, 126.0f, 60.0f,
        FALSUM);
    coma[II]        = statua_structor_materia(s, 56.0f, 98.0f, 54.0f,
        FALSUM);
    per (k = ZEPHYRUM; k < dumi; k++)
    {
        f32 angulus  = (f32)k * 2.0f * PI / (f32)dumi;
        f32 h        = 0.75f + sors_f32(sors) * 0.3f;

        statua_structor_gleba(s, coma[k * V % VII % III],
            _v(radius * (f32)cos((f64)angulus), h * 0.6f,
            radius * (f32)sin((f64)angulus)), _v(0.8f, h, 0.8f), 0.3f,
            k + I);
    }
    per (k = ZEPHYRUM; k < ARBORES / III; k++)
    {
        f32 x;
        f32 z;
        f32 h;

        _locum_ducere(sors, campus_radius + 7.0f, 62.0f, &x, &z);
        h = 2.2f + sors_f32(sors) * 1.8f;
        statua_structor_tubus(s, truncus, _v(x, 0.0f, z), h * 0.12f,
            _v(x, h, z), h * 0.08f, VI, 0.0f, 1.0f, FALSUM);
        statua_structor_gleba(s, coma[k % III], _v(x, h * 1.5f, z),
            _v(h * 0.75f, h * 0.7f, h * 0.75f), 0.25f, k + M);
    }
    redde statua_structor_finire(s);
}


/* punctum domus: @u secundum frontem, @p introrsum a fronte */
nomen structura {
    f32 x;
    f32 z;
    f32 cosinus;
    f32 sinus;
} Locus;

interior StereometriaVector
_in_loco (
    constans Locus* l,
               f32  u,
               f32  y,
               f32  p)
{
    /* frons ad medium campi spectat */
    redde _v(l->x - l->sinus * u + l->cosinus * p, y,
        l->z + l->cosinus * u + l->sinus * p);
}

/* paries, tectum, fenestrae: @l medium frontis */
interior vacuum
_domum_addere (
    StatuaStructor* s,
    constans Locus* l,
               s32  paries,
               s32  tectum,
               s32  fenestra,
               f32  latitudo,
               f32  altitudo,
               f32  profunditas)
{
    StereometriaVector intus = _in_loco(l, 0.0f, altitudo * 0.5f,
        profunditas * 0.5f);
                   f32 u       = latitudo * 0.5f;
                   f32 culmen  = altitudo + profunditas * 0.42f;
                   f32 m       = profunditas * 0.5f;
                   f32 e       = 0.35f;
                   i32 k;

    _quadrum_addere(s, paries, _in_loco(l, -u, 0.0f, 0.0f),
        _in_loco(l, u, 0.0f, 0.0f), _in_loco(l, u, altitudo, 0.0f),
        _in_loco(l, -u, altitudo, 0.0f), intus);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 w = k ? u : -u;

        _quadrum_addere(s, paries, _in_loco(l, w, 0.0f, 0.0f),
            _in_loco(l, w, 0.0f, profunditas), _in_loco(l, w, altitudo,
            profunditas), _in_loco(l, w, altitudo, 0.0f), intus);
        statua_structor_triangulum(s, paries, _in_loco(l, w, altitudo,
            0.0f), _in_loco(l, w, altitudo, profunditas),
            _in_loco(l, w, culmen, m), intus, NIHIL);
        _quadrum_addere(s, tectum, _in_loco(l, -u - e, altitudo - 0.2f,
            k ? -e : profunditas + e), _in_loco(l, u + e,
            altitudo - 0.2f, k ? -e : profunditas + e),
            _in_loco(l, u + e, culmen + 0.1f, m), _in_loco(l, -u - e,
            culmen + 0.1f, m), intus);
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 w = k == IV ? 0.0f : (k & I ? 0.55f : -0.55f) * u;
        f32 y = k == IV ? 0.0f : k & II ? altitudo * 0.62f
            : altitudo * 0.22f;
        f32 h = k == IV ? altitudo * 0.42f : altitudo * 0.2f;
        f32 d = k == IV ? 0.5f : 0.4f;

        _quadrum_addere(s, fenestra, _in_loco(l, w - d, y, -0.03f),
            _in_loco(l, w + d, y, -0.03f), _in_loco(l, w + d, y + h,
            -0.03f), _in_loco(l, w - d, y + h, -0.03f), intus);
    }
}

/* forum: domus circum, aliquot post eas */
interior Statua*
_forum_cingere (
    Piscina* piscina,
       Sors* sors,
        f32  campus_radius)
{
    hic_manens constans f32 PARIETES[IV][III] = {
        { 232.0f, 216.0f, 184.0f }, { 214.0f, 172.0f, 130.0f },
        { 206.0f, 206.0f, 196.0f }, { 226.0f, 194.0f, 148.0f }
    };
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  parietes[IV];
               s32  tecta[II];
               s32  fenestra = statua_structor_materia(s, 74.0f, 62.0f,
                   56.0f, FALSUM);
               i32 ordo;
               i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        parietes[k] = statua_structor_materia(s, PARIETES[k][ZEPHYRUM],
            PARIETES[k][I], PARIETES[k][II], FALSUM);
    }
    tecta[ZEPHYRUM] = statua_structor_materia(s, 176.0f, 88.0f, 62.0f,
        VERUM);
    tecta[I] = statua_structor_materia(s, 152.0f, 78.0f, 60.0f, VERUM);
    per (ordo = ZEPHYRUM; ordo < II; ordo++)
    {
        f32 radius  = campus_radius + 3.5f + 11.0f * (f32)ordo;
        i32 domus   = (i32)(radius * 2.0f * PI / 6.6f);

        per (k = ZEPHYRUM; k < domus; k++)
        {
            f32 angulus = ((f32)k + 0.3f * (f32)ordo) * 2.0f * PI
                / (f32)domus;
              f32 latitudo = 5.2f + sors_f32(sors) * 1.0f;
              f32 altitudo = 3.4f + sors_f32(sors) * 2.0f;
            Locus l;

            l.cosinus  = (f32)cos((f64)angulus);
            l.sinus    = (f32)sin((f64)angulus);
            l.x        = l.cosinus * radius;
            l.z        = l.sinus * radius;
            _domum_addere(s, &l, parietes[(k * III + ordo) % IV],
                tecta[k % II], fenestra, latitudo, altitudo, 5.0f);
        }
    }
    redde statua_structor_finire(s);
}

/* moles recta cuius frons ad medium campi spectat, summum clarius */
interior vacuum
_gradum_addere (
    StatuaStructor* s,
    constans Locus* l,
               s32  latera,
               s32  summum,
               f32  latitudo,
               f32  altitudo,
               f32  profunditas)
{
    StereometriaVector intus = _in_loco(l, 0.0f, altitudo * 0.5f,
        profunditas * 0.5f);
                   f32 u = latitudo * 0.5f;
                   i32 k;

    _quadrum_addere(s, latera, _in_loco(l, -u, 0.0f, 0.0f),
        _in_loco(l, u, 0.0f, 0.0f), _in_loco(l, u, altitudo, 0.0f),
        _in_loco(l, -u, altitudo, 0.0f), intus);
    _quadrum_addere(s, summum, _in_loco(l, -u, altitudo, 0.0f),
        _in_loco(l, u, altitudo, 0.0f), _in_loco(l, u, altitudo,
        profunditas), _in_loco(l, -u, altitudo, profunditas), intus);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 w = k ? u : -u;

        _quadrum_addere(s, latera, _in_loco(l, w, 0.0f, 0.0f),
            _in_loco(l, w, 0.0f, profunditas), _in_loco(l, w, altitudo,
            profunditas), _in_loco(l, w, altitudo, 0.0f), intus);
    }
}

/* lapicidina: rupes caesa, gradus tres, dumi in summo */
interior Statua*
_lapicidinam_cingere (
    Piscina* piscina,
       Sors* sors,
        f32  campus_radius)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  latera[III];
               s32  summum = statua_structor_materia(s, 224.0f, 206.0f,
                   168.0f, FALSUM);
               s32 dumus = statua_structor_materia(s, 112.0f, 132.0f,
                   72.0f, FALSUM);
               i32 ordo;
               i32 k;

    latera[ZEPHYRUM]  = statua_structor_materia(s, 206.0f, 184.0f,
        142.0f, FALSUM);
    latera[I]         = statua_structor_materia(s, 192.0f, 168.0f,
        126.0f, FALSUM);
    latera[II]        = statua_structor_materia(s, 214.0f, 196.0f,
        158.0f, FALSUM);
    per (ordo = ZEPHYRUM; ordo < III; ordo++)
    {
        f32 radius = campus_radius + 2.5f + 3.6f * (f32)ordo;
        i32 partes = (i32)(radius * 2.0f * PI / 3.1f);

        per (k = ZEPHYRUM; k < partes; k++)
        {
            f32 angulus = ((f32)k + 0.4f * (f32)ordo) * 2.0f * PI
                / (f32)partes;
            Locus l;

            l.cosinus  = (f32)cos((f64)angulus);
            l.sinus    = (f32)sin((f64)angulus);
            l.x        = l.cosinus * (radius + sors_f32(sors) * 0.7f);
            l.z        = l.sinus * (radius + sors_f32(sors) * 0.7f);
            _gradum_addere(s, &l, latera[(k * V + ordo) % VII % III],
                summum, 3.9f, 1.5f + 1.7f * (f32)ordo
                + sors_f32(sors) * 0.6f, ordo == II ? 30.0f : 6.0f);
            si (ordo == II && k % III == ZEPHYRUM)
            {
                statua_structor_gleba(s, dumus, _in_loco(&l, 0.0f, 5.4f,
                    2.0f + sors_f32(sors) * 5.0f), _v(0.9f, 0.7f, 0.9f),
                    0.35f, k);
            }
        }
    }
    redde statua_structor_finire(s);
}


/* ==================================================
 * Species
 * ================================================== */

/* ordine VoragoAspectus */
hic_manens constans Regio REGIONES[VORAGO_ASPECTUS_NUMERUS] = {
    {
        { 80.0f, 128.0f, 54.0f }, { 48.0f, 20.0f, 16.0f }, FALSUM,
        4200u,
        { { 98.0f, 150.0f, 58.0f }, { 126.0f, 168.0f, 70.0f },
            { 82.0f, 132.0f, 54.0f } },
        DCC,
        { { 250.0f, 246.0f, 236.0f }, { 250.0f, 206.0f, 66.0f },
            { 184.0f, 132.0f, 214.0f } },
        _silvam_struere, FALSUM
    },
    {
        { 92.0f, 126.0f, 50.0f }, { 58.0f, 26.0f, 14.0f }, FALSUM,
        3400u,
        { { 116.0f, 152.0f, 58.0f }, { 142.0f, 166.0f, 70.0f },
            { 96.0f, 134.0f, 52.0f } },
        CCCL,
        { { 250.0f, 226.0f, 232.0f }, { 252.0f, 248.0f, 240.0f },
            { 240.0f, 178.0f, 60.0f } },
        _pomarium_cingere, FALSUM
    },
    {
        { 86.0f, 134.0f, 62.0f }, { 40.0f, 22.0f, 18.0f }, FALSUM,
        3000u,
        { { 106.0f, 156.0f, 68.0f }, { 122.0f, 166.0f, 78.0f },
            { 92.0f, 140.0f, 62.0f } },
        D,
        { { 252.0f, 250.0f, 244.0f }, { 252.0f, 220.0f, 70.0f },
            { 250.0f, 250.0f, 250.0f } },
        _ovile_cingere, FALSUM
    },
    {
        { 166.0f, 150.0f, 124.0f }, { 22.0f, 18.0f, 14.0f }, VERUM,
        ZEPHYRUM,
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f } },
        ZEPHYRUM,
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f } },
        _forum_cingere, VERUM
    },
    {
        { 196.0f, 176.0f, 134.0f }, { 28.0f, 24.0f, 20.0f }, FALSUM,
        CCC,
        { { 156.0f, 156.0f, 92.0f }, { 170.0f, 164.0f, 104.0f },
            { 138.0f, 142.0f, 82.0f } },
        ZEPHYRUM,
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f } },
        _lapicidinam_cingere, VERUM
    },
    {
        { 112.0f, 132.0f, 66.0f }, { 52.0f, 30.0f, 20.0f }, FALSUM,
        3600u,
        { { 128.0f, 152.0f, 70.0f }, { 154.0f, 166.0f, 84.0f },
            { 104.0f, 136.0f, 62.0f } },
        CCC,
        { { 196.0f, 150.0f, 206.0f }, { 250.0f, 246.0f, 236.0f },
            { 236.0f, 206.0f, 92.0f } },
        _silvam_struere, VERUM
    },
    {
        { 150.0f, 138.0f, 98.0f }, { 34.0f, 30.0f, 22.0f }, FALSUM,
        1600u,
        { { 134.0f, 148.0f, 76.0f }, { 158.0f, 162.0f, 92.0f },
            { 116.0f, 134.0f, 66.0f } },
        ZEPHYRUM,
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f } },
        _silvam_struere, VERUM
    }
};

b32
vorago_regionem_struere (
    constans VoragoCampus* campus,
              VoragoRegio* r,
                  Piscina* piscina)
{
    constans Regio* regio = &REGIONES[campus->aspectus];
              Sors  sors;

    sors_seminare(&sors, XXIII, ZEPHYRUM);
    r->solum     = _solum_struere(piscina, &sors, regio);
    r->herbae    = regio->caespites + regio->florum > ZEPHYRUM
        ? _herbas_struere(piscina, &sors, regio) : NIHIL;
    r->puteus    = fauces_puteum_struere(piscina, regio->saxea ? SAXA
        : NIHIL, regio->saxea ? (i32)(magnitudo(SAXA)
        / magnitudo(SAXA[ZEPHYRUM])) : ZEPHYRUM);
    r->cinctura  = regio->cingere(piscina, &sors, campus->radius);
    redde r->solum && r->puteus && r->cinctura && (r->herbae
        || regio->caespites + regio->florum == ZEPHYRUM);
}
