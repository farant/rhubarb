/* genitor_tentorium.c - vide genitor_tentorium.h */
#include "genitor_tentorium.h"
#include "mathematica.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

enumeratio {
    PAR_FORMA = ZEPHYRUM,
    PAR_PANNUS,
    PAR_LATITUDO,
    PAR_PROFUNDITAS,
    PAR_ALTITUDO,
    PAR_PARIES,
    PAR_LATERA,
    PAR_APERTURA,
    PAR_FLEXUS,
    PAR_FASCIAE,
    PAR_LIMBUS,
    PAR_ATTRITUS,
    PAR_PANNICULI,
    PAR_FUNES,
    PAR_VEXILLUM,
    PAR_LUCERNA,
    PARAMETRA
};

#define PANNI  VIII

hic_manens constans GenitorParametrum PARAMETRA_TENTORII[PARAMETRA] = {
    { "forma",
        "shape (0 ridge, 1 cone, 2 pavilion, 3 market stall, 4 hooped)",
        0.0f, 4.0f, 2.0f, 1.0f },
    { "pannus", "cloth colours (0 crimson, 1 forest, 2 teal, 3 plum, "
        "4 indigo, 5 ochre, 6 canvas, 7 hide)",
        0.0f, 7.0f, 0.0f, 1.0f },
    { "latitudo", "width", 1.6f, 7.0f, 3.2f, 0.1f },
    { "profunditas", "depth", 1.6f, 8.0f, 3.2f, 0.1f },
    { "altitudo", "height", 1.6f, 6.0f, 3.4f, 0.1f },
    { "paries", "wall height (share of the height)",
        0.0f, 0.7f, 0.5f, 0.05f },
    { "latera", "sides (cone and pavilion)", 4.0f, 16.0f, 8.0f, 1.0f },
    { "apertura", "how far the door is open", 0.0f, 1.0f, 0.7f, 0.05f },
    { "flexus", "sag of the cloth", 0.0f, 1.0f, 0.5f, 0.05f },
    { "fasciae", "stripes (0 plain)", 0.0f, 24.0f, 16.0f, 1.0f },
    { "limbus", "hanging trim along the eaves", 0.0f, 1.0f, 0.5f,
        0.05f },
    { "attritus", "wear (dirt, frayed hem, holes)", 0.0f, 1.0f, 0.2f,
        0.05f },
    { "panniculi", "patches", 0.0f, 10.0f, 2.0f, 1.0f },
    { "funes", "guy ropes and pegs (0 no, 1 yes)", 0.0f, 1.0f, 1.0f,
        1.0f },
    { "vexillum", "flag (0 no, 1 yes)", 0.0f, 1.0f, 1.0f, 1.0f },
    { "lucerna", "lantern (0 no, 1 yes)", 0.0f, 1.0f, 1.0f, 1.0f }
};

/* pannus primus, alter, ornatus (sRGB) */
hic_manens constans f32 COLORES[PANNI][III][III] = {
    { { 178.0f, 50.0f, 46.0f }, { 238.0f, 220.0f, 182.0f },
      { 216.0f, 160.0f, 60.0f } },
    { { 60.0f, 110.0f, 76.0f }, { 228.0f, 216.0f, 172.0f },
      { 194.0f, 118.0f, 54.0f } },
    { { 40.0f, 120.0f, 128.0f }, { 240.0f, 228.0f, 198.0f },
      { 224.0f, 134.0f, 66.0f } },
    { { 112.0f, 60.0f, 122.0f }, { 228.0f, 198.0f, 152.0f },
      { 234.0f, 182.0f, 80.0f } },
    { { 54.0f, 72.0f, 136.0f }, { 218.0f, 222.0f, 228.0f },
      { 208.0f, 164.0f, 82.0f } },
    { { 214.0f, 148.0f, 54.0f }, { 246.0f, 230.0f, 188.0f },
      { 152.0f, 62.0f, 42.0f } },
    { { 218.0f, 200.0f, 162.0f }, { 198.0f, 176.0f, 136.0f },
      { 126.0f, 84.0f, 50.0f } },
    { { 168.0f, 120.0f, 78.0f }, { 142.0f, 96.0f, 60.0f },
      { 80.0f, 50.0f, 38.0f } }
};

/* latera hexagoni: sinus et cosinus sine functione */
hic_manens constans f32 HEXAGONUM[VI][II] = {
    { 1.0f, 0.0f }, { 0.5f, 0.8660254f }, { -0.5f, 0.8660254f },
    { -1.0f, 0.0f }, { -0.5f, -0.8660254f }, { 0.5f, -0.8660254f }
};

#define PI_DUPLEX         3.14159265358979323846
#define TONI              IV       /* tres soliti, quartus sordidus */
#define TONUS_SORDIDUS    III
#define COLUMNAE_MAXIMAE  XCVI
#define ORDINES_MAXIMI    XVI
#define ORA_INITIUM       0.92f    /* infra hoc ora colorata */
#define TECTI_PARS        0.62f    /* cantherius cum pariete */
#define TABERNAE_PROCURSUS 0.45f   /* velum ante postes */
#define ARCUUM_SPATIA     III

#define RIVUS_VELI        1u       /* + genus veli */
#define RIVUS_PANNICULI   101u
#define RIVUS_VARIANDI    102u

nomen enumeratio {
    VELUM_LATUS = ZEPHYRUM,   /* cantherius, arcus; signum: latus */
    VELUM_TERGUM,
    VELUM_FRONS,              /* ala ostii; signum: latus */
    VELUM_CONUS,
    VELUM_CONI_ALA,
    VELUM_TECTUM,             /* papilio */
    VELUM_MURUS,
    VELUM_MURI_ALA,
    VELUM_TABERNA,
    VELUM_TABERNAE_TERGUM,
    VELUM_TABERNAE_LATUS
} VelumGenus;

nomen structura {
    StatuaStructor* s;
              Sors  basis;
               s32  forma;
               f32  semilatus;      /* x */
               f32  semilongitudo;  /* z */
               f32  altitudo;
               f32  paries;         /* unitates */
               s32  latera;
               s32  ostii_latera;   /* quot latera ostium teneat */
               f32  apertura;
               f32  flexus;
               s32  fasciae;
               f32  limbus;
               f32  attritus;
               s32  pannus[II][TONI];
               s32  intus[II];
               s32  ornatus;
               s32  lignum;
               s32  funis;
               s32  ferrum;
} Opus;


/* ==================================================
 * Adiutores
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior s32
_integer (
    f32 valor)
{
    redde (s32)(valor + 0.5f);
}

/* 0 in finibus, 1 in medio */
interior f32
_arcus (
    f32 t)
{
    redde 4.0f * t * (1.0f - t);
}

interior f32
_pars_fracta (
    f32 t)
{
    redde t - (f32)floor((f64)t);
}

