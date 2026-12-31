/* oppidum_munia_statua.c - vide oppidum_munia_statua.h */
#include "oppidum_munia_statua.h"
#include "fixus.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define RIVUS_FORMAE    149u
#define DUO_PI          6.2831853f
#define PI              3.1415927f

#define TEGULA_LAPIDIS  3.0f
#define TEGULA_LIGNI    1.6f

/* furnus */
#define FRONS_FURNI     0.36f      /* ante parietem */
#define FOCUS           0.98f      /* altitudo foci */
#define ORIS_SEMI       0.48f
#define ORIS_IMPOSTA    1.28f
#define ARCUS_PARTES    VIII
#define FURNI_SUMMUM    2.30f

/* mensa */
#define MENSAE_SUMMUM   1.02f
#define APERTURAE_SEMI  0.66f
#define APERTURAE_CAPUT 2.28f
#define VELI_PARTES     VIII

enumeratio {
    FONS_NULLUS = 0,
    FONS_LAPIS,
    FONS_LIGNUM,
    FONTIUM
};

enumeratio {
    TINCTA_LAPIS = 0,
    TINCTA_LAPIS_OBSCURUS,
    TINCTA_LAPIS_CLARUS,
    TINCTA_LATER,          /* III */
    TINCTA_LIGNUM = 6,
    TINCTA_LIGNUM_VETUS,
    TINCTA_CORTEX,
    TINCTA_SECTUM,
    TINCTA_FERRUM,
    TINCTA_FUNIS,
    TINCTA_AQUA,
    TINCTA_HUMOR,
    TINCTA_ATRUM,
    TINCTA_FULIGO,         /* II */
    TINCTA_CINIS = 17,
    TINCTA_PRUNA,          /* II */
    TINCTA_SACCUS = 20,    /* II */
    TINCTA_FARINA = 22,
    TINCTA_PANIS,          /* III */
    TINCTA_VELUM = 26,     /* II, utrimque */
    TINCTA_FERRUM_CLARUM = 28,
    TINCTA_CARBO,
    TINCTA_FRONDES,        /* II */
    TINCTA_FICTILE = 32,
    TINCTA_LUMEN,
    TINCTA_FAENUM = 34,    /* II */
    TINCTA_FIMUS = 36,
    TINCTAE = 37
};

nomen structura {
    s32 fons;
    f32 color[III];
} Tinctura;

/* axes partis: t secundum parietem, d foras; pes in pariete ipso (d =
 * 0) aut, in area, in medio partis */
nomen structura {
        StatuaStructor* s;
                   s32  materia;
    StereometriaVector  pes;
                   f32  t_x;
                   f32  t_z;
                   f32  d_x;
                   f32  d_z;
                   i32  semen;
                   f32  vis;        /* 0 .. I */
                   s32  locus;      /* MUNIA_PISTRINUM ... */
} Forma;

hic_manens constans MuniaForma FORMAE[MUNIA_PARTIUM] = {
    /* semi, profunditas, altitudo */
    { LXIV, CXXVIII, 200 },      /* caput putei */
    { XLIV, XXXVI, XL },         /* alveus */
    { XIV, XXVIII, XXXII },      /* situla */
    { LVI, XXVIII, 192 },        /* furnus */
    { XLVIII, XXVIII, 240 },     /* mensa, cum velo et signo */
    { XL, XXIV, XX },            /* panes */
    { IV, LVIII, LXIV },         /* signum */
    { XXXVI, XXVIII, LXXV },     /* ligna */
    { XXX, XXVIII, LXIV },       /* sacci */
    { XIV, XX, X },              /* cinis */
    { XL, IV, C },               /* fuligo */
    { LX, XL, II },              /* humor */
    { XX, XX, C },               /* fumus */
    { LII, XXVIII, 192 },        /* fornax */
    { XXVIII, XXVIII, 240 },     /* incus, cum armis et signo */
    { XVI, XXVIII, XL },         /* lacus */
    { XXX, XXVIII, XXXII },      /* carbones */
    { XXX, VI, 150 },            /* arma */
    { XLII, XXVIII, 240 },       /* dolia, cum signo */
    { LVI, XXVIII, 170 },        /* mensula et sellae, cum lucerna */
    { XVI, XVI, XX },            /* pocula */
    { VI, XII, XXX },            /* lucerna */
    { 320, 512, 75 },            /* saepes: chors tota */
    { 96, 192, 260 },            /* meta */
    { 60, 90, 130 },             /* gallinarium */
    { XLVIII, 80, 45 },          /* fimus */
    { 90, 90, 90 }               /* carrus */
};

constans MuniaForma*
oppidum_munia_formae (vacuum)
{
    redde FORMAE;
}


/* ==================================================
 * Formae simplices
 * ================================================== */

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)MUNIA_UNITAS;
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
     StereometriaVector  a,
     StereometriaVector  b,
     StereometriaVector  c,
     StereometriaVector  d,
     StereometriaVector  intus)
{
    statua_structor_triangulum(f->s, f->materia + color, a, b, c, intus,
        NIHIL);
    statua_structor_triangulum(f->s, f->materia + color, a, c, d, intus,
        NIHIL);
}

/* capsa cuius summum aliam profunditatem habere potest */
interior vacuum
_cuneus (
    constans Forma* f,
               s32  color,
               f32  t0,
               f32  t1,
               f32  y0,
               f32  y1,
               f32  d0,
               f32  d1,
               f32  d1_summum)
{
    StereometriaVector p[VIII];
    StereometriaVector intus = _ad(f, (t0 + t1) * 0.5f, y0 + (y1 - y0)
        * 0.4f, d0 + (d1 - d0) * 0.3f);
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        s32 q = k & III;

        p[k] = _ad(f, q == I || q == II ? t1 : t0, k < IV ? y0 : y1, q
            < II ? d0 : k < IV ? d1 : d1_summum);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 j = (k + I) & III;

        _quadrangulum(f, color, p[k], p[j], p[j + IV], p[k + IV],
            intus);
    }
    _quadrangulum(f, color, p[IV], p[V], p[VI], p[VII], intus);
    _quadrangulum(f, color, p[ZEPHYRUM], p[I], p[II], p[III], intus);
}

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
    _cuneus(f, color, t0, t1, y0, y1, d0, d1, d1);
}

/* planum ad viam spectans */
interior vacuum
_tabula (
    constans Forma* f,
               s32  color,
               f32  t0,
               f32  t1,
               f32  y0,
               f32  y1,
               f32  d)
{
    _quadrangulum(f, color, _ad(f, t0, y0, d), _ad(f, t1, y0, d), _ad(f,
        t1, y1, d), _ad(f, t0, y1, d), _ad(f, (t0 + t1) * 0.5f, (y0
        + y1) * 0.5f, d - 1.0f));
}

interior vacuum
_tubus (
    constans Forma* f,
               s32  color,
               f32  t0,
               f32  y0,
               f32  d0,
               f32  r0,
               f32  t1,
               f32  y1,
               f32  d1,
               f32  r1,
               i32  latera,
               b32  clausus)
{
    statua_structor_tubus(f->s, f->materia + color, _ad(f, t0, y0, d0),
        r0, _ad(f, t1, y1, d1), r1, latera, 0.0f, 1.0f, clausus);
}

/* semiaxes secundum axes partis: facies oppidi fere axes mundi
 * sequuntur */
interior vacuum
_gleba (
    constans Forma* f,
               s32  color,
               f32  t,
               f32  y,
               f32  d,
               f32  r_t,
               f32  r_y,
               f32  r_d,
               f32  asperitas,
               i32  semen)
{
    f32 c = (f32)fabs(f->t_x);
    f32 q = (f32)fabs(f->t_z);

    statua_structor_gleba(f->s, f->materia + color, _ad(f, t, y, d),
        stereometria_vector(r_t * c + r_d * q, r_y, r_d * c + r_t * q),
        asperitas, semen);
}

/* anulus: tambour lapideum inter radios duos */
interior vacuum
_anulus (
    constans Forma* f,
               s32  color,
               s32  color_alter,
               s32  latera,
               f32  r_foras,
               f32  r_intus,
               f32  y0,
               f32  y1,
               f32  gyrus)
{
    s32 k;

    per (k = ZEPHYRUM; k < latera; k++)
    {
        f32 a    = DUO_PI * ((f32)k + gyrus) / (f32)latera;
        f32 b    = DUO_PI * ((f32)k + I + gyrus) / (f32)latera;
        f32 c_a  = (f32)cos(a);
        f32 s_a  = (f32)sin(a);
        f32 c_b  = (f32)cos(b);
        f32 s_b  = (f32)sin(b);
        f32 r    = (r_foras + r_intus) * 0.25f;
        s32 c    = k & I ? color_alter : color;
        StereometriaVector medium = _ad(f, (c_a + c_b) * r, (y0 + y1)
            * 0.5f, (s_a + s_b) * r);

        _quadrangulum(f, c, _ad(f, r_foras * c_a, y0, r_foras * s_a),
            _ad(f, r_foras * c_b, y0, r_foras * s_b), _ad(f, r_foras
            * c_b, y1, r_foras * s_b), _ad(f, r_foras * c_a, y1, r_foras
            * s_a), medium);
        _quadrangulum(f, c, _ad(f, r_foras * c_a, y1, r_foras * s_a),
            _ad(f, r_foras * c_b, y1, r_foras * s_b), _ad(f, r_intus
            * c_b, y1, r_intus * s_b), _ad(f, r_intus * c_a, y1, r_intus
            * s_a), medium);
        si (r_intus > 0.0f)
        {
            _quadrangulum(f, c, _ad(f, r_intus * c_a, y0, r_intus
                * s_a), _ad(f, r_intus * c_b, y0, r_intus * s_b), _ad(f,
                r_intus * c_b, y1, r_intus * s_b), _ad(f, r_intus * c_a,
                y1, r_intus * s_a), medium);
        }
    }
}

/* discus planus sursum spectans */
interior vacuum
_discus (
    constans Forma* f,
               s32  color,
               f32  t,
               f32  y,
               f32  d,
               f32  r_t,
               f32  r_d,
               f32  asperitas,
               i32  index)
{
    s32 k;

    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 a    = DUO_PI * (f32)k / 10.0f;
        f32 b    = DUO_PI * (f32)(k + I) / 10.0f;
        f32 q_a  = 1.0f - asperitas * _fors(f->semen, index + (i32)k);
        f32 q_b = 1.0f - asperitas * _fors(f->semen, index + (i32)((k
            + I) % X));

        statua_structor_triangulum(f->s, f->materia + color, _ad(f, t,
            y, d), _ad(f, t + r_t * q_a * (f32)cos(a), y, d + r_d * q_a
            * (f32)sin(a)), _ad(f, t + r_t * q_b * (f32)cos(b), y, d
            + r_d * q_b * (f32)sin(b)), _ad(f, t, y - 1.0f, d), NIHIL);
    }
}


