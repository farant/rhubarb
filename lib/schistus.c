/* schistus.c - familia schisti: vide schistus.h */
#include "schistus.h"
#include "fixus.h"
#include "mathematica.h"

#define GRADUS_IN_RADIANTES  0.01745329252
#define VARIATIO_MAXIMA      0.9f
#define RIVUS_FASCICULORUM   401u
#define RIVUS_IUNCTURARUM    409u
#define RIVUS_PHASIS         419u

/* fines regiminum (3.3), gradus */
#define INCLINATIO_PLANA     15.0f
#define INCLINATIO_ARDUA     50.0f

hic_manens constans GenitorParametrum PARAMETRA_SCHISTI[
    SCHISTUS_PARAMETRA] = {
    { "inclinatio", "3.1.2 tilt of the sheets (deg)",
        0.0f, 90.0f, 35.0f, 5.0f },
    { "directio", "3.1.1 strike (deg)", 0.0f, 360.0f, 25.0f, 5.0f },
    { "fasciculus", "3.1.4 packet thickness (ft)",
        0.5f, 6.0f, 2.5f, 0.25f },
    { "variatio", "10.1.5 thickness variance",
        0.0f, 1.0f, 0.8f, 0.05f },
    { "spatium", "3.4.2 joint spacing (ft)",
        1.0f, 20.0f, 8.0f, 0.5f },
    { "unda_alta", "3.1.5 waviness height (in)",
        0.0f, 6.0f, 1.5f, 0.5f },
    { "unda_longa", "3.1.6 waviness length (ft)",
        0.5f, 20.0f, 12.0f, 0.5f },
    { "tonus", "2.2 gray: 0 = slate .. 1 = pale",
        0.0f, 1.0f, 0.45f, 0.05f },
    { "striae", "8.1.2 stripes on broken edges",
        0.0f, 1.0f, 0.6f, 0.05f },
    { "stria_crassa", "8.1.2 stripe thickness (in)",
        0.75f, 12.0f, 3.0f, 0.25f },
    { "obscuritas", "10.2.1 darker broken edges",
        0.0f, 1.0f, 0.3f, 0.05f },
    { "nitor", "8.1.1 sheen on the sheet faces",
        0.0f, 1.0f, 0.65f, 0.05f }
};

hic_manens constans GenitorCoetus COETUS_SCHISTI[IV] = {
    { "3.1 sheets", SCHISTUS_INCLINATIO, IV },
    { "3.4 joints, waviness", SCHISTUS_SPATIUM, III },
    { "2.2 colour", SCHISTUS_TONUS, I },
    { "8.1 surface", SCHISTUS_STRIAE, IV }
};

hic_manens constans character* constans REGIMINA[III] = {
    "flat (ledges)", "tilted (ramp)", "steep (fins)"
};

hic_manens constans GenitorDerivatum DERIVATA_SCHISTI[
    SCHISTUS_DERIVATA] = {
    { "regimen", "3.3 dip regime", REGIMINA, III }
};

interior vacuum
_derivare (
    constans f32* valores,
             f32* derivata)
{
    f32 i = valores[SCHISTUS_INCLINATIO];

    derivata[SCHISTUS_DERIVATUM_REGIMEN] = i < INCLINATIO_PLANA
        ? 0.0f : i > INCLINATIO_ARDUA ? 2.0f : 1.0f;
}

constans GenitorFamilia SCHISTUS_FAMILIA = {
    "schistus", "schist: thin sheets that all tilt one way",
    PARAMETRA_SCHISTI, SCHISTUS_PARAMETRA,
    COETUS_SCHISTI, IV,
    NIHIL, ZEPHYRUM,
    DERIVATA_SCHISTI, SCHISTUS_DERIVATA,
    _derivare
};

vacuum
schistus_color (
    constans f32* valores,
             f32  color[III])
{
    f32 tonus;

    si (!valores || !color)
    {
        redde;
    }
    tonus = valores[SCHISTUS_TONUS];
    tonus = !(tonus > 0.0f) ? 0.0f : tonus > 1.0f ? 1.0f : tonus;
    color[ZEPHYRUM]  = 70.0f + 110.0f * tonus;
    color[I]         = 73.0f + 109.0f * tonus;
    color[II]        = 78.0f + 106.0f * tonus;
}

f32
schistus_unitates (
    f32 pedes)
{
    redde pedes / SCHISTUS_PEDES_PER_UNITATEM;
}

interior f32
_valor (
    constans f32* valores,
             i32  index)
{
    constans GenitorParametrum* p = &PARAMETRA_SCHISTI[index];
                           f32  v = valores[index];

    si (!(v > p->minimum))
    {
        redde p->minimum;
    }
    redde v > p->maximum ? p->maximum : v;
}

b32
schistus_campum_parare (
      constans f32* valores,
    SchistusCampus* exitus)
{
    f64 sinus;
    f64 cosinus;
    f32 iacens_x;
    f32 iacens_z;

    si (!valores || !exitus)
    {
        redde FALSUM;
    }
    /* descensus iacens: ad dextram directionis */
    mathematica_sinus_cosinus((f64)_valor(valores, SCHISTUS_DIRECTIO)
        * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    iacens_x = (f32)cosinus;
    iacens_z = (f32)sinus;
    exitus->directio = stereometria_vector((f32)sinus, 0.0f,
        -(f32)cosinus);
    mathematica_sinus_cosinus((f64)_valor(valores,
        SCHISTUS_INCLINATIO) * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    exitus->sinus    = (f32)sinus;
    exitus->cosinus  = (f32)cosinus;
    exitus->ascensus  = stereometria_vector(
        -iacens_x * exitus->cosinus, exitus->sinus,
        -iacens_z * exitus->cosinus);
    exitus->normalis = stereometria_vector(
        iacens_x * exitus->sinus, exitus->cosinus,
        iacens_z * exitus->sinus);
    exitus->fasciculus = schistus_unitates(_valor(valores,
        SCHISTUS_FASCICULUS));
    exitus->spatium = schistus_unitates(_valor(valores,
        SCHISTUS_SPATIUM));
    exitus->variatio = _valor(valores, SCHISTUS_VARIATIO);
    redde VERUM;
}

/* numerus fortuitus circa ZEPHYRUM, quo locus ordinis movetur sine
 * turbatione ordinis: (-0.45, 0.45) variatione plena */
interior f32
_motus (
    constans SchistusCampus* campus,
                        i32  a,
                        i32  b,
                        i32  rivus)
{
    f32 fortuitum = (f32)fixus_fortuitum(a, b, rivus)
        / (f32)FIXUS_UNUM;

    redde (fortuitum - 0.5f) * campus->variatio * VARIATIO_MAXIMA;
}

f32
schistus_fasciculi_locus (
    constans SchistusCampus* campus,
                        s32  index)
{
    si (!campus)
    {
        redde 0.0f;
    }
    redde ((f32)index + _motus(campus, (i32)index, ZEPHYRUM,
        RIVUS_FASCICULORUM)) * campus->fasciculus;
}

f32
schistus_iuncturae_locus (
    constans SchistusCampus* campus,
                        s32  fasciculus,
                        s32  index)
{
    f32 phasis;

    si (!campus)
    {
        redde 0.0f;
    }
    phasis = (f32)fixus_fortuitum((i32)fasciculus, ZEPHYRUM,
        RIVUS_PHASIS) / (f32)FIXUS_UNUM;
    redde ((f32)index + phasis + _motus(campus, (i32)index,
        (i32)fasciculus, RIVUS_IUNCTURARUM)) * campus->spatium;
}