/* pertica aut funis: III aut VI latera, sine sinu */
interior vacuum
_fustis (
                  Opus* o,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  radius_a,
                   f32  radius_b,
                   s32  gradus)
{
    StereometriaVector axis = stereometria_subtrahere(b, a);
    StereometriaVector medium;
    StereometriaVector u;
    StereometriaVector w;
                   s32 k;

    si (stereometria_longitudo(axis) < 1.0e-4f)
    {
        redde;
    }
    axis    = stereometria_normalizare(axis);
    medium  = stereometria_miscere(a, b, 0.5f);
    u       = axis.y > 0.9f || axis.y < -0.9f ? _v(1.0f, 0.0f, 0.0f)
        : _v(0.0f, 1.0f, 0.0f);
    u = stereometria_normalizare(stereometria_crux(axis, u));
    w = stereometria_crux(axis, u);
    per (k = ZEPHYRUM; k < (s32)VI; k += gradus)
    {
              constans f32* p = HEXAGONUM[k];
              constans f32* q = HEXAGONUM[(k + gradus) % (s32)VI];
        StereometriaVector  c = stereometria_addere(
            stereometria_scalare(u, p[ZEPHYRUM]),
            stereometria_scalare(w, p[I]));
        StereometriaVector d = stereometria_addere(
            stereometria_scalare(u, q[ZEPHYRUM]),
            stereometria_scalare(w, q[I]));
        StereometriaVector a0 = stereometria_addere(a,
            stereometria_scalare(c, radius_a));
        StereometriaVector a1 = stereometria_addere(a,
            stereometria_scalare(d, radius_a));
        StereometriaVector b0 = stereometria_addere(b,
            stereometria_scalare(c, radius_b));
        StereometriaVector b1 = stereometria_addere(b,
            stereometria_scalare(d, radius_b));

        statua_structor_triangulum(o->s, materia, a0, a1, b1, medium,
            NIHIL);
        statua_structor_triangulum(o->s, materia, a0, b1, b0, medium,
            NIHIL);
        statua_structor_triangulum(o->s, materia, b, b0, b1, medium,
            NIHIL);
        statua_structor_triangulum(o->s, materia, a, a0, a1, medium,
            NIHIL);
    }
}

/* triangulum utrimque pictum: exterior et interior materia */
interior vacuum
_bifrons (
                  Opus* o,
                   s32  exterior,
                   s32  interna,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  intus)
{
    StereometriaVector m = stereometria_scalare(stereometria_addere(a,
        stereometria_addere(b, c)), 1.0f / 3.0f);
    /* punctum speculatum: facies altera */
    StereometriaVector foris = stereometria_subtrahere(
        stereometria_scalare(m, 2.0f), intus);

    statua_structor_triangulum(o->s, exterior, a, b, c, intus, NIHIL);
    statua_structor_triangulum(o->s, interna, a, b, c, foris, NIHIL);
}


/* ==================================================
 * Superficies: punctum veli ad (u, v); v 0 summum, 1 imum
 * ================================================== */

/* quantum ostium ad ordinem v pateat: angustum in summo, ad vinculum
 * (v 0.6) latissimum, infra paulum recidit */
interior f32
_hiatus (
    constans Opus* o,
              f32  v,
              f32  initium)
{
    f32 t = (v - initium) / 0.45f;
    f32 e;

    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    e = o->apertura * 0.86f * t * (2.0f - t);
    si (v > 0.6f)
    {
        e *= 1.0f - 0.45f * (v - 0.6f);
    }
    redde e;
}

/* semilatitudo et altitudo sectionis transversae */
interior vacuum
_sectio (
    constans Opus* o,
              f32  u,
              f32  v,
              f32* latus,
              f32* altum)
{
    f32 t;
    f32 summum;
    f32 sinus;

    si (o->forma == GENITOR_TENTORIUM_ARCUS)
    {
        f64 si_a;
        f64 co_a;
        f32 r = 1.0f - 0.11f * o->flexus * _arcus(_pars_fracta(u
            * (f32)ARCUUM_SPATIA));

        mathematica_sinus_cosinus((f64)(1.0f - v) * PI_DUPLEX * 0.5,
            &si_a, &co_a);
        *latus  = o->semilatus * (f32)sqrt(co_a) * (0.35f + 0.65f
            * (f32)co_a) * r;
        *latus = v >= 1.0f ? o->semilatus * r : *latus;
        *altum = o->altitudo * (f32)si_a * r;
        redde;
    }
    summum = o->altitudo * (1.0f - 0.09f * o->flexus * _arcus(u));
    si (o->paries > 0.0f && v > TECTI_PARS)
    {
        t       = (v - TECTI_PARS) / (1.0f - TECTI_PARS);
        *latus  = o->semilatus * (1.0f + 0.05f * t);
        *altum  = o->paries * (1.0f - t);
        redde;
    }
    t      = o->paries > 0.0f ? v / TECTI_PARS : v;
    sinus  = 0.1f * o->flexus * o->altitudo * _arcus(t)
        * (0.35f + 0.65f * _arcus(u));
    *latus = o->semilatus * t - 0.75f * sinus * t;
    *altum = summum + (o->paries - summum) * t - 0.65f * sinus;
    *altum = *altum < 0.0f ? 0.0f : *altum;
}

/* circuitus polygonius: @angulus a fronte (+z); @arcus: 0 in angulis
 * polygoni, 1 in medio latere */
interior vacuum
_circuitus (
    constans Opus* o,
              f64  angulus,
              f32* x,
              f32* z,
              f32* arcus)
{
    f64 passus  = 2.0 * PI_DUPLEX / (f64)o->latera;
    f64 g       = angulus / passus + 0.5;
    f64 si_a;
    f64 co_a;
    f64 r;

    g -= floor(g);
    r = 1.0 / mathematica_cosinus((g - 0.5) * passus);
    mathematica_sinus_cosinus(angulus, &si_a, &co_a);
    *x      = (f32)(si_a * r) * o->semilatus;
    *z      = (f32)(co_a * r) * o->semilongitudo;
    *arcus  = _arcus((f32)g);
}

/* angulus ad u: latera extra ostium (@integer: omnia) */
interior f64
_angulus (
    constans Opus* o,
              f32  u,
              b32  integer_circuitus)
{
    f64 semi = PI_DUPLEX * (f64)(integer_circuitus ? I
        : o->ostii_latera) / (f64)o->latera;

    si (integer_circuitus)
    {
        redde (f64)u * 2.0 * PI_DUPLEX - semi;
    }
    redde semi + (f64)u * 2.0 * (PI_DUPLEX - semi);
}

interior f32
_tabernae_frons (
    constans Opus* o)
{
    redde o->altitudo * (0.62f + 0.2f * o->paries / o->altitudo);
}

interior f32
_tabernae_altum (
    constans Opus* o,
              f32  u,
              f32  v)
{
    redde o->altitudo + (_tabernae_frons(o) - o->altitudo) * v
        - o->flexus * o->altitudo * (0.05f * _arcus(v)
            + 0.04f * _arcus(u) * (0.3f + 0.7f * v));
}