/* ==================================================
 * Puteus
 * ================================================== */

interior vacuum
_situla (
    constans Forma* f,
               f32  t,
               f32  y,
               f32  d,
               b32  plena)
{
    s32 k;

    _tubus(f, TINCTA_LIGNUM, t, y, d, 0.15f, t, y + 0.34f, d, 0.19f, X,
        FALSUM);
    _tubus(f, TINCTA_FERRUM, t, y + 0.05f, d, 0.162f, t, y + 0.09f, d,
        0.167f, X, FALSUM);
    _tubus(f, TINCTA_FERRUM, t, y + 0.25f, d, 0.186f, t, y + 0.29f, d,
        0.19f, X, FALSUM);
    _discus(f, plena ? TINCTA_AQUA : TINCTA_ATRUM, t, y + 0.28f, d,
        0.178f, 0.178f, 0.0f, ZEPHYRUM);
    /* ansa */
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 a = PI * (f32)k / 6.0f;
        f32 b = PI * (f32)(k + I) / 6.0f;

        _tubus(f, TINCTA_FERRUM, t + 0.185f * (f32)cos(a), y + 0.31f
            + 0.2f * (f32)sin(a), d, 0.012f, t + 0.185f * (f32)cos(b), y
            + 0.31f + 0.2f * (f32)sin(b), d, 0.012f, IV, FALSUM);
    }
}

/* os putei lapideum, arcus ferreus cum trochlea; situla et funes
 * moventur (oppidum_puteum_mobilem_struere) */
interior vacuum
_caput_putei (
    constans Forma* f)
{
    s32 k;

    _anulus(f, TINCTA_LAPIS_OBSCURUS, TINCTA_LAPIS_OBSCURUS, X, 1.0f,
        0.6f, -0.4f, 0.14f, 0.0f);
    _anulus(f, TINCTA_LAPIS, TINCTA_LAPIS_CLARUS, VIII, 0.84f, 0.6f,
        0.14f, 0.5f, 0.0f);
    _anulus(f, TINCTA_LAPIS_CLARUS, TINCTA_LAPIS, VIII, 0.835f, 0.6f,
        0.5f, 0.86f, 0.5f);
    /* labrum prominens */
    _anulus(f, TINCTA_LAPIS_CLARUS, TINCTA_LAPIS_CLARUS, XVI, 0.92f,
        0.58f, 0.86f, 1.02f, 0.0f);
    _discus(f, TINCTA_AQUA, 0.0f, 0.3f, 0.0f, 0.62f, 0.62f, 0.0f,
        ZEPHYRUM);
    /* arcus: crura duo, deinde semicirculus */
    per (k = -I; k <= I; k += II)
    {
        _tubus(f, TINCTA_FERRUM, 0.75f * (f32)k, 0.95f, 0.0f, 0.035f,
            0.75f * (f32)k, 2.2f, 0.0f, 0.035f, VI, FALSUM);
        _tubus(f, TINCTA_FERRUM, 0.75f * (f32)k, 1.02f, 0.0f, 0.075f,
            0.75f * (f32)k, 1.08f, 0.0f, 0.06f, VIII, VERUM);
    }
    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 a = PI * (f32)k / 10.0f;
        f32 b = PI * (f32)(k + I) / 10.0f;

        _tubus(f, TINCTA_FERRUM, 0.75f * (f32)cos(a), 2.2f + 0.7f
            * (f32)sin(a), 0.0f, 0.035f, 0.75f * (f32)cos(b), 2.2f
            + 0.7f * (f32)sin(b), 0.0f, 0.035f, VI, FALSUM);
    }
    _gleba(f, TINCTA_FERRUM, 0.0f, 3.02f, 0.0f, 0.07f, 0.12f, 0.07f,
        0.0f, I);
    /* trochlea: rota in plano (y, d) */
    _tubus(f, TINCTA_FERRUM, 0.0f, 2.62f, 0.0f, 0.015f, 0.0f, 2.9f,
        0.0f, 0.015f, IV, FALSUM);
    _tubus(f, TINCTA_LIGNUM_VETUS, -0.04f, 2.55f, 0.0f, 0.16f, 0.04f,
        2.55f, 0.0f, 0.16f, XII, VERUM);
    _tubus(f, TINCTA_LIGNUM_VETUS, 0.04f, 2.55f, 0.0f, 0.16f, -0.04f,
        2.55f, 0.0f, 0.16f, XII, VERUM);
}

/* pars eius quam quiescens nemo tenet: a trochlea ad labrum */
interior vacuum
_retinaculum (
    constans Forma* f)
{
    s32 k;

    _tubus(f, TINCTA_FUNIS, 0.0f, OPPIDUM_PUTEI_TROCHLEA, 0.165f, 0.02f,
        0.0f, 1.04f, 0.74f, 0.02f, V, FALSUM);
    /* funis residuus in labro */
    per (k = ZEPHYRUM; k < III; k++)
    {
        s32 i;
        f32 r = 0.13f - 0.02f * (f32)k;

        per (i = ZEPHYRUM; i < VIII; i++)
        {
            f32 a = DUO_PI * (f32)i / 8.0f;
            f32 b = DUO_PI * (f32)(i + I) / 8.0f;

            _tubus(f, TINCTA_FUNIS, r * (f32)cos(a), 1.04f + 0.035f
                * (f32)k, 0.75f + r * (f32)sin(a), 0.022f, r
                * (f32)cos(b), 1.04f + 0.035f * (f32)k, 0.75f + r
                * (f32)sin(b), 0.022f, IV, FALSUM);
        }
    }
}

interior vacuum
_alveus (
    constans Forma* f)
{
    f32 t = 0.68f;
    f32 d = 0.28f;

    _capsa(f, TINCTA_LAPIS, -t, t, -0.4f, 0.2f, -d, d);
    _capsa(f, TINCTA_LAPIS_CLARUS, -t, t, 0.2f, 0.6f, -d, -d + 0.1f);
    _capsa(f, TINCTA_LAPIS_CLARUS, -t, t, 0.2f, 0.6f, d - 0.1f, d);
    _capsa(f, TINCTA_LAPIS_CLARUS, -t, -t + 0.12f, 0.2f, 0.6f, -d
        + 0.1f, d - 0.1f);
    _capsa(f, TINCTA_LAPIS_CLARUS, t - 0.12f, t, 0.2f, 0.6f, -d + 0.1f,
        d - 0.1f);
    _quadrangulum(f, TINCTA_AQUA, _ad(f, -t + 0.1f, 0.5f, -d + 0.08f),
        _ad(f, t - 0.1f, 0.5f, -d + 0.08f), _ad(f, t - 0.1f, 0.5f, d
        - 0.08f), _ad(f, -t + 0.1f, 0.5f, d - 0.08f), _ad(f, 0.0f,
        -1.0f, 0.0f));
}


/* ==================================================
 * Pistrinum
 * ================================================== */

/* altitudo arcus oris in t */
interior f32
_os (
    f32 t)
{
    f32 u = t / ORIS_SEMI;

    redde ORIS_IMPOSTA + ORIS_SEMI * (f32)sqrt(u * u < 1.0f ? 1.0f - u
        * u : 0.0f);
}

