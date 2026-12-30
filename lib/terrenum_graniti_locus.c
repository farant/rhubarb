/* terrenum_graniti_locus.c - vide terrenum_graniti_locus.h */
#include "terrenum_graniti_locus.h"
#include "fixus.h"
#include <math.h>
#include <string.h>

#define RIVUS_CAMPI   853u
#define RIVUS_SILVAE  857u

#define CAMPUS        6.0f     /* solum supra aquam */
#define TRANSITUS     26.0f    /* a pede ad campum inaequalem */

/* loca (TerrenumLoca) */
#define LOCUS_AGRI    ZEPHYRUM
#define LOCUS_NUDUS   I

hic_manens constans TerrenumGranitiForma FORMAE[TERRENUM_GRANITI_FORMAE]
    = {
    { "circus_graniti", 1u, 185.0f, {
        { "latitudo", 500.0f }, { "murus", 260.0f }, { "limen", 40.0f },
        { "cella", 3.0f }, { NIHIL, 0.0f } } },
    { "tholus_graniti", 0u, 140.0f, {
        { "latitudo", 420.0f }, { "altitudo", 190.0f },
        { "crassitudo", 12.0f }, { "cella", 3.0f }, { NIHIL, 0.0f } } },
    { "tholus_graniti", 3u, 112.0f, {
        { "latitudo", 340.0f }, { "altitudo", 330.0f },
        { "elongatio", 1.2f }, { "convexitas", 0.7f },
        { "abscissa", 0.65f }, { "cella", 3.0f }, { NIHIL, 0.0f } } },
    { "acus_graniti", 0u, 78.0f, {
        { "latitudo", 180.0f }, { "altitudo", 260.0f },
        { "columna", 30.0f }, { "cella", 3.0f }, { NIHIL, 0.0f } } },
    { "strues_graniti", 0u, 19.0f, {
        { "longitudo", 70.0f }, { "altitudo", 40.0f },
        { NIHIL, 0.0f } } },
    { "strues_graniti", 2u, 16.0f, {
        { "longitudo", 52.0f }, { "rotunditas", 1.0f },
        { "erosio", 0.7f }, { NIHIL, 0.0f } } },
    { "strues_graniti", 4u, 24.0f, {
        { "longitudo", 90.0f }, { "altitudo", 52.0f },
        { "rotunditas", 0.2f }, { "pilae", 4.0f }, { NIHIL, 0.0f } } }
};

/* circus ad septentriones (-z) apertus ad vallem; tholi ab utraque
 * parte; dimidius faciem ad vallem vertit */
hic_manens constans TerrenumGranitiMoles MOLES[TERRENUM_GRANITI_MOLES]
    = {
    { 0u, 0.0f, -300.0f, 0.0f },
    { 1u, -215.0f, -30.0f, 0.5f },
    { 2u, 235.0f, -65.0f, -1.45f },
    { 3u, 175.0f, 165.0f, 0.4f },
    { 4u, -48.0f, 28.0f, 0.3f },
    { 5u, 45.0f, 18.0f, 1.2f },
    { 6u, 20.0f, 105.0f, -0.4f },
    { 5u, -95.0f, 120.0f, 2.6f },
    { 4u, -30.0f, 185.0f, 2.0f },
    { 5u, 88.0f, 75.0f, 4.0f }
};