interior StereometriaVector
_punctum (
    constans Opus* o,
       VelumGenus  genus,
              f32  signum,
              f32  u,
              f32  v)
{
    f32 a = 0.0f;
    f32 b = 0.0f;
    f32 f = 0.0f;
    f32 r;
    f32 y;

    commutatio (genus)
    {
        casus VELUM_LATUS:
            _sectio(o, u, v, &a, &b);
            redde _v(signum * a, b, (2.0f * u - 1.0f)
                * o->semilongitudo * (1.0f + 0.05f * v));
        casus VELUM_TERGUM:
            _sectio(o, 0.0f, v, &a, &b);
            f = 2.0f * u - 1.0f;
            redde _v(f * a, b, -o->semilongitudo * (1.0f + 0.05f * v)
                + 0.14f * o->flexus * (1.0f - f * f) * _arcus(v));
        casus VELUM_FRONS:
            _sectio(o, 1.0f, v, &a, &b);
            r  = _hiatus(o, v, 0.14f);
            f  = r + (1.0f - r) * u;
            /* margo soluta foras plicatur */
            redde _v(signum * f * a, b, o->semilongitudo
                * (1.0f + 0.05f * v) + 0.4f * o->apertura * v
                * (1.0f - u) * (1.0f - u));
        casus VELUM_CONUS:
        casus VELUM_CONI_ALA:
            si (genus == VELUM_CONUS)
            {
                _circuitus(o, _angulus(o, u, FALSUM), &a, &b, &f);
                r = 0.0f;
            }
            alioquin
            {
                r = _hiatus(o, v, 0.3f);
                _circuitus(o, (f64)(signum * (r + (1.0f - r) * u))
                    * PI_DUPLEX * (f64)o->ostii_latera
                    / (f64)o->latera, &a, &b, &f);
                r = 0.16f * o->apertura * v * (1.0f - u) * (1.0f - u);
            }
            r += (0.06f + 0.94f * v) * (1.0f - 0.13f * o->flexus * f
                * (0.35f + 0.65f * _arcus(v)));
            redde _v(a * r, o->altitudo * (1.0f - v), b * r);
        casus VELUM_TECTUM:
            _circuitus(o, _angulus(o, u, VERUM), &a, &b, &f);
            r  = 1.12f * v;
            y  = (1.0f - v) * (1.0f - o->flexus * 0.75f * v);
            y  = o->paries + (o->altitudo - o->paries)
                * (y - 0.1f * o->flexus * f * v);
            redde _v(a * r, y, b * r);
        casus VELUM_MURUS:
            _circuitus(o, _angulus(o, u, FALSUM), &a, &b, &f);
            r = 1.0f + 0.04f * v - 0.05f * o->flexus * f * _arcus(v);
            redde _v(a * r, (o->paries + 0.05f) * (1.0f - v), b * r);
        casus VELUM_MURI_ALA:
            r = _hiatus(o, v, 0.0f);
            _circuitus(o, (f64)(signum * (r + (1.0f - r) * u))
                * PI_DUPLEX * (f64)o->ostii_latera / (f64)o->latera,
                &a, &b, &f);
            r = 1.0f + 0.04f * v + 0.12f * o->apertura * v
                * (1.0f - u) * (1.0f - u);
            redde _v(a * r, (o->paries + 0.05f) * (1.0f - v), b * r);
        casus VELUM_TABERNA:
            redde _v((2.0f * u - 1.0f) * o->semilatus * 1.08f,
                _tabernae_altum(o, u, v), o->semilongitudo * (2.0f * v
                    - 1.0f) + TABERNAE_PROCURSUS * v - 0.08f
                    * (1.0f - v));
        casus VELUM_TABERNAE_TERGUM:
            f = 2.0f * u - 1.0f;
            redde _v(f * o->semilatus, (o->altitudo - 0.06f)
                * (1.0f - v), -o->semilongitudo - 0.1f * o->flexus
                * _arcus(v) * _arcus(u));
        casus VELUM_TABERNAE_LATUS:
            /* latera ad medium solum veniunt, si frons patet */
            f = u * (o->apertura > 0.5f ? 0.5f : 1.0f);
            r = o->semilatus * (1.0f - 0.04f * o->flexus * _arcus(v));
            redde _v(signum * r, (_tabernae_altum(o, 0.0f, f) - 0.05f)
                * (1.0f - v), o->semilongitudo * (2.0f * f - 1.0f));
        ordinarius:
            frange;
    }
    redde _v(0.0f, 0.0f, 0.0f);
}

/* punctum a quo facies exterior aversa est */
interior StereometriaVector
_intus (
         constans Opus* o,
            VelumGenus  genus,
    StereometriaVector  m)
{
    commutatio (genus)
    {
        casus VELUM_LATUS:
            redde _v(0.0f, m.y * 0.3f, m.z);
        casus VELUM_TERGUM:
        casus VELUM_FRONS:
            redde _v(m.x, m.y, 0.0f);
        casus VELUM_TABERNA:
            redde _v(m.x, m.y - 1.0f, m.z);
        casus VELUM_TABERNAE_TERGUM:
            redde _v(m.x, m.y, m.z + 1.0f);
        casus VELUM_TABERNAE_LATUS:
            redde _v(0.0f, m.y, m.z);
        casus VELUM_TECTUM:
            redde _v(0.0f, o->paries - 1.0f, 0.0f);
        ordinarius:
            redde _v(0.0f, m.y * 0.6f, 0.0f);
    }
}


/* ==================================================
 * Vela
 * ================================================== */

/* @fasciae: ZEPHYRUM = color primus ubique
 * @ora:     ordo imus ornatu tingitur et attritu laceratur */