interior vacuum
_furnus (
    constans Forma* f)
{
                   f32 semi   = 0.875f;
                   f32 d      = FRONS_FURNI;
    StereometriaVector intus  = _ad(f, 0.0f, 1.5f, -4.0f);
                   s32 k;

    /* podium cum recessu lignorum */
    _capsa(f, TINCTA_LAPIS, -semi, semi, -0.6f, FOCUS - 0.1f, 0.0f, d);
    _tabula(f, TINCTA_ATRUM, -0.4f, 0.4f, 0.06f, 0.62f, d + 0.006f);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 t = k < IV ? -0.29f + 0.19f * (f32)k : -0.19f + 0.19f
            * (f32)(k - IV);
        f32 y = k < IV ? 0.15f : 0.31f;

        _tubus(f, TINCTA_CORTEX, t, y, 0.1f, 0.085f, t, y, d + 0.03f,
            0.085f, VII, FALSUM);
        _tubus(f, TINCTA_SECTUM, t, y, d + 0.01f, 0.083f, t, y, d
            + 0.032f, 0.08f, VII, VERUM);
    }
    /* focus prominens */
    _capsa(f, TINCTA_LAPIS_CLARUS, -semi - 0.02f, semi + 0.02f, FOCUS
        - 0.1f, FOCUS, 0.0f, 0.4375f);
    /* paries circa os */
    _capsa(f, TINCTA_LAPIS_CLARUS, -semi, -ORIS_SEMI, FOCUS,
        FURNI_SUMMUM, 0.0f, d);
    _capsa(f, TINCTA_LAPIS_CLARUS, ORIS_SEMI, semi, FOCUS, FURNI_SUMMUM,
        0.0f, d);
    per (k = ZEPHYRUM; k < ARCUS_PARTES; k++)
    {
        f32 t0 = -ORIS_SEMI * (f32)cos(PI * (f32)k / (f32)ARCUS_PARTES);
        f32 t1 = -ORIS_SEMI * (f32)cos(PI * (f32)(k + I)
            / (f32)ARCUS_PARTES);

        _quadrangulum(f, TINCTA_LAPIS_CLARUS, _ad(f, t0, _os(t0), d),
            _ad(f, t1, _os(t1), d), _ad(f, t1, FURNI_SUMMUM, d), _ad(f,
            t0, FURNI_SUMMUM, d), intus);
        /* intrados: ab ore ipso videtur, ergo 'intus' supra */
        _quadrangulum(f, TINCTA_FULIGO + I, _ad(f, t0, _os(t0), d),
            _ad(f, t1, _os(t1), d), _ad(f, t1, _os(t1), 0.02f), _ad(f,
            t0, _os(t0), 0.02f), _ad(f, (t0 + t1) * 1.5f, _os(t0)
            + 3.0f, 0.2f));
        /* fundus ater */
        _quadrangulum(f, TINCTA_ATRUM, _ad(f, t0, FOCUS, 0.03f), _ad(f,
            t1, FOCUS, 0.03f), _ad(f, t1, _os(t1), 0.03f), _ad(f, t0,
            _os(t0), 0.03f), intus);
    }
    /* genae oris fuligine nigrae */
    per (k = -I; k <= I; k += II)
    {
        f32 t = (ORIS_SEMI - 0.004f) * (f32)k;

        _quadrangulum(f, TINCTA_FULIGO + I, _ad(f, t, FOCUS, d), _ad(f,
            t, ORIS_IMPOSTA, d), _ad(f, t, ORIS_IMPOSTA, 0.03f), _ad(f,
            t, FOCUS, 0.03f), _ad(f, t * 2.0f, FOCUS, 0.2f));
    }
    /* cunei e latere, alternis coloribus */
    per (k = -I; k <= XI; k++)
    {
        /* extra semicirculum: incumbae */
                       f32 a      = PI * (f32)k / 11.0f;
                       f32 b      = PI * (f32)(k + I) / 11.0f;
                       f32 r      = ORIS_SEMI - 0.01f;
                       f32 q      = ORIS_SEMI + 0.2f;
                       s32 color  = TINCTA_LATER + (k + III) % III;
        StereometriaVector p[IV];
        StereometriaVector medium;
                       s32 i;

        si (k < ZEPHYRUM || k == XI)
        {
            f32 l = k < ZEPHYRUM ? I : -I;

            _capsa(f, TINCTA_LATER + I, l > 0.0f ? r : -q, l > 0.0f ? q
                : -r, FOCUS, ORIS_IMPOSTA - 0.01f, d - 0.05f, d
                + 0.045f);
            perge;
        }
        a += 0.012f;
        b -= 0.012f;
        p[ZEPHYRUM]  = _ad(f, r * (f32)cos(a), ORIS_IMPOSTA + r
            * (f32)sin(a), d + 0.045f);
        p[I]         = _ad(f, r * (f32)cos(b), ORIS_IMPOSTA + r
            * (f32)sin(b), d + 0.045f);
        p[II]        = _ad(f, q * (f32)cos(b), ORIS_IMPOSTA + q
            * (f32)sin(b), d + 0.045f);
        p[III]       = _ad(f, q * (f32)cos(a), ORIS_IMPOSTA + q
            * (f32)sin(a), d + 0.045f);
        medium       = _ad(f, (r + q) * 0.5f * (f32)cos((a + b)
            * 0.5f), ORIS_IMPOSTA + (r + q) * 0.5f * (f32)sin((a + b)
            * 0.5f), d - 0.02f);
        _quadrangulum(f, color, p[ZEPHYRUM], p[I], p[II], p[III],
            medium);
        per (i = ZEPHYRUM; i < IV; i++)
        {
                           s32 j = (i + I) & III;
            StereometriaVector u = p[i];
            StereometriaVector v = p[j];

            u.x -= f->d_x * 0.06f;
            u.z -= f->d_z * 0.06f;
            v.x -= f->d_x * 0.06f;
            v.z -= f->d_z * 0.06f;
            _quadrangulum(f, color, p[i], p[j], v, u, medium);
        }
    }
    /* prunae in fundo */
    per (k = ZEPHYRUM; k < V; k++)
    {
        _gleba(f, TINCTA_PRUNA + (k & I), -0.24f + 0.12f * (f32)k, FOCUS
            + 0.04f, 0.09f, 0.08f, 0.05f + 0.03f * _fors(f->semen, (i32)
            k), 0.05f, 0.5f, f->semen + (i32)k);
    }
    /* tectum breve quod in parietem redit */
    _capsa(f, TINCTA_LAPIS, -semi, semi, FURNI_SUMMUM, FURNI_SUMMUM
        + 0.08f, 0.0f, 0.4f);
    _cuneus(f, TINCTA_LAPIS_CLARUS, -semi + 0.08f, semi - 0.08f,
        FURNI_SUMMUM + 0.08f, 3.0f, 0.0f, 0.34f, 0.05f);
}

/* macula inaequalis supra os, in fronte et in tecto brevi */
interior vacuum
_fuligo (
    constans Forma* f)
{
    f32 alta = 0.12f + 0.32f * f->vis;
    f32 imum = ORIS_IMPOSTA + ORIS_SEMI + 0.2f;
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 t0  = -0.52f + 0.13f * (f32)k;
        f32 t1  = t0 + 0.13f;
        f32 u0  = 1.0f - (t0 / 0.56f) * (t0 / 0.56f);
        f32 u1  = 1.0f - (t1 / 0.56f) * (t1 / 0.56f);
        f32 a   = _fors(f->semen, XX + (i32)k);
        f32 b   = _fors(f->semen, XXI + (i32)k);
        f32 y0  = imum - 0.22f * (1.0f - u0);
        f32 y1  = imum - 0.22f * (1.0f - u1);
        f32 s0  = 2.42f + (0.12f + alta) * u0 * (0.6f + 0.5f * a);
        f32 s1  = 2.42f + (0.12f + alta) * u1 * (0.6f + 0.5f * b);

        _quadrangulum(f, TINCTA_FULIGO, _ad(f, t0, y0, FRONS_FURNI
            + 0.006f), _ad(f, t1, y1, FRONS_FURNI + 0.006f), _ad(f, t1,
            FURNI_SUMMUM, FRONS_FURNI + 0.006f), _ad(f, t0,
            FURNI_SUMMUM, FRONS_FURNI + 0.006f), _ad(f, t0, y0, -2.0f));
        si (k > ZEPHYRUM && k < VII)
        {
            _tabula(f, TINCTA_FULIGO, t0, t1, FURNI_SUMMUM,
                FURNI_SUMMUM + 0.08f, 0.404f);
        }
        /* clivus: d = 0.34 - 0.29 * (y - 2.38) / 0.62 */
        _quadrangulum(f, TINCTA_FULIGO, _ad(f, t0, 2.385f, 0.346f),
            _ad(f, t1, 2.385f, 0.346f), _ad(f, t1, s1, 0.352f - 0.4677f
            * (s1 - 2.38f)), _ad(f, t0, s0, 0.352f - 0.4677f * (s0
            - 2.38f)), _ad(f, t0, 1.0f, -2.0f));
    }
}

/* apertura tabernae: podium, tabula lapidea, umbra intus, velum */
interior vacuum
_mensa (
    constans Forma* f)
{
    s32 k;

    _capsa(f, TINCTA_LAPIS, -0.72f, 0.72f, -0.6f, MENSAE_SUMMUM - 0.11f,
        0.0f, 0.28f);
    _capsa(f, TINCTA_LAPIS_CLARUS, -0.75f, 0.75f, MENSAE_SUMMUM - 0.11f,
        MENSAE_SUMMUM, 0.0f, 0.4375f);
    _tabula(f, TINCTA_ATRUM, -APERTURAE_SEMI, APERTURAE_SEMI,
        MENSAE_SUMMUM, APERTURAE_CAPUT, 0.05f);
    /* postes et limen superum */
    _capsa(f, TINCTA_LAPIS_CLARUS, -APERTURAE_SEMI - 0.14f,
        -APERTURAE_SEMI, MENSAE_SUMMUM, APERTURAE_CAPUT, 0.0f, 0.12f);
    _capsa(f, TINCTA_LAPIS_CLARUS, APERTURAE_SEMI, APERTURAE_SEMI
        + 0.14f, MENSAE_SUMMUM, APERTURAE_CAPUT, 0.0f, 0.12f);
    _capsa(f, TINCTA_LIGNUM_VETUS, -APERTURAE_SEMI - 0.2f,
        APERTURAE_SEMI + 0.2f, APERTURAE_CAPUT, APERTURAE_CAPUT + 0.2f,
        0.0f, 0.14f);
    /* pluteus intus */
    _capsa(f, TINCTA_LIGNUM, -APERTURAE_SEMI, APERTURAE_SEMI, 1.62f,
        1.66f, 0.05f, 0.17f);
    /* velum virgatum, ora pendente */
    per (k = ZEPHYRUM; k < VELI_PARTES; k++)
    {
                       f32 lata = 1.8f / (f32)VELI_PARTES;
                       f32 t0 = -0.9f + lata * (f32)k;
                       f32 t1 = t0 + lata;
                       s32 c = TINCTA_VELUM + (k & I);
        StereometriaVector intus = _ad(f, (t0 + t1) * 0.5f, 0.0f, 0.0f);

        _quadrangulum(f, c, _ad(f, t0, 2.86f, 0.03f), _ad(f, t1, 2.86f,
            0.03f), _ad(f, t1, 2.46f, 0.82f), _ad(f, t0, 2.46f, 0.82f),
            intus);
        _quadrangulum(f, c, _ad(f, t0, 2.46f, 0.82f), _ad(f, t1, 2.46f,
            0.82f), _ad(f, t1, 2.33f, 0.83f), _ad(f, t0, 2.33f, 0.83f),
            intus);
    }
    per (k = -I; k <= I; k += II)
    {
        _tubus(f, TINCTA_FERRUM, 0.88f * (f32)k, 2.3f, 0.02f, 0.016f,
            0.88f * (f32)k, 2.43f, 0.79f, 0.016f, V, FALSUM);
    }
}

interior vacuum
_panis (
    constans Forma* f,
               f32  t,
               f32  y,
               f32  d,
               i32  q)
{
    f32 r      = _fors(f->semen, q);
    s32 color  = TINCTA_PANIS + (s32)(_fors(f->semen, q + I) * 2.99f);

    si (r < 0.6f)
    {
        /* rotundus */
        _gleba(f, color, t, y + 0.07f, d, 0.115f, 0.085f, 0.115f, 0.12f,
            f->semen + q);
    }
    alioquin
    {
        _gleba(f, color, t, y + 0.06f, d, 0.08f, 0.07f, 0.17f, 0.1f,
            f->semen + q);
    }
}

/* in mensa et in pluteo */
interior vacuum
_panes (
    constans Forma* f)
{
    s32 n = III + (s32)(f->vis * 3.99f);
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        _panis(f, -0.58f + 1.16f * ((f32)k + 0.5f) / (f32)n,
            MENSAE_SUMMUM, 0.27f + 0.05f * _fors(f->semen, XL + (i32)k),
            (i32)k * III + L);
    }
    per (k = ZEPHYRUM; k < n - I; k++)
    {
        _gleba(f, TINCTA_PANIS + k % III, -0.52f + 1.04f * ((f32)k
            + 0.5f) / (f32)(n - I), 1.73f, 0.12f, 0.1f, 0.08f, 0.06f,
            0.12f, f->semen + (i32)k + LXX);
    }
}

/* solea equi, crura deorsum; in plano parietis, aut (transversa) in
 * plano ad viam directo */
interior vacuum
_solea (
    constans Forma* f,
               s32  color,
               f32  t,
               f32  y,
               f32  d,
               f32  r,
               f32  crassa,
               b32  transversa)
{
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 a = PI * (-0.32f + 1.64f * (f32)k / 8.0f);
        f32 b = PI * (-0.32f + 1.64f * (f32)(k + I) / 8.0f);
        f32 p = r * 0.86f * (f32)cos(a);
        f32 q = r * 0.86f * (f32)cos(b);

        _tubus(f, color, transversa ? t : t + p, y + r * (f32)sin(a),
            transversa ? d + p : d, crassa, transversa ? t : t + q, y
            + r * (f32)sin(b), transversa ? d + q : d, crassa, V,
            VERUM);
    }
}