interior f32
_gradatio (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = (v - a) / (b - a);

    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

interior f32
_fortuna (
    s32 a,
    s32 b,
    i32 rivus,
    i32 semen)
{
    redde (f32)fixus_fortuitum(fixus_dispersio((i32)a, (i32)b, 0u),
        rivus, semen) / (f32)FIXUS_UNUM;
}

/* strepitus valoris lenis, -1 .. 1 */
interior f32
_strepitus (
    f32 x,
    f32 z,
    i32 rivus,
    i32 semen)
{
    s32 i = (s32)floor((f64)x);
    s32 k = (s32)floor((f64)z);
    f32 u = x - (f32)i;
    f32 v = z - (f32)k;
    f32 a = _fortuna(i, k, rivus, semen);
    f32 b = _fortuna(i + I, k, rivus, semen);
    f32 d = _fortuna(i, k + I, rivus, semen);
    f32 e = _fortuna(i + I, k + I, rivus, semen);

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    a += (b - a) * u;
    d += (e - d) * u;
    redde 2.0f * (a + (d - a) * v) - 1.0f;
}

constans TerrenumGranitiForma*
terrenum_graniti_forma (
    i32 index)
{
    redde index < TERRENUM_GRANITI_FORMAE ? &FORMAE[index] : NIHIL;
}

constans TerrenumGranitiMoles*
terrenum_graniti_moles (
    i32 index)
{
    redde index < TERRENUM_GRANITI_MOLES ? &MOLES[index] : NIHIL;
}

f32
terrenum_graniti_a_mole (
    f32 x,
    f32 z)
{
    f32 minima = 1.0e6f;
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_GRANITI_MOLES; k++)
    {
        f32 u = x - MOLES[k].x;
        f32 w = z - MOLES[k].z;
        f32 d = (f32)sqrt((f64)(u * u + w * w))
            - FORMAE[MOLES[k].forma].radius;

        minima = d < minima ? d : minima;
    }
    redde minima;
}

f32
terrenum_graniti_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans TerrenumGranitiLocus* l =
        (constans TerrenumGranitiLocus*)datum;
                              f32 pars = _gradatio(0.0f, TRANSITUS,
                                  terrenum_graniti_a_mole(x, z));

    redde l->humus + pars * (3.2f * _strepitus(x / 47.0f, z / 47.0f,
        RIVUS_CAMPI, l->semen) + 0.7f * _strepitus(x / 13.0f,
            z / 13.0f, RIVUS_CAMPI + I, l->semen));
}

/* aqua loci: lacus circi, aliter mare */
interior f32
_aqua (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans TerrenumGranitiLocus* l =
        (constans TerrenumGranitiLocus*)datum;
                              f32 u = x - l->lacus_x;
                              f32 w = z - l->lacus_z;

    redde l->lacus_radius > 0.0f
        && u * u + w * w < l->lacus_radius * l->lacus_radius
            ? l->lacus_libra : l->aqua;
}

/* ut terrenum_tofi_loca.c: formulae altitudinem non mutant, ergo terra
 * propinqua et longinqua eadem est */
interior f32
_libra_altissima (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 1.0e6f;
}

/* sub molibus nihil crescit; circa eas prata et maculae silvae */
interior vacuum
_loca (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    constans TerrenumGranitiLocus* l =
        (constans TerrenumGranitiLocus*)datum;
                              f32 d = terrenum_graniti_a_mole(x, z);
                              f32 silva = _gradatio(0.42f, 0.7f,
                                  _strepitus(x / 61.0f, z / 61.0f,
                                      RIVUS_SILVAE, l->semen))
                                  * _gradatio(6.0f, 16.0f, d);

    pondera[LOCUS_NUDUS] = 1.0f - _gradatio(-9.0f, 1.0f, d
        + 3.0f * _strepitus(x / 7.0f, z / 7.0f, RIVUS_SILVAE + I,
            l->semen));
    pondera[LOCUS_AGRI]  = 1.0f - silva;
}

b32
terrenum_graniti_locum_ponere (
           TerrenumRegio* regio,
    TerrenumGranitiLocus* exitus)
{
    si (!regio || !exitus)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    exitus->semen                   = regio->semen;
    exitus->aqua                    = regio->aqua;
    exitus->humus                   = regio->aqua + CAMPUS;
    regio->minorum_numerus          = ZEPHYRUM;
    regio->fundamentum.altitudo     = terrenum_graniti_altitudo;
    regio->fundamentum.datum        = exitus;
    regio->fundamentum.libra        = regio->aqua;
    regio->fundamentum.libra_lenis  = _libra_altissima;
    regio->fundamentum.aqua         = _aqua;
    regio->loca.pondera             = _loca;
    regio->loca.datum               = exitus;
    regio->loca.flexus              = 1.5f;
    si (   !terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_PRATUM,
               LOCUS_AGRI)
        || !terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_RUPES,
               LOCUS_NUDUS))
    {
        redde FALSUM;
    }
    /* saxa moles ipsae ferunt: cinctus saxorum terrae pedem celaret */
    regio->minores[regio->minorum_numerus - I].formula.copia_saxorum
        = 0.0f;
    redde VERUM;
}