interior vacuum
_velum (
          Opus* o,
    VelumGenus  genus,
           f32  signum,
           s32  columnae,
           s32  ordines,
           s32  fasciae,
           b32  ora)
{
    StereometriaVector puncta[ORDINES_MAXIMI + I][COLUMNAE_MAXIMAE + I];
                  Sors sors = sors_derivare(&o->basis,
                      (i64)(RIVUS_VELI + (i32)genus * II + (signum
                          > 0.0f ? I
                      : ZEPHYRUM)));
                   s32 i;
                   s32 j;

    columnae  = columnae > (s32)COLUMNAE_MAXIMAE
        ? (s32)COLUMNAE_MAXIMAE : columnae;
    ordines   = ordines > (s32)ORDINES_MAXIMI ? (s32)ORDINES_MAXIMI
        : ordines;
    per (j = ZEPHYRUM; j <= ordines; j++)
    {
        f32 v = (f32)j / (f32)ordines;

        si (ora)
        {
            v = j == ordines ? 1.0f : ORA_INITIUM * (f32)j
                / (f32)(ordines - I);
        }
        per (i = ZEPHYRUM; i <= columnae; i++)
        {
            puncta[j][i] = _punctum(o, genus, signum, (f32)i
                / (f32)columnae, v);
        }
    }
    si (ora)
    {
        /* ora lacera; fines columnarum manent, vela vicina tangunt */
        per (i = I; i < columnae; i++)
        {
            puncta[ordines][i].y += sors_f32(&sors) * o->attritus
                * 0.22f;
        }
    }
    per (i = ZEPHYRUM; i < columnae; i++)
    {
        s32 c      = fasciae > ZEPHYRUM
            ? ((i * fasciae) / columnae) % (s32)II : ZEPHYRUM;
        s32 tonus  = (s32)sors_intra(&sors, TONUS_SORDIDUS);
        /* lutum ab ora per columnam ascendit */
        s32 lutum  = ordines - I - (s32)(sors_f32(&sors) * o->attritus
            * 0.6f * (f32)ordines + 0.5f);

        per (j = ZEPHYRUM; j < ordines; j++)
        {
            StereometriaVector p = puncta[j][i];
            StereometriaVector q = puncta[j][i + I];
            StereometriaVector r = puncta[j + I][i + I];
            StereometriaVector t = puncta[j + I][i];
            StereometriaVector m = stereometria_scalare(
                stereometria_addere(stereometria_addere(p, q),
                stereometria_addere(r, t)), 0.25f);
            StereometriaVector n = _intus(o, genus, m);
                           s32 materia;
                           f32 x = sors_f32(&sors);

            /* foramina in panno valde attrito, numquam in margine */
            si (   o->attritus > 0.5f && x > 1.0f - 0.07f * o->attritus
                && j > ZEPHYRUM && j < ordines - I && i > ZEPHYRUM
                && i < columnae - I && columnae > (s32)V)
            {
                perge;
            }
            materia = o->pannus[c][ora && j >= lutum
                ? TONUS_SORDIDUS : tonus];
            si (ora && j == ordines - I)
            {
                materia = o->ornatus;
            }
            _bifrons(o, materia, o->intus[c], p, q, r, n);
            _bifrons(o, materia, o->intus[c], p, r, t, n);
        }
    }
}

/* margo alae: pannus convolutus et ligatus */
interior vacuum
_marginem_volvere (
          Opus* o,
    VelumGenus  genus,
           f32  signum,
           f32  initium)
{
    StereometriaVector p = _punctum(o, genus, signum, 0.0f, initium);
                   s32 k;

    per (k = I; k <= (s32)VIII; k++)
    {
        StereometriaVector q = _punctum(o, genus, signum, 0.0f, initium
            + (0.985f - initium) * (f32)k / 8.0f);

        _fustis(o, o->ornatus, p, q, 0.05f, 0.05f, I);
        p = q;
    }
}

/* limbus pinnatus sub ora: lingua quaeque in apicem desinit */
interior vacuum
_limbum_suspendere (
          Opus* o,
    VelumGenus  genus,
           f32  signum,
           f32  v,
           s32  linguae)
{
    f32 longa = 0.12f + 0.34f * o->limbus;
    s32 k;

    si (o->limbus <= 0.0f)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < linguae; k++)
    {
        StereometriaVector a  = _punctum(o, genus, signum, (f32)k
            / (f32)linguae, v);
        StereometriaVector b  = _punctum(o, genus, signum, (f32)(k + I)
            / (f32)linguae, v);
        StereometriaVector m   = stereometria_miscere(a, b, 0.5f);
        StereometriaVector n   = _intus(o, genus, m);
        StereometriaVector a1  = a;
        StereometriaVector b1  = b;
                       s32 c   = o->pannus[(k + I) % (s32)II][ZEPHYRUM];

        /* limbus verticalis: introrsum ad axem */
        n.y   = m.y;
        si (genus == VELUM_TABERNA)
        {
            n = _v(m.x, m.y, m.z - 1.0f);
        }
        si (genus == VELUM_LATUS)
        {
            /* foras a pariete, quem aliter secaret */
            a1.x  += signum * 0.1f;
            b1.x  += signum * 0.1f;
            m.x   += signum * 0.12f;
        }
        a1.y  -= 0.55f * longa;
        b1.y  -= 0.55f * longa;
        m.y   -= longa;
        _bifrons(o, c, c, a, b, b1, n);
        _bifrons(o, c, c, a, b1, a1, n);
        _bifrons(o, c, c, a1, b1, m, n);
        /* vitta super limbum */
        _fustis(o, o->ornatus, a, b, 0.035f, 0.035f, II);
    }
}

/* panniculi super velum assuti */
interior vacuum
_panniculos_assuere (
          Opus* o,
    VelumGenus  genus,
           s32  numerus)
{
    Sors sors = sors_derivare(&o->basis, (i64)RIVUS_PANNICULI);
     s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 signum  = sors_intra(&sors, II) ? 1.0f : -1.0f;
        f32 u       = 0.12f + 0.72f * sors_f32(&sors);
        /* cantherius cum pariete plicam ad TECTI_PARS habet */
        f32 v      = genus == VELUM_LATUS && o->paries > 0.0f
            ? 0.12f + 0.3f * sors_f32(&sors)
            : 0.3f + 0.45f * sors_f32(&sors);
        /* latera fere aequalia in unitatibus, quamvis velum latum */
        f32 latum     = genus == VELUM_TECTUM || genus == VELUM_CONUS
            ? 0.035f : 0.09f;
        f32 altum     = 0.1f + 0.05f * sors_f32(&sors);
        s32 materia = sors_intra(&sors, III) ? o->pannus[sors_intra(
            &sors, II)][TONUS_SORDIDUS] : o->ornatus;
        StereometriaVector p[IV];
        StereometriaVector m;
        StereometriaVector n;
        StereometriaVector normalis;
                       s32 i;

        latum           *= 0.8f + 0.4f * sors_f32(&sors);
        p[ZEPHYRUM]  = _punctum(o, genus, signum, u, v);
        p[I]         = _punctum(o, genus, signum, u + latum, v
            + 0.03f * sors_f32(&sors));
        p[II]        = _punctum(o, genus, signum, u + latum, v + altum);
        p[III]       = _punctum(o, genus, signum, u
            + 0.2f * latum * sors_f32(&sors), v + altum);
        m = stereometria_scalare(stereometria_addere(
            stereometria_addere(p[ZEPHYRUM], p[I]),
            stereometria_addere(p[II], p[III])), 0.25f);
        n         = _intus(o, genus, m);
        normalis  = stereometria_crux(stereometria_subtrahere(
            p[II], p[ZEPHYRUM]), stereometria_subtrahere(p[III],
            p[I]));
        normalis  = stereometria_normalizare(normalis);
        si (stereometria_productum(normalis, stereometria_subtrahere(m,
            n)) < 0.0f)
        {
            normalis = stereometria_scalare(normalis, -1.0f);
        }
        per (i = ZEPHYRUM; i < (s32)IV; i++)
        {
            p[i] = stereometria_addere(p[i], stereometria_scalare(
                normalis, 0.035f));
        }
        statua_structor_triangulum(o->s, materia, p[ZEPHYRUM], p[I],
            p[II], n, NIHIL);
        statua_structor_triangulum(o->s, materia, p[ZEPHYRUM], p[II],
            p[III], n, NIHIL);
        /* suturae */
        per (i = ZEPHYRUM; i < (s32)IV; i++)
        {
            _fustis(o, o->funis, p[i], p[(i + I) % (s32)IV], 0.012f,
                0.012f, II);
        }
    }
}