/* ramus laureus suspensus: hic vinum venditur */
interior vacuum
_frondes (
    constans Forma* f)
{
    s32 k;

    _tubus(f, TINCTA_FUNIS, 0.0f, 3.3f, 0.53f, 0.05f, 0.0f, 3.46f,
        0.53f, 0.035f, VI, VERUM);
    per (k = ZEPHYRUM; k < XVIII; k++)
    {
        i32 q = (i32)k * III + LX;
        f32 a = DUO_PI * (f32)k * 0.382f;
        f32 u = (f32)k / 17.0f;
        f32 r = 0.06f + 0.17f * (f32)sin(PI * (0.15f + 0.8f * u));

        _gleba(f, TINCTA_FRONDES + (k & I), r * (f32)cos(a), 3.34f
            - 0.5f * u, 0.53f + r * (f32)sin(a), 0.075f + 0.03f
            * _fors(f->semen, q), 0.13f, 0.075f + 0.03f
            * _fors(f->semen, q + I), 0.3f, f->semen + q);
    }
}

/* bracchium ferreum: panis, solea, aut ramus */
interior vacuum
_signum (
    constans Forma* f)
{
    s32 k;

    _tubus(f, TINCTA_FERRUM, 0.0f, 3.66f, 0.0f, 0.025f, 0.0f, 3.66f,
        0.95f, 0.025f, VI, VERUM);
    _tubus(f, TINCTA_FERRUM, 0.0f, 3.3f, 0.0f, 0.018f, 0.0f, 3.65f,
        0.4f, 0.018f, V, FALSUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 d = 0.3f + 0.46f * (f32)k;

        _tubus(f, TINCTA_FERRUM, 0.0f, 3.5f, d, 0.01f, 0.0f, 3.66f, d,
            0.01f, IV, FALSUM);
    }
    si (f->locus == MUNIA_TABERNA)
    {
        _frondes(f);
        redde;
    }
    _capsa(f, TINCTA_LIGNUM_VETUS, -0.035f, 0.035f, 2.98f, 3.52f, 0.2f,
        0.86f);
    si (f->locus == MUNIA_FERRARIA)
    {
        _solea(f, TINCTA_FERRUM_CLARUM, 0.05f, 3.24f, 0.53f, 0.17f,
            0.032f, VERUM);
        _solea(f, TINCTA_FERRUM_CLARUM, -0.05f, 3.24f, 0.53f, 0.17f,
            0.032f, VERUM);
        redde;
    }
    per (k = -I; k <= I; k += II)
    {
        s32 i;

        _gleba(f, TINCTA_PANIS + I, 0.03f * (f32)k, 3.25f, 0.53f, 0.05f,
            0.14f, 0.24f, 0.0f, VII);
        /* incisurae */
        per (i = -I; i <= I; i++)
        {
            _gleba(f, TINCTA_PANIS + II, 0.066f * (f32)k, 3.25f, 0.53f
                + 0.11f * (f32)i, 0.02f, 0.075f, 0.02f, 0.0f, VII);
        }
    }
}

interior vacuum
_ligna (
    constans Forma* f)
{
    s32 ordines = II + (s32)(f->vis * 2.99f);
    s32 ordo;
    s32 k;

    per (ordo = ZEPHYRUM; ordo < ordines; ordo++)
    {
        s32 n = IV - (ordo & I);

        per (k = ZEPHYRUM; k < n; k++)
        {
            i32 q = (i32)(ordo * X + k);
            f32 r = 0.115f + 0.02f * _fors(f->semen, q + XX);
            f32 t = ((f32)k - (f32)(n - I) * 0.5f) * 0.25f;
            f32 y = 0.12f + 0.215f * (f32)ordo;
            f32 d = 0.36f + 0.07f * _fors(f->semen, q + LX);

            _tubus(f, TINCTA_CORTEX, t, y, 0.01f, r, t, y, d, r, VII,
                FALSUM);
            /* sectum a cortice ipso incipit: nec rima nec facies
             * fere eadem, quae procul vacillent */
            _tubus(f, TINCTA_SECTUM, t, y, d, r, t, y, d + 0.018f, r
                * 0.86f, VII, VERUM);
        }
    }
    per (k = -I; k <= I; k += II)
    {
        _capsa(f, TINCTA_LIGNUM_VETUS, 0.52f * (f32)k - 0.03f, 0.52f
            * (f32)k + 0.03f, -0.2f, 0.16f + 0.23f * (f32)ordines,
            0.18f, 0.25f);
    }
}

interior vacuum
_saccus (
    constans Forma* f,
               f32  t,
               f32  d,
               f32  alta,
               i32  q,
               b32  apertus)
{
    s32 color = TINCTA_SACCUS + (_fors(f->semen, q) < 0.5f ? ZEPHYRUM
        : I);
    f32 n = (_fors(f->semen, q + I) - 0.5f) * 0.06f;

    _tubus(f, color, t, -0.05f, d, 0.19f, t, alta * 0.3f, d, 0.215f, X,
        FALSUM);
    _tubus(f, color, t, alta * 0.3f, d, 0.215f, t + n, alta * 0.75f, d,
        0.185f, X, FALSUM);
    si (apertus)
    {
        _tubus(f, color, t + n, alta * 0.75f, d, 0.185f, t + n, alta
            * 0.84f, d, 0.205f, X, FALSUM);
        _discus(f, TINCTA_FARINA, t + n, alta * 0.8f, d, 0.19f, 0.19f,
            0.0f, ZEPHYRUM);
        _gleba(f, TINCTA_FARINA, t + n, alta * 0.8f, d, 0.13f, 0.06f,
            0.13f, 0.2f, q);
        redde;
    }
    _tubus(f, color, t + n, alta * 0.75f, d, 0.185f, t + n, alta * 0.9f,
        d, 0.05f, X, FALSUM);
    _tubus(f, TINCTA_FUNIS, t + n, alta * 0.88f, d, 0.06f, t + n, alta
        * 0.92f, d, 0.06f, VII, FALSUM);
    _tubus(f, color, t + n, alta * 0.91f, d, 0.05f, t + n, alta, d,
        0.1f, VII, VERUM);
}

interior vacuum
_sacci (
    constans Forma* f)
{
    b32 dexter = _fors(f->semen, I) < 0.5f;

    _saccus(f, dexter ? 0.235f : -0.235f, 0.22f, 0.86f, X, FALSUM);
    _saccus(f, dexter ? -0.235f : 0.235f, 0.22f, 0.74f, XX, f->vis
        > 0.55f);
    /* farina sparsa */
    _discus(f, TINCTA_FARINA, dexter ? -0.2f : 0.2f, 0.015f, 0.42f,
        0.16f, 0.09f, 0.55f, XXX);
}

interior vacuum
_cinis (
    constans Forma* f)
{
    /* acervus humilis, vertice paulum moto */
    f32 alta = 0.07f + 0.07f * f->vis;

    _tubus(f, TINCTA_CINIS, 0.0f, 0.0f, 0.0f, 0.2f, 0.02f, alta * 0.7f,
        0.01f, 0.11f, IX, FALSUM);
    _tubus(f, TINCTA_CINIS, 0.02f, alta * 0.7f, 0.01f, 0.11f, 0.03f,
        alta, 0.0f, 0.03f, IX, VERUM);
    _discus(f, TINCTA_CINIS, 0.03f, 0.012f, 0.03f, 0.3f, 0.2f, 0.5f, X);
}

interior vacuum
_humor (
    constans Forma* f)
{
    s32 n = II + (s32)(f->vis * 2.99f);
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 a = PI * (0.15f + 0.7f * ((f32)k + 0.6f * _fors(f->semen,
            (i32)k)) / (f32)n);
        f32 r = 1.2f + 0.2f * _fors(f->semen, X + (i32)k);

        /* pes huius partis ante medium putei iacet */
        _discus(f, TINCTA_HUMOR, r * (f32)cos(a), 0.012f + 0.003f
            * (f32)k, r * (f32)sin(a) - 0.625f, 0.2f + 0.25f
            * _fors(f->semen, XX + (i32)k), 0.14f + 0.12f
            * _fors(f->semen, XXX + (i32)k), 0.4f, XL + (i32)k * XII);
    }
}


/* ==================================================
 * Ferraria
 * ================================================== */

/* focus apertus inter pilas latericias, fumarium supra */
interior vacuum
_fornax (
    constans Forma* f)
{
    f32 semi = 0.8f;
    s32 k;

    _capsa(f, TINCTA_LAPIS_OBSCURUS, -semi, semi, -0.6f, 0.76f, 0.0f,
        0.4f);
    _capsa(f, TINCTA_LAPIS, -semi, semi, 0.76f, 0.88f, 0.0f, 0.4375f);
    _tabula(f, TINCTA_ATRUM, -semi + 0.14f, semi - 0.14f, 0.88f, 1.74f,
        0.05f);
    per (k = -I; k <= I; k += II)
    {
        s32 i;
        f32 t = (semi - 0.08f) * (f32)k;

        /* pila per ordines laterum */
        per (i = ZEPHYRUM; i < VII; i++)
        {
            f32 y = 0.88f + 0.123f * (f32)i;
            f32 q = i & I ? 0.012f : 0.0f;

            _capsa(f, TINCTA_LATER + (i + k + I) % III, t - 0.08f + q, t
                + 0.08f - q, y, y + 0.115f, 0.0f, 0.4f - q);
        }
    }
    /* carbones, in medio ardentes */
    per (k = ZEPHYRUM; k < XIV; k++)
    {
        f32 t = -0.5f + 1.0f * (f32)k / 13.0f;
        f32 q = (f32)fabs(t);
        f32 r = 0.055f + 0.03f * _fors(f->semen, (i32)k);

        _gleba(f, q < 0.24f ? TINCTA_PRUNA + (k & I) : TINCTA_CARBO, t,
            0.9f + 0.09f * (1.0f - q * 1.8f), 0.14f + 0.18f
            * _fors(f->semen, X + (i32)k), r, r * 0.8f, r, 0.3f,
            f->semen + (i32)k);
    }
    /* trabs et fumarium quod in parietem redit */
    _capsa(f, TINCTA_LIGNUM_VETUS, -semi - 0.02f, semi + 0.02f, 1.74f,
        1.9f, 0.0f, 0.42f);
    _cuneus(f, TINCTA_LAPIS_CLARUS, -semi + 0.03f, semi - 0.03f, 1.9f,
        2.85f, 0.0f, 0.4f, 0.06f);
}