/* ==================================================
 * Supellex
 * ================================================== */

/* funis paulum pendens a summo ad paxillum in humo */
interior vacuum
_funem_tendere (
                  Opus* o,
    StereometriaVector  a,
                   f32  x,
                   f32  z)
{
    StereometriaVector b = _v(x, 0.08f, z);
    StereometriaVector m = stereometria_miscere(a, b, 0.5f);
    StereometriaVector d = _v(x - a.x, 0.0f, z - a.z);

    m.y  -= 0.05f * stereometria_longitudo(d);
    d    = stereometria_scalare(stereometria_normalizare(d), 0.09f);
    _fustis(o, o->funis, a, m, 0.016f, 0.016f, II);
    _fustis(o, o->funis, m, b, 0.016f, 0.016f, II);
    _fustis(o, o->lignum, _v(x - d.x * 0.5f, -0.05f, z - d.z * 0.5f),
        _v(x + d.x, 0.22f, z + d.z), 0.03f, 0.04f, II);
}

interior vacuum
_vexillum_figere (
                  Opus* o,
    StereometriaVector  a)
{
         StereometriaVector b         = _v(a.x, a.y + 0.85f, a.z);
    hic_manens constans f32 UNDA[IV]  = { 0.0f, 0.09f, -0.04f, 0.06f };
                        s32 k;

    _fustis(o, o->lignum, a, b, 0.03f, 0.022f, I);
    statua_structor_gleba(o->s, o->ornatus, _v(b.x, b.y + 0.03f, b.z),
        _v(0.06f, 0.07f, 0.06f), 0.0f, I);
    per (k = ZEPHYRUM; k < (s32)III; k++)
    {
                       f32 x0 = (f32)k * 0.24f;
                       f32 x1 = (f32)(k + I) * 0.24f;
                       f32 h0 = 0.19f * (1.0f - (f32)k / 3.0f);
                       f32 h1 = 0.19f * (1.0f - (f32)(k + I) / 3.0f);
                       f32 m0 = b.y - 0.24f - 0.05f * (f32)k;
                       f32 m1 = b.y - 0.24f - 0.05f * (f32)(k + I);
        StereometriaVector p = _v(b.x + x0, m0 + h0, b.z + UNDA[k]);
        StereometriaVector q = _v(b.x + x1, m1 + h1, b.z + UNDA[k + I]);
        StereometriaVector r = _v(b.x + x1, m1 - h1, b.z + UNDA[k + I]);
        StereometriaVector t = _v(b.x + x0, m0 - h0, b.z + UNDA[k]);
        StereometriaVector n = _v(b.x + x0, m0, b.z - 5.0f);
                       s32 c = o->pannus[k % (s32)II][ZEPHYRUM];

        _bifrons(o, c, c, p, q, r, n);
        _bifrons(o, c, c, p, r, t, n);
    }
}

/* lucerna ex puncto pendens */
interior vacuum
_lucernam_suspendere (
                  Opus* o,
    StereometriaVector  a)
{
    s32 lux = statua_structor_materia(o->s, 255.0f, 206.0f, 116.0f,
        FALSUM);

    _fustis(o, o->ferrum, a, _v(a.x, a.y - 0.16f, a.z), 0.012f, 0.012f,
        II);
    _fustis(o, o->ferrum, _v(a.x, a.y - 0.25f, a.z), _v(a.x,
        a.y - 0.14f, a.z), 0.12f, 0.03f, I);
    _fustis(o, lux, _v(a.x, a.y - 0.45f, a.z), _v(a.x, a.y - 0.25f,
        a.z), 0.07f, 0.09f, I);
    _fustis(o, o->ferrum, _v(a.x, a.y - 0.49f, a.z), _v(a.x,
        a.y - 0.45f, a.z), 0.1f, 0.1f, I);
    (vacuum)statua_structor_materia_nivalis(o->s, lux, FALSUM);
}

/* lucerna in pertica curvata iuxta ostium */
interior vacuum
_lucernam_statuere (
    Opus* o,
     f32  x,
     f32  z)
{
    _fustis(o, o->lignum, _v(x, 0.0f, z), _v(x, 1.75f, z), 0.045f,
        0.035f, I);
    _fustis(o, o->lignum, _v(x, 1.72f, z), _v(x + 0.32f, 1.9f, z),
        0.035f, 0.025f, I);
    _lucernam_suspendere(o, _v(x + 0.3f, 1.88f, z));
}

/* tapes: humus intus colorata, ante ostium paulum procurrit */
interior vacuum
_tapetem_sternere (
    Opus* o,
     f32  latus,
     f32  a,
     f32  b)
{
    f32 m = (a + b) * 0.5f;

    statua_structor_capsa(o->s, o->ornatus, _v(0.0f, 0.0f, m),
        _v(latus, 0.03f, b - a));
    statua_structor_capsa(o->s, o->pannus[ZEPHYRUM][ZEPHYRUM],
        _v(0.0f, 0.0f, m), _v(latus * 0.8f, 0.045f, (b - a) * 0.86f));
}


/* ==================================================
 * Figurae
 * ================================================== */

/* columnae quae et fascias et plicas capiant */
interior s32
_columnae (
    s32 fasciae,
    s32 spatia,
    s32 minimum)
{
    s32 n = fasciae > spatia ? fasciae : spatia;
    s32 k = n;

    dum (   k < minimum || (fasciae > ZEPHYRUM && k % fasciae
        != ZEPHYRUM))
    {
        k = k < minimum && (fasciae < I || k % fasciae == ZEPHYRUM)
            ? k + (fasciae > ZEPHYRUM ? fasciae : I) : k + I;
    }
    redde k;
}

/* cantherius et arcus */
interior vacuum
_oblongum_struere (
    Opus* o,
     b32  funes)
{
                   b32 arcus    = o->forma == GENITOR_TENTORIUM_ARCUS;
                   s32 spatia   = arcus ? (s32)ARCUUM_SPATIA * (s32)IV
                       : (s32)VIII;
                   s32 columnae = _columnae(o->fasciae, spatia, spatia);
                   s32 ordines  = o->paries > 0.0f || arcus ? (s32)XIII
                       : (s32)IX;
                   f32 z        = o->semilongitudo;
    StereometriaVector p;
    StereometriaVector q;
                   s32 k;
                   s32 j;
                   f32 g;

    per (k = -I; k <= (s32)I; k += II)
    {
        g = (f32)k;
        _velum(o, VELUM_LATUS, g, columnae, ordines, o->fasciae, VERUM);
        _velum(o, VELUM_FRONS, g, IV, ordines, ZEPHYRUM, VERUM);
        _marginem_volvere(o, VELUM_FRONS, g, 0.14f);
        si (o->paries > 0.0f)
        {
            _limbum_suspendere(o, VELUM_LATUS, g, TECTI_PARS,
                o->fasciae > ZEPHYRUM ? o->fasciae : (s32)VIII);
        }
        si (arcus)
        {
            /* arcus lignei in frontibus nudi, medii sub panno */
            per (j = ZEPHYRUM; j <= (s32)ARCUUM_SPATIA; j++)
            {
                f32 u = (f32)j / (f32)ARCUUM_SPATIA;
                s32 i;

                p = _punctum(o, VELUM_LATUS, g, u, 0.0f);
                per (i = I; i <= (s32)XII; i++)
                {
                    q = _punctum(o, VELUM_LATUS, g, u, (f32)i / 12.0f);
                    _fustis(o, o->lignum, p, q, 0.05f, 0.05f, I);
                    p = q;
                }
            }
        }
        alioquin
        {
            /* perticae decussatae in utraque fronte */
            per (j = -I; j <= (s32)I; j += II)
            {
                f32 w = (f32)j * (z + 0.07f);
                f32 x = o->semilatus;

                si (o->paries > 0.0f)
                {
                    _fustis(o, o->lignum, _v(g * x * 1.03f, 0.0f, w),
                        _v(g * x, o->paries + 0.06f, w), 0.05f, 0.045f,
                        I);
                    p = _v(g * x, o->paries, w);
                }
                alioquin
                {
                    p = _v(g * x * 1.03f, 0.0f, w * 1.03f);
                }
                q = _v(0.0f, o->altitudo + 0.02f, w);
                q = stereometria_addere(q, stereometria_scalare(
                    stereometria_normalizare(stereometria_subtrahere(q,
                    p)), 0.38f));
                _fustis(o, o->lignum, p, q, 0.055f, 0.04f, I);
            }
        }
        si (funes)
        {
            per (j = -I; j <= (s32)I; j += II)
            {
                _funem_tendere(o, _v(0.0f, o->altitudo, (f32)j * z),
                    g * o->semilatus * 1.05f, (f32)j * (z + 1.0f));
            }
            per (j = ZEPHYRUM; j <= (s32)III; j++)
            {
                p = _punctum(o, VELUM_LATUS, g, (f32)j / 3.0f, 1.0f);
                _funem_tendere(o, _v(p.x, 0.14f, p.z), p.x + g * 0.22f,
                    p.z);
            }
        }
    }
    _velum(o, VELUM_TERGUM, 1.0f, VIII, ordines, ZEPHYRUM, VERUM);
    /* culmen: pertica cum panno flectitur */
    p    = _punctum(o, VELUM_LATUS, 1.0f, 0.0f, 0.0f);
    p.z  -= 0.25f;
    per (k = ZEPHYRUM; k <= (s32)VI; k++)
    {
        q    = _punctum(o, VELUM_LATUS, 1.0f, (f32)k / 6.0f, 0.0f);
        q.y  += 0.02f;
        q.z  += k == (s32)VI ? 0.45f : 0.0f;
        _fustis(o, o->lignum, p, q, 0.055f, 0.055f, I);
        p = q;
    }
}

interior vacuum
_rotundum_struere (
    Opus* o,
     b32  funes)
{
                   b32 conus  = o->forma == GENITOR_TENTORIUM_CONUS;
                   s32 muri   = o->latera - o->ostii_latera;
    /* fasciae per latus: integrae, ut in angulis mutentur */
                   s32 lateris = o->fasciae > ZEPHYRUM ? (o->fasciae
                       + o->latera / (s32)II) / o->latera : ZEPHYRUM;
                   s32 partes;
                   s32 k;
                   f32 x;
                   f32 z;
                   f32 f;

    lateris  = o->fasciae > ZEPHYRUM && lateris < I ? (s32)I : lateris;
    lateris  = o->latera <= (s32)VI && lateris == (s32)I ? (s32)II
        : lateris;
    lateris  = lateris * o->latera * (s32)II > (s32)COLUMNAE_MAXIMAE
        ? (s32)COLUMNAE_MAXIMAE / (o->latera * (s32)II) : lateris;
    partes   = lateris < (s32)II ? (s32)II : lateris;
    partes   = o->latera <= (s32)VI && partes < (s32)IV
        ? (s32)IV : partes;
    partes   = lateris > ZEPHYRUM && partes % lateris != ZEPHYRUM
        ? lateris * (s32)II : partes;
    _velum(o, conus ? VELUM_CONUS : VELUM_MURUS, 1.0f, muri * partes,
        conus ? IX : VI, muri * lateris, VERUM);
    per (k = -I; k <= (s32)I; k += II)
    {
        VelumGenus ala = conus ? VELUM_CONI_ALA : VELUM_MURI_ALA;

        _velum(o, ala, (f32)k, V, IX, ZEPHYRUM, VERUM);
        _marginem_volvere(o, ala, (f32)k, conus ? 0.3f : 0.02f);
    }
    si (!conus)
    {
        s32 linguae = o->latera * (lateris > ZEPHYRUM ? lateris
            : (s32)II);

        dum (linguae < (s32)XVI)
        {
            linguae *= II;
        }
        _velum(o, VELUM_TECTUM, 1.0f, o->latera * partes, VIII,
            o->latera * lateris, FALSUM);
        _limbum_suspendere(o, VELUM_TECTUM, 1.0f, 1.0f, linguae);
        _fustis(o, o->lignum, _v(0.0f, 0.0f, 0.0f), _v(0.0f,
            o->altitudo + 0.12f, 0.0f), 0.07f, 0.05f, I);
        statua_structor_gleba(o->s, o->ornatus, _v(0.0f, o->altitudo
            + 0.1f, 0.0f), _v(0.13f, 0.12f, 0.13f), 0.0f, I);
    }
    /* perticae in angulis polygoni */
    per (k = ZEPHYRUM; k < o->latera; k++)
    {
        f64 angulus = ((f64)k + 0.5) * 2.0 * PI_DUPLEX
            / (f64)o->latera;

        _circuitus(o, angulus, &x, &z, &f);
        si (conus)
        {
            StereometriaVector p = _v(x * 0.985f, 0.0f, z * 0.985f);
            StereometriaVector q = _v(-x * 0.06f, o->altitudo * 1.0f,
                -z * 0.06f);

            /* ultra apicem decussantur, quaeque alia longitudine */
            q = stereometria_addere(p, stereometria_scalare(
                stereometria_subtrahere(q, p), 1.08f
                + 0.03f * (f32)(k % (s32)III)));
            _fustis(o, o->lignum, p, q, 0.055f, 0.032f, I);
            si (funes)
            {
                _funem_tendere(o, _v(x, 0.12f, z), x * 1.14f,
                    z * 1.14f);
            }
        }
        alioquin
        {
            _fustis(o, o->lignum, _v(x * 1.06f, 0.0f, z * 1.06f),
                _v(x * 1.06f, o->paries, z * 1.06f), 0.05f, 0.04f, I);
            si (funes)
            {
                _funem_tendere(o, _v(x * 1.12f, o->paries,
                    z * 1.12f), x * 1.6f, z * 1.6f);
            }
        }
    }
}