/* fumus parietem supra fumarium denigravit */
interior vacuum
_fuligo_fabri (
    constans Forma* f)
{
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 t0 = -0.6f + 0.15f * (f32)k;
        f32 t1 = t0 + 0.15f;
        f32 u0 = 1.0f - (t0 / 0.62f) * (t0 / 0.62f);
        f32 u1 = 1.0f - (t1 / 0.62f) * (t1 / 0.62f);
        f32 s0  = 2.83f + (0.2f + 0.6f * f->vis) * u0 * (0.6f + 0.5f
            * _fors(f->semen, XX + (i32)k));
        f32 s1  = 2.83f + (0.2f + 0.6f * f->vis) * u1 * (0.6f + 0.5f
            * _fors(f->semen, XXI + (i32)k));

        /* in fronte fumarii ascendens: d = 0.4 - 0.358 * (y - 1.9) */
        f32 y0  = 1.91f + 0.62f * u0 * f->vis * (0.55f + 0.6f
                * _fors(f->semen, XL + (i32)k));
        f32 y1  = 1.91f + 0.62f * u1 * f->vis * (0.55f + 0.6f
                * _fors(f->semen, XLI + (i32)k));

            _quadrangulum(f, TINCTA_FULIGO, _ad(f, t0, 1.905f, 0.406f),
                _ad(f, t1, 1.905f, 0.406f), _ad(f, t1, y1, 0.408f
                - 0.358f * (y1 - 1.9f)), _ad(f, t0, y0, 0.408f - 0.358f
                * (y0 - 1.9f)), _ad(f, t0, 1.0f, -2.0f));
        _quadrangulum(f, TINCTA_FULIGO, _ad(f, t0, 2.8f, 0.045f), _ad(f,
            t1, 2.8f, 0.045f), _ad(f, t1, s1, 0.045f), _ad(f, t0, s0,
            0.045f), _ad(f, t0, 2.8f, -2.0f));
    }
}

interior vacuum
_malleus (
    constans Forma* f,
               f32  t0,
               f32  y0,
               f32  t1,
               f32  y1,
               f32  d)
{
    f32 a = t1 - t0;
    f32 b = y1 - y0;
    f32 l = (f32)sqrt(a * a + b * b);

    a = a / l * 0.075f;
    b = b / l * 0.075f;
    _tubus(f, TINCTA_LIGNUM, t0, y0, d, 0.016f, t1, y1, d, 0.018f, VI,
        VERUM);
    _tubus(f, TINCTA_FERRUM_CLARUM, t1 - b, y1 + a, d, 0.036f, t1 + b,
        y1 - a, d, 0.036f, VI, VERUM);
    _tubus(f, TINCTA_FERRUM_CLARUM, t1 + b, y1 - a, d, 0.036f, t1 - b,
        y1 + a, d, 0.036f, VI, VERUM);
}

/* incus in trunco */
interior vacuum
_incus (
    constans Forma* f)
{
    f32 d = 0.22f;

    _tubus(f, TINCTA_CORTEX, 0.0f, -0.2f, d, 0.215f, 0.0f, 0.52f, d,
        0.2f, X, FALSUM);
    _tubus(f, TINCTA_FERRUM, 0.0f, 0.4f, d, 0.21f, 0.0f, 0.45f, d,
        0.21f, X, FALSUM);
    _discus(f, TINCTA_SECTUM, 0.0f, 0.52f, d, 0.2f, 0.2f, 0.0f,
        ZEPHYRUM);
    _capsa(f, TINCTA_FERRUM, -0.15f, 0.15f, 0.52f, 0.58f, d - 0.1f, d
        + 0.1f);
    _capsa(f, TINCTA_FERRUM, -0.09f, 0.09f, 0.58f, 0.69f, d - 0.06f, d
        + 0.06f);
    _capsa(f, TINCTA_FERRUM, -0.22f, 0.2f, 0.69f, 0.83f, d - 0.085f, d
        + 0.085f);
    _capsa(f, TINCTA_FERRUM_CLARUM, -0.22f, 0.2f, 0.83f, 0.85f, d
        - 0.085f, d + 0.085f);
    _tubus(f, TINCTA_FERRUM_CLARUM, 0.19f, 0.775f, d, 0.07f, 0.42f,
        0.82f, d, 0.012f, VIII, VERUM);
}

/* dolium dimidium aquae */
interior vacuum
_lacus (
    constans Forma* f)
{
    f32 d = 0.22f;

    _tubus(f, TINCTA_LIGNUM, 0.0f, -0.1f, d, 0.18f, 0.0f, 0.56f, d,
        0.215f, XII, FALSUM);
    _tubus(f, TINCTA_FERRUM, 0.0f, 0.1f, d, 0.198f, 0.0f, 0.15f, d,
        0.2f, XII, FALSUM);
    _tubus(f, TINCTA_FERRUM, 0.0f, 0.42f, d, 0.216f, 0.0f, 0.47f, d,
        0.218f, XII, FALSUM);
    _discus(f, TINCTA_LIGNUM_VETUS, 0.0f, 0.56f, d, 0.215f, 0.215f,
        0.0f, ZEPHYRUM);
    _discus(f, TINCTA_AQUA, 0.0f, 0.565f, d, 0.18f, 0.18f, 0.0f,
        ZEPHYRUM);
}

interior vacuum
_carbones (
    constans Forma* f)
{
    s32 n = X + (s32)(f->vis * 10.0f);
    s32 k;

    _capsa(f, TINCTA_LIGNUM_VETUS, -0.45f, 0.45f, -0.2f, 0.26f, 0.38f,
        0.42f);
    per (k = -I; k <= I; k += II)
    {
        _capsa(f, TINCTA_LIGNUM_VETUS, 0.43f * (f32)k - 0.02f, 0.43f
            * (f32)k + 0.02f, -0.2f, 0.34f, 0.0f, 0.38f);
    }
    _cuneus(f, TINCTA_CARBO, -0.41f, 0.41f, -0.1f, 0.22f + 0.16f
        * f->vis, 0.0f, 0.38f, 0.12f);
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 u = _fors(f->semen, XX + (i32)k);
        f32 r = 0.05f + 0.04f * _fors(f->semen, LX + (i32)k);

        _gleba(f, TINCTA_CARBO, -0.35f + 0.7f * _fors(f->semen, C
            + (i32)k), 0.2f + 0.18f * f->vis * (1.0f - u), 0.06f + 0.28f
            * u, r, r * 0.8f, r, 0.35f, f->semen + (i32)k);
    }
}

/* tignum cum clavis: soleae venales, malleus, forceps, falx */
interior vacuum
_arma (
    constans Forma* f)
{
    f32 d = 0.07f;
    s32 k;

    _capsa(f, TINCTA_LIGNUM_VETUS, -0.46f, 0.46f, 2.06f, 2.16f, 0.0f,
        0.05f);
    _capsa(f, TINCTA_LIGNUM_VETUS, -0.46f, 0.46f, 1.5f, 1.58f, 0.0f,
        0.05f);
    _malleus(f, -0.36f, 1.72f, -0.36f, 2.1f, d);
    /* forceps */
    _tubus(f, TINCTA_FERRUM, -0.2f, 1.64f, d, 0.012f, -0.12f, 2.14f, d,
        0.014f, V, VERUM);
    _tubus(f, TINCTA_FERRUM, -0.1f, 1.64f, d + 0.02f, 0.012f, -0.18f,
        2.14f, d + 0.02f, 0.014f, V, VERUM);
    /* falx */
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 a = PI * (0.1f + 0.75f * (f32)k / 6.0f);
        f32 b = PI * (0.1f + 0.75f * (f32)(k + I) / 6.0f);
        f32 r = 0.022f - 0.003f * (f32)k;

        _tubus(f, TINCTA_FERRUM_CLARUM, 0.17f + 0.15f * (f32)cos(a),
            1.98f + 0.15f * (f32)sin(a), d, r, 0.17f + 0.15f
            * (f32)cos(b), 1.98f + 0.15f * (f32)sin(b), d, r - 0.003f,
            IV, VERUM);
    }
    _tubus(f, TINCTA_LIGNUM, 0.3f, 1.8f, d, 0.02f, 0.31f, 2.02f, d,
        0.018f, VI, VERUM);
    /* soleae */
    per (k = ZEPHYRUM; k < II + (s32)(f->vis * 2.99f); k++)
    {
        _solea(f, TINCTA_FERRUM_CLARUM, -0.33f + 0.22f * (f32)k, 1.45f,
            d, 0.085f, 0.017f, FALSUM);
    }
}


/* ==================================================
 * Taberna
 * ================================================== */

/* dolium iacens, fronte ad viam */
interior vacuum
_dolium (
    constans Forma* f,
               f32  t,
               f32  y,
               f32  r,
               b32  canalis)
{
    hic_manens constans f32 FORIS[IV] = { 0.02f, 0.14f, 0.3f, 0.41f };
    hic_manens constans f32 RADII[IV] = { 0.86f, 1.0f, 1.0f, 0.86f };
                        s32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        _tubus(f, TINCTA_LIGNUM, t, y, FORIS[k], r * RADII[k], t, y,
            FORIS[k + I], r
            * RADII[k + I], XII, FALSUM);
    }
    /* circuli ferrei */
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 d = k ? 0.32f : 0.09f;

        _tubus(f, TINCTA_FERRUM, t, y, d, r * 0.985f, t, y, d + 0.045f,
            r * 0.965f, XII, FALSUM);
    }
    _tubus(f, TINCTA_FERRUM, t, y, 0.385f, r * 0.9f, t, y, 0.418f, r
        * 0.88f, XII, FALSUM);
    _tubus(f, TINCTA_LIGNUM, t, y, 0.3f, r * 0.8f, t, y, 0.4f,
        r * 0.84f,
        XII, VERUM);
    si (canalis)
    {
        _tubus(f, TINCTA_LIGNUM_VETUS, t, y - r * 0.55f, 0.39f, 0.022f,
            t, y - r * 0.6f, 0.5f, 0.018f, VI, VERUM);
        _tubus(f, TINCTA_LIGNUM_VETUS, t, y - r * 0.6f, 0.46f, 0.012f,
            t, y - r * 0.6f + 0.08f, 0.46f, 0.016f, V, VERUM);
    }
}

interior vacuum
_dolia (
    constans Forma* f)
{
    s32 k;

    per (k = -I; k <= I; k += II)
    {
        /* tigna sub doliis */
        _capsa(f, TINCTA_LIGNUM_VETUS, -0.65f, 0.65f, -0.3f, 0.17f,
            0.21f + 0.12f * (f32)k - 0.04f, 0.21f + 0.12f * (f32)k
            + 0.04f);
        _dolium(f, 0.32f * (f32)k, 0.46f, 0.31f, VERUM);
        _capsa(f, TINCTA_LIGNUM_VETUS, 0.64f * (f32)k - 0.05f, 0.64f
            * (f32)k + 0.05f, 0.1f, 0.26f, 0.06f, 0.36f);
    }
    _dolium(f, 0.0f, 0.99f, 0.3f, FALSUM);
}