interior vacuum
_tabernam_struere (
    Opus* o,
     b32  funes)
{
    s32 columnae  = _columnae(o->fasciae, VIII, VIII);
    f32 z         = o->semilongitudo;
    f32 x         = o->semilatus;
    f32 mensa     = z * 0.45f;
    s32 k;

    _velum(o, VELUM_TABERNA, 1.0f, columnae, VIII, o->fasciae, FALSUM);
    _velum(o, VELUM_TABERNAE_TERGUM, 1.0f, VIII, VII, ZEPHYRUM, VERUM);
    _limbum_suspendere(o, VELUM_TABERNA, 1.0f, 1.0f, o->fasciae
        > (s32)IV ? o->fasciae : (s32)X);
    per (k = -I; k <= (s32)I; k += II)
    {
        f32 g      = (f32)k;
        /* postis anterior velum sub ora fert */
        f32 altum  = _tabernae_altum(o, 0.0f, 0.86f);

        _velum(o, VELUM_TABERNAE_LATUS, g, IV, VII, ZEPHYRUM, VERUM);
        _fustis(o, o->lignum, _v(g * x, 0.0f, -z), _v(g * x,
            o->altitudo + 0.12f, -z), 0.06f, 0.05f, I);
        _fustis(o, o->lignum, _v(g * x, 0.0f, z), _v(g * x, altum
            + 0.1f, z), 0.06f, 0.05f, I);
        /* pedes mensae */
        _fustis(o, o->lignum, _v(g * x * 0.72f, 0.0f, mensa),
            _v(g * x * 0.72f, 0.86f, mensa), 0.05f, 0.05f, I);
        si (funes)
        {
            _funem_tendere(o, _v(g * x, altum, z), g * (x + 0.8f),
                z + 0.5f);
            _funem_tendere(o, _v(g * x, o->altitudo, -z), g * (x
                + 0.8f), -z - 0.5f);
        }
    }
    _fustis(o, o->lignum, _v(-x * 1.06f, o->altitudo + 0.02f, -z),
        _v(x * 1.06f, o->altitudo + 0.02f, -z), 0.045f, 0.045f, I);
    /* mensa et mantele */
    statua_structor_capsa(o->s, o->lignum, _v(0.0f, 0.84f, mensa),
        _v(x * 1.7f, 0.08f, 0.62f));
    statua_structor_capsa(o->s, o->pannus[I][ZEPHYRUM], _v(0.0f, 0.9f,
        mensa), _v(x * 0.9f, 0.04f, 0.68f));
    statua_structor_capsa(o->s, o->pannus[I][I], _v(0.0f, 0.5f, mensa
        + 0.335f), _v(x * 0.9f, 0.42f, 0.02f));
    statua_structor_capsa(o->s, o->ornatus, _v(0.0f, 0.46f, mensa
        + 0.335f), _v(x * 0.9f, 0.07f, 0.03f));
}


/* ==================================================
 * Genitor
 * ================================================== */

interior s32
_materia (
             Opus* o,
     constans f32* color,
              f32  vis,
              f32  sordes)
{
    /* sordes: ad lutum */
    f32 r = color[ZEPHYRUM] * vis;
    f32 g = color[I] * vis;
    f32 b = color[II] * vis;

    r += (118.0f - r) * sordes;
    g += (98.0f - g) * sordes;
    b += (74.0f - b) * sordes;
    redde statua_structor_materia(o->s, r > 255.0f ? 255.0f : r,
        g > 255.0f ? 255.0f : g, b > 255.0f ? 255.0f : b, FALSUM);
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    hic_manens constans f32 VIRES[TONI] = { 1.0f, 0.94f, 1.05f,
        0.9f };
               constans f32* v = petitio->valores;
                       Opus  o;
                     Statua* statua;
                        s32  pannus  = _integer(v[PAR_PANNUS]);
                        b32  funes   = v[PAR_FUNES] >= 0.5f;
                        s32  lux     = -I;
                        s32  k;
                        s32  c;
                 VelumGenus  tectum;
                        i32  m;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.s = statua_structor_creare(piscina);
    si (!o.s)
    {
        redde NIHIL;
    }
    sors_seminare(&o.basis, (i64)petitio->semen, ZEPHYRUM);
    o.forma          = _integer(v[PAR_FORMA]);
    o.semilatus      = v[PAR_LATITUDO] * 0.5f;
    o.semilongitudo  = v[PAR_PROFUNDITAS] * 0.5f;
    o.altitudo       = v[PAR_ALTITUDO];
    o.paries         = v[PAR_PARIES] * o.altitudo;
    o.latera         = _integer(v[PAR_LATERA]);
    o.ostii_latera   = o.latera > (s32)X ? (s32)III : (s32)I;
    o.apertura       = v[PAR_APERTURA];
    o.flexus         = v[PAR_FLEXUS];
    o.fasciae        = _integer(v[PAR_FASCIAE]);
    o.limbus         = v[PAR_LIMBUS];
    o.attritus       = v[PAR_ATTRITUS];
    si (o.forma == GENITOR_TENTORIUM_PAPILIO && o.paries < 1.2f)
    {
        /* papilio sine pariete ostium non habet */
        o.paries = 1.2f;
    }
    per (c = ZEPHYRUM; c < (s32)II; c++)
    {
        per (k = ZEPHYRUM; k < (s32)TONI; k++)
        {
            o.pannus[c][k] = _materia(&o, COLORES[pannus][c], VIRES[k],
                k == (s32)TONUS_SORDIDUS ? 0.2f : 0.10f * o.attritus);
        }
        o.intus[c] = _materia(&o, COLORES[pannus][c], 0.5f, 0.1f);
    }
    o.ornatus  = _materia(&o, COLORES[pannus][II], 1.0f,
        0.15f * o.attritus);
    o.lignum   = statua_structor_materia(o.s, 122.0f, 84.0f, 52.0f,
        FALSUM);
    o.funis    = statua_structor_materia(o.s, 206.0f, 184.0f, 138.0f,
        FALSUM);
    o.ferrum   = statua_structor_materia(o.s, 58.0f, 56.0f, 62.0f,
        FALSUM);

    commutatio (o.forma)
    {
        casus GENITOR_TENTORIUM_CONUS:
        casus GENITOR_TENTORIUM_PAPILIO:
            _rotundum_struere(&o, funes);
            tectum = o.forma == GENITOR_TENTORIUM_CONUS ? VELUM_CONUS
                : VELUM_TECTUM;
            frange;
        casus GENITOR_TENTORIUM_TABERNA:
            _tabernam_struere(&o, funes);
            tectum = VELUM_TABERNA;
            frange;
        ordinarius:
            _oblongum_struere(&o, funes);
            tectum = VELUM_LATUS;
            frange;
    }
    _panniculos_assuere(&o, tectum, _integer(v[PAR_PANNICULI]));
    _tapetem_sternere(&o, o.semilatus * (tectum == VELUM_TABERNA
        ? 1.6f : 0.8f), -o.semilongitudo * 0.55f, o.semilongitudo
        + (tectum == VELUM_TABERNA ? 0.1f : 0.55f));
    si (v[PAR_VEXILLUM] >= 0.5f)
    {
        _vexillum_figere(&o, tectum == VELUM_TABERNA
            ? _v(-o.semilatus, o.altitudo, -o.semilongitudo)
            : tectum == VELUM_LATUS
            ? _v(0.0f, o.altitudo, -o.semilongitudo - 0.05f)
            : _v(0.0f, o.altitudo, 0.0f));
    }
    si (v[PAR_LUCERNA] >= 0.5f)
    {
        /* materia lucis proxima est */
        si (tectum == VELUM_LATUS)
        {
            _lucernam_suspendere(&o, _v(0.0f, o.altitudo - 0.02f,
                o.semilongitudo + 0.38f));
        }
        alioquin si (tectum == VELUM_TABERNA)
        {
            _lucernam_suspendere(&o, _v(o.semilatus * 0.62f,
                _tabernae_altum(&o, 0.8f, 0.8f), o.semilongitudo
                * 0.75f));
        }
        alioquin
        {
            _lucernam_statuere(&o, -o.semilatus * 0.85f - 0.15f,
                o.semilongitudo * 1.05f + 0.3f);
        }
        lux = o.ferrum + (s32)I;
    }
    statua = statua_structor_finire(o.s);
    si (statua && lux >= ZEPHYRUM)
    {
        m                             = (i32)lux;
        statua->materiae[m].emissiva  = VERUM;
    }
    redde statua;
}

constans Genitor*
genitor_tentorium (vacuum)
{
    hic_manens constans Genitor TENTORIUM = {
        "tentorium", "tents: ridge, cone, pavilion, market stall, "
        "hooped", PARAMETRA_TENTORII, PARAMETRA, _gignere, NIHIL,
        NIHIL, FALSUM
    };

    redde &TENTORIUM;
}


/* ==================================================
 * Varietas
 * ================================================== */

/* fines valoris in decimis partibus (fasciae, latera: integri) */
nomen structura {
    s32 latitudo[II];
    s32 profunditas[II];
    s32 altitudo[II];
    s32 paries[II];       /* centesimae */
    s32 fasciae[IV];      /* quattuor electiones */
} VarietasFormae;

hic_manens constans VarietasFormae
    VARIETATES[GENITOR_TENTORIUM_FORMAE] = {
    { { 26, 36 }, { 26, 38 }, { 24, 32 }, { 0, 0 }, { 0, 7, 9, 13 } },
    { { 28, 40 }, { 28, 40 }, { 32, 44 }, { 0, 0 }, { 0, 8, 10, 20 } },
    { { 28, 42 }, { 28, 42 }, { 34, 48 }, { 45, 55 },
        { 8, 16, 16, 24 } },
    { { 28, 42 }, { 18, 26 }, { 28, 34 }, { 0, 50 }, { 7, 9, 9, 13 } },
    { { 26, 36 }, { 28, 44 }, { 23, 28 }, { 0, 0 }, { 0, 3, 3, 9 } }
};

hic_manens constans s32 LATERUM_ELECTIONES[VI] = { 4, 6, 8, 8, 10, 12 };

interior f32
_ex_finibus (
              Sors* sors,
      constans s32* fines,
               f32  unitas)
{
    redde (f32)sors_inter(sors, fines[ZEPHYRUM], fines[I]) * unitas;
}

b32
genitor_tentorium_variare (
               i32  semen,
               s32  forma,
    GenitorPetitio* petitio)
{
    constans VarietasFormae* f;
                       Sors  sors;
                        s32  electa;
                        f32* v;

    si (   !petitio || forma < -(s32)I
        || forma >= (s32)GENITOR_TENTORIUM_FORMAE)
    {
        redde FALSUM;
    }
    genitor_petitio_ordinaria(genitor_tentorium(), petitio);
    sors_seminare(&sors, (i64)semen, (i64)RIVUS_VARIANDI);
    /* semper trahitur: forma data cetera non mutat */
    electa = (s32)sors_intra(&sors, GENITOR_TENTORIUM_FORMAE);
    electa = forma < ZEPHYRUM ? electa : forma;
    f = &VARIETATES[electa];
    v = petitio->valores;
    petitio->semen = semen % (GENITOR_SEMEN_MAXIMUM + I);
    v[PAR_FORMA] = (f32)electa;
    v[PAR_PANNUS] = (f32)sors_intra(&sors, PANNI);
    v[PAR_LATITUDO] = _ex_finibus(&sors, f->latitudo, 0.1f);
    v[PAR_PROFUNDITAS] = _ex_finibus(&sors, f->profunditas, 0.1f);
    v[PAR_ALTITUDO] = _ex_finibus(&sors, f->altitudo, 0.1f);
    v[PAR_PARIES] = _ex_finibus(&sors, f->paries, 0.01f);
    v[PAR_LATERA] = (f32)LATERUM_ELECTIONES[sors_intra(&sors,
        VI)];
    v[PAR_APERTURA]   = 0.55f + 0.05f * (f32)sors_intra(&sors, VII);
    v[PAR_FLEXUS]     = 0.35f + 0.05f * (f32)sors_intra(&sors, X);
    v[PAR_FASCIAE]    = (f32)f->fasciae[sors_intra(&sors, IV)];
    v[PAR_LIMBUS]     = 0.3f + 0.1f * (f32)sors_intra(&sors, VI);
    v[PAR_ATTRITUS]   = 0.05f * (f32)sors_intra(&sors, XII);
    v[PAR_PANNICULI]  = (f32)sors_intra(&sors, V);
    v[PAR_FUNES]      = 1.0f;
    v[PAR_VEXILLUM]   = (f32)sors_intra(&sors, II);
    v[PAR_LUCERNA]    = sors_intra(&sors, III) ? 1.0f : 0.0f;
    si (electa == (s32)GENITOR_TENTORIUM_CONUS && v[PAR_LATERA] < 6.0f)
    {
        v[PAR_LATERA] = 8.0f;
    }
    si (   electa == (s32)GENITOR_TENTORIUM_PAPILIO
        || electa == (s32)GENITOR_TENTORIUM_CONUS)
    {
        /* rotunda: ellipsis modica solum */
        v[PAR_PROFUNDITAS] = v[PAR_LATITUDO];
    }
    redde VERUM;
}