interior vacuum
_mensula (
    constans Forma* f)
{
    s32 k;
    s32 i;

    _capsa(f, TINCTA_LIGNUM, -0.34f, 0.34f, 0.72f, 0.77f, 0.02f, 0.43f);
    per (k = -I; k <= I; k += II)
    {
        f32 t = 0.66f * (f32)k;

        per (i = ZEPHYRUM; i < II; i++)
        {
            f32 d = 0.07f + 0.31f * (f32)i;

            _capsa(f, TINCTA_LIGNUM_VETUS, 0.29f * (f32)k - 0.025f,
                0.29f * (f32)k + 0.025f, -0.2f, 0.72f, d - 0.025f, d
                + 0.025f);
        }
        /* sella: orbis in tribus cruribus */
        _tubus(f, TINCTA_LIGNUM, t, 0.4f, 0.22f, 0.17f, t, 0.45f, 0.22f,
            0.18f, X, VERUM);
        per (i = ZEPHYRUM; i < III; i++)
        {
            f32 a = DUO_PI * ((f32)i / 3.0f + _fors(f->semen, XXX
                + (i32)k + I));

            _tubus(f, TINCTA_LIGNUM_VETUS, t + 0.17f * (f32)cos(a),
                -0.1f, 0.22f + 0.17f * (f32)sin(a), 0.018f, t + 0.1f
                * (f32)cos(a), 0.41f, 0.22f + 0.1f * (f32)sin(a),
                0.022f, V, FALSUM);
        }
    }
}

/* urceus et pocula in mensula */
interior vacuum
_pocula (
    constans Forma* f)
{
    f32 t = -0.06f + 0.12f * _fors(f->semen, XL);
    f32 y = 0.77f;
    s32 n = I + (s32)(f->vis * 2.4f);
    s32 k;

    _tubus(f, TINCTA_FICTILE, t, y, 0.16f, 0.05f, t, y + 0.1f, 0.16f,
        0.08f, X, FALSUM);
    _tubus(f, TINCTA_FICTILE, t, y + 0.1f, 0.16f, 0.08f, t, y + 0.2f,
        0.16f, 0.04f, X, FALSUM);
    _tubus(f, TINCTA_FICTILE, t, y + 0.2f, 0.16f, 0.04f, t, y + 0.25f,
        0.16f, 0.055f, X, FALSUM);
    _tubus(f, TINCTA_FICTILE, t + 0.05f, y + 0.22f, 0.16f, 0.012f, t
        + 0.12f, y + 0.16f, 0.16f, 0.012f, V, VERUM);
    _tubus(f, TINCTA_FICTILE, t + 0.12f, y + 0.16f, 0.16f, 0.012f, t
        + 0.07f, y + 0.08f, 0.16f, 0.012f, V, VERUM);
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 q = (k & I ? 0.22f : -0.22f) + 0.04f * _fors(f->semen, L
            + (i32)k);
        f32 d = 0.26f + 0.06f * _fors(f->semen, LX + (i32)k) - 0.1f
            * (f32)(k / II);

        _tubus(f, TINCTA_FICTILE, q, y, d, 0.028f, q, y + 0.075f, d,
            0.04f, VIII, FALSUM);
        _discus(f, TINCTA_ATRUM, q, y + 0.066f, d, 0.036f, 0.036f, 0.0f,
            ZEPHYRUM);
    }
}

interior vacuum
_lucerna (
    constans Forma* f)
{
    f32 d = 0.2f;
    s32 k;

    _tubus(f, TINCTA_FERRUM, 0.0f, 2.5f, 0.0f, 0.014f, 0.0f, 2.5f, d,
        0.014f, V, VERUM);
    _tubus(f, TINCTA_FERRUM, 0.0f, 2.42f, d, 0.008f, 0.0f, 2.5f, d,
        0.008f, IV, FALSUM);
    _cuneus(f, TINCTA_FERRUM, -0.09f, 0.09f, 2.36f, 2.42f, d - 0.09f, d
        + 0.09f, d + 0.03f);
    _capsa(f, TINCTA_LUMEN, -0.06f, 0.06f, 2.14f, 2.36f, d - 0.06f, d
        + 0.06f);
    _capsa(f, TINCTA_FERRUM, -0.085f, 0.085f, 2.1f, 2.14f, d - 0.085f, d
        + 0.085f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 t = k & I ? 0.07f : -0.07f;
        f32 q = d + (k & II ? 0.07f : -0.07f);

        _capsa(f, TINCTA_FERRUM, t - 0.01f, t + 0.01f, 2.14f, 2.36f, q
            - 0.01f, q + 0.01f);
    }
}


/* ==================================================
 * Chors
 * ================================================== */

/* palus unus; trabes duae ad proximum */
interior vacuum
_saepis_latus (
    constans Forma* f,
               f32  t0,
               f32  d0,
               f32  t1,
               f32  d1,
               i32  rivus)
{
    f32 l = (f32)sqrt((t1 - t0) * (t1 - t0) + (d1 - d0) * (d1 - d0));
    s32 n = (s32)(l / 1.7f + 0.5f);
    s32 k;
    s32 i;

    n = n < I ? I : n;
    per (k = ZEPHYRUM; k <= n; k++)
    {
        f32 u = (f32)k / (f32)n;
        f32 t = t0 + (t1 - t0) * u;
        f32 d = d0 + (d1 - d0) * u;
        i32 q = rivus + (i32)k * V;
        f32 y = 1.08f + 0.12f * _fors(f->semen, q);

        _tubus(f, TINCTA_CORTEX, t, -0.5f, d, 0.06f, t + 0.05f
            * (_fors(f->semen, q + I) - 0.5f), y, d + 0.05f
            * (_fors(f->semen, q + II) - 0.5f), 0.05f, VI, VERUM);
        per (i = ZEPHYRUM; k < n && i < II; i++)
        {
            f32 v   = (f32)(k + I) / (f32)n;
            f32 y0  = 0.45f + 0.42f * (f32)i;

            _tubus(f, TINCTA_LIGNUM_VETUS, t, y0 + 0.08f
                * (_fors(f->semen, q + III) - 0.5f), d, 0.035f, t0
                + (t1 - t0) * v, y0 + 0.08f * (_fors(f->semen, q + IV)
                - 0.5f), d0 + (d1 - d0) * v, 0.032f, V, VERUM);
        }
    }
}

interior vacuum
_saepes (
    constans Forma* f)
{
    f32 t = 5.0f;
    f32 d = 4.0f;
    f32 o = 1.1f;     /* ostium dimidium */

    _saepis_latus(f, -t, -d, t, -d, C);
    _saepis_latus(f, -t, -d, -t, d, CC);
    _saepis_latus(f, t, -d, t, d, CCC);
    _saepis_latus(f, -t, d, -o, d, CD);
    _saepis_latus(f, o, d, t, d, D);
}

/* limites graves saepis: capsae tenues, ostio patente */
interior vacuum
_saepis_gressus (
    constans Forma* f)
{
    _capsa(f, ZEPHYRUM, -5.06f, 5.06f, -0.5f, 1.05f, -4.06f, -3.94f);
    _capsa(f, ZEPHYRUM, -5.06f, -4.94f, -0.5f, 1.05f, -4.0f, 4.0f);
    _capsa(f, ZEPHYRUM, 4.94f, 5.06f, -0.5f, 1.05f, -4.0f, 4.0f);
    _capsa(f, ZEPHYRUM, -5.0f, -1.1f, -0.5f, 1.05f, 3.94f, 4.06f);
    _capsa(f, ZEPHYRUM, 1.1f, 5.0f, -0.5f, 1.05f, 3.94f, 4.06f);
}

/* faenum circa malum pressum, ut in Tuscia: imum angustius */
interior vacuum
_meta (
    constans Forma* f)
{
    hic_manens constans f32 ALTAE[VI]  = { -0.2f, 0.5f, 1.4f, 2.2f,
        3.0f,
        3.5f };
    hic_manens constans f32 RADII[VI]  = { 1.22f, 1.36f, 1.44f, 1.2f,
        0.62f, 0.1f };
    s32 k;
    s32 i;

    per (k = ZEPHYRUM; k < V; k++)
    {
        per (i = ZEPHYRUM; i < XII; i++)
        {
            i32 q    = (i32)(k * XII + i);
            i32 q_i  = (i32)(k * XII + (i + I) % XII);
            f32 a    = DUO_PI * (f32)i / 12.0f;
            f32 b    = DUO_PI * (f32)(i + I) / 12.0f;
            f32 r0   = RADII[k] * (0.94f + 0.12f * _fors(f->semen, q));
            f32 r1 = RADII[k] * (0.94f + 0.12f * _fors(f->semen,
                q_i));
            f32 r2   = RADII[k + I] * (0.94f + 0.12f * _fors(f->semen, q
                + XII));
            f32 r3   = RADII[k + I] * (0.94f + 0.12f * _fors(f->semen,
                q_i + XII));

            _quadrangulum(f, TINCTA_FAENUM + ((i + k) & I), _ad(f, r0
                * (f32)cos(a), ALTAE[k], r0 * (f32)sin(a)), _ad(f, r1
                * (f32)cos(b), ALTAE[k], r1 * (f32)sin(b)), _ad(f, r3
                * (f32)cos(b), ALTAE[k + I], r3 * (f32)sin(b)), _ad(f,
                r2 * (f32)cos(a), ALTAE[k + I], r2 * (f32)sin(a)),
                _ad(f, 0.0f, ALTAE[k], 0.0f));
        }
    }
    _tubus(f, TINCTA_CORTEX, 0.0f, 3.0f, 0.0f, 0.06f, 0.04f, 4.1f, 0.0f,
        0.045f, VI, VERUM);
    /* faenum delapsum */
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 a = DUO_PI * _fors(f->semen, C + (i32)k);
        f32 r = 1.32f + 0.15f * _fors(f->semen, CX + (i32)k);

        _gleba(f, TINCTA_FAENUM + (k & I), r * (f32)cos(a), 0.0f, r
            * (f32)sin(a), 0.3f, 0.12f, 0.26f, 0.3f, f->semen + (i32)k);
    }
}

/* casula in pedibus quattuor cum scala; ostium ad viam */
interior vacuum
_gallinarium (
    constans Forma* f)
{
    f32 t = 0.85f;
    f32 d = 0.55f;
    s32 k;
    s32 i;

    per (k = -I; k <= I; k += II)
    {
        per (i = -I; i <= I; i += II)
        {
            _capsa(f, TINCTA_LIGNUM_VETUS, 0.75f * (f32)k - 0.05f, 0.75f
                * (f32)k + 0.05f, -0.3f, 0.5f, 0.45f * (f32)i - 0.05f,
                0.45f * (f32)i + 0.05f);
        }
    }
    _capsa(f, TINCTA_LIGNUM, -t, t, 0.5f, 1.3f, -d, d);
    /* tectum pronum: antice altius */
    _quadrangulum(f, TINCTA_LATER, _ad(f, -t - 0.15f, 1.32f, -d
        - 0.15f), _ad(f, t + 0.15f, 1.32f, -d - 0.15f), _ad(f, t
        + 0.15f, 1.78f, d + 0.18f), _ad(f, -t - 0.15f, 1.78f, d
        + 0.18f), _ad(f, 0.0f, 0.0f, 0.0f));
    _quadrangulum(f, TINCTA_LIGNUM_VETUS, _ad(f, -t - 0.15f, 1.25f, -d
        - 0.15f), _ad(f, t + 0.15f, 1.25f, -d - 0.15f), _ad(f, t
        + 0.15f, 1.71f, d + 0.18f), _ad(f, -t - 0.15f, 1.71f, d
        + 0.18f), _ad(f, 0.0f, 4.0f, 0.0f));
    _quadrangulum(f, TINCTA_LIGNUM_VETUS, _ad(f, -t - 0.15f, 1.71f, d
        + 0.18f), _ad(f, t + 0.15f, 1.71f, d + 0.18f), _ad(f, t + 0.15f,
        1.78f, d + 0.18f), _ad(f, -t - 0.15f, 1.78f, d + 0.18f), _ad(f,
        0.0f, 1.7f, 0.0f));
    /* parietes usque ad tectum */
    _quadrangulum(f, TINCTA_LIGNUM, _ad(f, -t, 1.3f, d), _ad(f, t, 1.3f,
        d), _ad(f, t, 1.68f, d), _ad(f, -t, 1.68f, d), _ad(f, 0.0f,
        1.4f,
        0.0f));
    per (k = -I; k <= I; k += II)
    {
        f32 q = t * (f32)k;

        _quadrangulum(f, TINCTA_LIGNUM, _ad(f, q, 1.29f, -d), _ad(f, q,
            1.29f, d), _ad(f, q, 1.68f, d), _ad(f, q, 1.31f, -d), _ad(f,
            0.0f, 1.3f, 0.0f));
    }
    _tabula(f, TINCTA_ATRUM, -0.2f, 0.2f, 0.6f, 1.08f, d + 0.012f);
    /* scala: assis cum gradibus */
    _quadrangulum(f, TINCTA_LIGNUM_VETUS, _ad(f, -0.16f, 0.0f, 1.3f),
        _ad(f, 0.16f, 0.0f, 1.3f), _ad(f, 0.16f, 0.6f, d), _ad(f,
        -0.16f, 0.6f, d), _ad(f, 0.0f, -2.0f, 0.0f));
    per (k = I; k < VI; k++)
    {
        f32 u = (f32)k / 6.0f;

        _capsa(f, TINCTA_LIGNUM, -0.16f, 0.16f, 0.6f * u, 0.6f * u
            + 0.03f, 1.3f + (d - 1.3f) * u - 0.015f, 1.3f + (d - 1.3f)
            * u + 0.015f);
    }
}

interior vacuum
_fimus (
    constans Forma* f)
{
    s32 k;

    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 a = DUO_PI * (f32)k * 0.382f;
        f32 r = 0.42f * (f32)k / 9.0f;

        _gleba(f, k % IV == III ? TINCTA_FAENUM + I : TINCTA_FIMUS, r
            * (f32)cos(a), 0.3f - 0.42f * r, r * (f32)sin(a), 0.32f,
            0.24f, 0.3f, 0.35f, f->semen + (i32)k);
    }
    /* furca infixa */
    _tubus(f, TINCTA_LIGNUM, 0.1f, 0.4f, 0.0f, 0.018f, 0.45f, 1.7f,
        0.1f, 0.02f, VI, VERUM);
}

/* carrus rotis duabus, temone in terra: secundum axem t iacet */
interior vacuum
_carrus (
    constans Forma* f)
{
    s32 k;
    s32 i;

    per (k = -I; k <= I; k += II)
    {
        f32 d = 0.62f * (f32)k;
        f32 r = 0.48f;

        /* rota in plano (t, y) */
        per (i = ZEPHYRUM; i < XII; i++)
        {
            f32 a = DUO_PI * (f32)i / 12.0f;
            f32 b = DUO_PI * (f32)(i + I) / 12.0f;

            _tubus(f, TINCTA_LIGNUM_VETUS, r * (f32)cos(a), r + 0.02f
                + r * (f32)sin(a), d, 0.045f, r * (f32)cos(b), r + 0.02f
                + r * (f32)sin(b), d, 0.045f, V, FALSUM);
            si (i & I)
            {
                _tubus(f, TINCTA_LIGNUM, 0.0f, r + 0.02f, d, 0.028f, r
                    * (f32)cos(a), r + 0.02f + r * (f32)sin(a), d,
                    0.024f, V, FALSUM);
            }
        }
        _tubus(f, TINCTA_LIGNUM, 0.0f, 0.5f, d - 0.09f, 0.09f, 0.0f,
            0.5f, d + 0.09f, 0.09f, VIII, VERUM);
        /* temo: ad terram descendit */
        _tubus(f, TINCTA_LIGNUM, 0.9f, 0.62f, 0.36f * (f32)k, 0.04f,
            2.0f, 0.06f, 0.3f * (f32)k, 0.032f, VI, VERUM);
        /* latera */
        _capsa(f, TINCTA_LIGNUM, -1.0f, 0.95f, 0.66f, 0.98f, 0.46f
            * (f32)k - 0.02f, 0.46f * (f32)k + 0.02f);
    }
    _tubus(f, TINCTA_FERRUM, 0.0f, 0.5f, -0.6f, 0.03f, 0.0f, 0.5f, 0.6f,
        0.03f, VI, FALSUM);
    _capsa(f, TINCTA_LIGNUM_VETUS, -1.0f, 0.95f, 0.58f, 0.66f, -0.48f,
        0.48f);
    _capsa(f, TINCTA_LIGNUM, 0.91f, 0.95f, 0.66f, 0.98f, -0.44f, 0.44f);
    /* faenum in eo */
    per (k = ZEPHYRUM; k < IX; k++)
    {
        _gleba(f, TINCTA_FAENUM + (k & I), -0.7f + 0.17f * (f32)k, 0.88f
            + 0.14f * _fors(f->semen, (i32)k + XX), -0.18f + 0.36f
            * _fors(f->semen, (i32)k + XL), 0.3f, 0.22f, 0.26f, 0.3f,
            f->semen + (i32)k);
    }
}


/* ==================================================
 * Materiae
 * ================================================== */

/* index primae tincturae, aut -I */
interior s32
_colores (
              StatuaStructor* s,
     constans OppidumMateria* t,
      constans TexturaGenita* rupes)
{
    hic_manens constans Tinctura TINCTURAE[TINCTAE] = {
        { FONS_LAPIS, { 214.0f, 182.0f, 140.0f } },
        { FONS_LAPIS, { 168.0f, 142.0f, 112.0f } },
        { FONS_LAPIS, { 238.0f, 212.0f, 172.0f } },
        { FONS_LAPIS, { 190.0f, 104.0f, 74.0f } },
        { FONS_LAPIS, { 206.0f, 122.0f, 86.0f } },
        { FONS_LAPIS, { 172.0f, 90.0f, 66.0f } },
        { FONS_LIGNUM, { 158.0f, 116.0f, 78.0f } },
        { FONS_LIGNUM, { 112.0f, 82.0f, 58.0f } },
        { FONS_NULLUS, { 104.0f, 80.0f, 60.0f } },
        { FONS_NULLUS, { 208.0f, 172.0f, 122.0f } },
        { FONS_NULLUS, { 58.0f, 54.0f, 54.0f } },
        { FONS_NULLUS, { 184.0f, 158.0f, 112.0f } },
        { FONS_NULLUS, { 46.0f, 72.0f, 82.0f } },
        { FONS_NULLUS, { 104.0f, 86.0f, 68.0f } },
        { FONS_NULLUS, { 30.0f, 22.0f, 18.0f } },
        { FONS_LAPIS, { 104.0f, 84.0f, 68.0f } },
        { FONS_LAPIS, { 74.0f, 58.0f, 48.0f } },
        { FONS_NULLUS, { 148.0f, 130.0f, 112.0f } },
        { FONS_NULLUS, { 246.0f, 122.0f, 40.0f } },
        { FONS_NULLUS, { 212.0f, 62.0f, 26.0f } },
        { FONS_NULLUS, { 206.0f, 184.0f, 144.0f } },
        { FONS_NULLUS, { 188.0f, 162.0f, 122.0f } },
        { FONS_NULLUS, { 246.0f, 240.0f, 226.0f } },
        { FONS_NULLUS, { 206.0f, 146.0f, 78.0f } },
        { FONS_NULLUS, { 222.0f, 168.0f, 98.0f } },
        { FONS_NULLUS, { 178.0f, 114.0f, 58.0f } },
        { FONS_NULLUS, { 178.0f, 66.0f, 52.0f } },
        { FONS_NULLUS, { 240.0f, 226.0f, 196.0f } },
        { FONS_NULLUS, { 132.0f, 126.0f, 122.0f } },
        { FONS_NULLUS, { 50.0f, 44.0f, 42.0f } },
        { FONS_NULLUS, { 66.0f, 98.0f, 52.0f } },
        { FONS_NULLUS, { 92.0f, 126.0f, 64.0f } },
        { FONS_NULLUS, { 186.0f, 104.0f, 68.0f } },
        { FONS_NULLUS, { 250.0f, 206.0f, 122.0f } },
        { FONS_NULLUS, { 208.0f, 172.0f, 88.0f } },
        { FONS_NULLUS, { 182.0f, 146.0f, 72.0f } },
        { FONS_NULLUS, { 84.0f, 62.0f, 44.0f } }
    };
    s32 fontes[FONTIUM];
    s32 prima = -I;
    s32 k;

    statua_structor_texturas_alienas(s, VERUM);
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    per (k = FONS_LAPIS; k < FONTIUM; k++)
    {
        constans TexturaGenita* q = k == FONS_LAPIS ? rupes
            : t ? &t->lignum : NIHIL;

        fontes[k] = -I;
        si (q)
        {
            fontes[k] = statua_structor_materia_texturae(s, &q->color);
            si (   fontes[k] < ZEPHYRUM
                || !statua_structor_tabulam_normalium(s, fontes[k],
                       &q->normales, 1.0f)
                || !statua_structor_tabulam_physicam(s, fontes[k],
                       &q->physica, 1.0f)
                || !statua_structor_materiam_proicere(s, fontes[k], k
                       == FONS_LAPIS ? TEGULA_LAPIDIS : TEGULA_LIGNI))
            {
                redde -I;
            }
        }
    }
    per (k = ZEPHYRUM; k < TINCTAE; k++)
    {
        constans f32* c  = TINCTURAE[k].color;
        s32 fons         = TINCTURAE[k].fons;
        s32 m = fons != FONS_NULLUS && fontes[fons] >= ZEPHYRUM
            ? statua_structor_materia_similis(s, fontes[fons],
                c[ZEPHYRUM], c[I], c[II])
            : statua_structor_materia(s, c[ZEPHYRUM], c[I], c[II], k
                >= TINCTA_VELUM);

        si (m < ZEPHYRUM)
        {
            redde -I;
        }
        prima = k == ZEPHYRUM ? m : prima;
        (vacuum)statua_structor_materia_ubique(s, m, VERUM);
        (vacuum)statua_structor_materia_cedens(s, m, VERUM);
        (vacuum)statua_structor_materia_parva(s, m, VERUM);
        si (k == TINCTA_AQUA || k == TINCTA_HUMOR)
        {
            (vacuum)statua_structor_materiam_polire(s, m, 0.85f, 0.0f);
        }
        si (k == TINCTA_FERRUM || k == TINCTA_FERRUM_CLARUM)
        {
            (vacuum)statua_structor_materiam_polire(s, m, 0.45f, 0.6f);
        }
        si (   k == TINCTA_PRUNA || k == TINCTA_PRUNA + I || k
            == TINCTA_AQUA)
        {
            (vacuum)statua_structor_materia_nivalis(s, m, FALSUM);
        }
    }
    redde prima;
}


/* ==================================================
 * Publica
 * ================================================== */

interior vacuum
_pingere (
              StatuaStructor* pictura,
                         s32  materia,
              StatuaStructor* gressus,
    constans OppidumMuniaRes* e,
                         s32  locus)
{
    constans MuniaPositura* p = &e->positura;
                     Forma  f;
                       f32  semi  = _f(p->semi);
                       f32  d     = _f(p->profunditas);

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.s        = pictura;
    f.materia  = materia;
    f.d_x      = (f32)e->d_x / (f32)MUNIA_DIRECTIO;
    f.d_z      = (f32)e->d_z / (f32)MUNIA_DIRECTIO;
    f.t_x      = f.d_z;
    f.t_z      = -f.d_x;
    f.pes      = stereometria_vector(_f(e->x), _f(e->y), _f(e->z));
    f.locus    = locus;
    f.semen    = p->semen;
    f.vis      = (f32)p->vis / (f32)MUNIA_VIS;
    commutatio (p->genus)
    {
        casus MUNIA_PARS_CAPUT_PUTEI:
            _caput_putei(&f);
            si (gressus)
            {
                f.s        = gressus;
                f.materia  = ZEPHYRUM;
                _anulus(&f, ZEPHYRUM, ZEPHYRUM, VIII, 0.95f, 0.0f,
                    -0.4f,
                    1.02f, 0.0f);
            }
            redde;
        casus MUNIA_PARS_ALVEUS:
            _alveus(&f);
            frange;
        casus MUNIA_PARS_SITULA:
            _situla(&f, 0.0f, 0.0f, 0.0f, FALSUM);
            frange;
        casus MUNIA_PARS_SAEPES:
            _saepes(&f);
            si (gressus)
            {
                f.s        = gressus;
                f.materia  = ZEPHYRUM;
                _saepis_gressus(&f);
            }
            redde;
        casus MUNIA_PARS_META:
            _meta(&f);
            si (gressus)
            {
                f.s        = gressus;
                f.materia  = ZEPHYRUM;
                _anulus(&f, ZEPHYRUM, ZEPHYRUM, VIII, 1.4f, 0.0f, -0.3f,
                    3.0f, 0.0f);
            }
            redde;
        casus MUNIA_PARS_GALLINARIUM:
            _gallinarium(&f);
            frange;
        casus MUNIA_PARS_FIMUS:
            _fimus(&f);
            frange;
        casus MUNIA_PARS_CARRUS:
            _carrus(&f);
            frange;
        casus MUNIA_PARS_CINIS:
            _cinis(&f);
            redde;
        casus MUNIA_PARS_HUMOR:
            _humor(&f);
            redde;
        ordinarius:
            /* ad parietem: pes in parietem ipsum recedit */
            f.pes.x -= f.d_x * _f(p->d);
            f.pes.z -= f.d_z * _f(p->d);
            frange;
    }
    commutatio (p->genus)
    {
        casus MUNIA_PARS_FURNUS:
            _furnus(&f);
            frange;
        casus MUNIA_PARS_MENSA:
            _mensa(&f);
            frange;
        casus MUNIA_PARS_LIGNA:
            _ligna(&f);
            frange;
        casus MUNIA_PARS_SACCI:
            _sacci(&f);
            frange;
        casus MUNIA_PARS_PANES:
            _panes(&f);
            redde;
        casus MUNIA_PARS_SIGNUM:
            _signum(&f);
            redde;
        casus MUNIA_PARS_FULIGO:
            si (locus == MUNIA_FERRARIA)
            {
                _fuligo_fabri(&f);
                redde;
            }
            _fuligo(&f);
            redde;
        casus MUNIA_PARS_ARMA:
            _arma(&f);
            redde;
        casus MUNIA_PARS_FORNAX:
            _fornax(&f);
            frange;
        casus MUNIA_PARS_INCUS:
            _incus(&f);
            frange;
        casus MUNIA_PARS_LACUS:
            _lacus(&f);
            frange;
        casus MUNIA_PARS_CARBONES:
            _carbones(&f);
            frange;
        casus MUNIA_PARS_DOLIA:
            _dolia(&f);
            frange;
        casus MUNIA_PARS_MENSULA:
            _mensula(&f);
            frange;
        casus MUNIA_PARS_POCULA:
            _pocula(&f);
            redde;
        casus MUNIA_PARS_LUCERNA:
            _lucerna(&f);
            redde;
        ordinarius:
            frange;
    }
    si (gressus && p->genus != MUNIA_PARS_FUMUS)
    {
        b32 libera = p->genus == MUNIA_PARS_ALVEUS || p->genus
            == MUNIA_PARS_SITULA || p->genus == MUNIA_PARS_GALLINARIUM
            || p->genus == MUNIA_PARS_FIMUS || p->genus
                   == MUNIA_PARS_CARRUS;
        f32 alta   = p->genus == MUNIA_PARS_MENSA ? MENSAE_SUMMUM
            : p->genus == MUNIA_PARS_INCUS ? 0.85f
            : p->genus == MUNIA_PARS_DOLIA ? 1.25f
            : p->genus == MUNIA_PARS_MENSULA ? 0.77f : _f(p->altitudo);

        f.s        = gressus;
        f.materia  = ZEPHYRUM;
        _capsa(&f, ZEPHYRUM, -semi, semi, -0.3f, alta, libera ? -d
            * 0.5f : 0.0f, libera ? d * 0.5f : d);
    }
}

b32
oppidum_munia_statuas_struere (
                    Piscina* piscina,
      constans OppidumMunia* m,
    constans OppidumMateria* materia,
     constans TexturaGenita* rupes,
                OppidumPars* fixae,
                OppidumPars* vivae)
{
    StatuaStructor* pictura[II];
    StatuaStructor* gressus;
               s32  prima[II];
               s32  k;

    si (!piscina || !m || !fixae || !vivae || m->rerum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    memset(fixae, ZEPHYRUM, magnitudo(*fixae));
    memset(vivae, ZEPHYRUM, magnitudo(*vivae));
    gressus = statua_structor_creare(piscina);
    si (   !gressus
        || statua_structor_materia(gressus, 200.0f, 200.0f, 200.0f,
               FALSUM) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        pictura[k]  = statua_structor_creare(piscina);
        prima[k]    = pictura[k] ? _colores(pictura[k], materia, rupes)
            : -I;
        si (prima[k] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < m->rerum; k++)
    {
        s32 q = m->res[k].positura.viva ? I : ZEPHYRUM;

        _pingere(pictura[q], prima[q], q ? NIHIL : gressus, &m->res[k],
            m->munia->loci[m->res[k].locus].genus);
    }
    fixae->triangula  = statua_structor_triangula(pictura[ZEPHYRUM]);
    vivae->triangula  = statua_structor_triangula(pictura[I]);
    fixae->pictura    = statua_structor_finire(pictura[ZEPHYRUM]);
    fixae->gressus    = statua_structor_finire(gressus);
    si (vivae->triangula > ZEPHYRUM)
    {
        vivae->pictura = statua_structor_finire(pictura[I]);
    }
    redde fixae->pictura != NIHIL;
}

b32
oppidum_puteum_mobilem_struere (
                    Piscina* piscina,
    constans OppidumMateria* materia,
     constans TexturaGenita* rupes,
       OppidumPuteusMobilis* mobilis)
{
    Statua* statuae[IV];
       s32  k;

    si (!piscina || !mobilis)
    {
        redde FALSUM;
    }
    memset(mobilis, ZEPHYRUM, magnitudo(*mobilis));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        Forma f;

        memset(&f, ZEPHYRUM, magnitudo(f));
        f.s        = statua_structor_creare(piscina);
        f.materia  = f.s ? _colores(f.s, materia, rupes) : -I;
        si (f.materia < ZEPHYRUM)
        {
            redde FALSUM;
        }
        f.t_x = 1.0f;
        f.d_z = 1.0f;
        commutatio (k)
        {
            casus ZEPHYRUM:
            casus I:
                _situla(&f, 0.0f, 0.0f, 0.0f, k == I);
                frange;
            casus II:
                _tubus(&f, TINCTA_FUNIS, 0.0f, 0.0f, 0.0f, 0.02f, 0.0f,
                    -1.0f, 0.0f, 0.02f, V, FALSUM);
                frange;
            ordinarius:
                _retinaculum(&f);
                frange;
        }
        statuae[k] = statua_structor_finire(f.s);
        si (!statuae[k])
        {
            redde FALSUM;
        }
    }
    mobilis->situla        = statuae[ZEPHYRUM];
    mobilis->situla_plena  = statuae[I];
    mobilis->funis         = statuae[II];
    mobilis->retinaculum   = statuae[III];
    redde VERUM;
}
