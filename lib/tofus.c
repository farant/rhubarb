/* tofus.c - vide tofus.h */
#include "tofus.h"
#include "fixus.h"

#define RIVUS_LOCI      613u
#define RIVUS_FORMAE    617u
#define RIVUS_HIATUUM   619u
#define RIVUS_STRATI    661u

/* iunctura impar ad priorem trahitur: par vicinum, deinde vacuum */
#define TRACTUS_MAXIMUS     0.7f
#define TREMOR              0.12f
/* 3.3.1: LXXXVI .. XC gradus */
#define INCLINATIO_MAXIMA   0.07f
#define OBLIQUUM_MAXIMUM    0.35f
/* pars iuncturarum quae clausae manent */
#define PARS_CLAUSA         0.4f

hic_manens constans GenitorParametrum
PARAMETRA_TOFI[TOFUS_PARAMETRA] = {
    { "strues", "3.4 stack: wall, cap or steps",
        0.0f, 2.0f, 0.0f, 1.0f },
    { "spatium", "3.3.2 crack spacing (ft, a guess)",
        1.0f, 40.0f, 14.0f, 1.0f },
    { "variatio", "10.2.3 uneven crack spacing",
        0.0f, 1.0f, 0.8f, 0.05f },
    { "hiatus", "6.2.5 widest open crack (ft)",
        0.0f, 4.0f, 2.0f, 0.25f },
    { "strata", "3.1.1 beds (steps only)", 3.0f, 6.0f, 5.0f, 1.0f },
    { "pars_mollis", "3.1.2 share of soft beds",
        0.1f, 0.8f, 0.5f, 0.05f },
    { "cavum", "5.2.1 hollow under hard beds (ft)",
        0.0f, 10.0f, 7.0f, 0.5f },
    { "laminae", "3.1.6 level lines in soft beds",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "durities", "3.1.3 hardness, hard beds",
        0.45f, 1.0f, 0.55f, 0.05f },
    { "durities_mollis", "3.1.3 hardness, soft beds",
        0.0f, 0.4f, 0.2f, 0.05f },
    { "mutatio", "3.1.4 harder (+) or softer up",
        -0.5f, 0.5f, -0.2f, 0.05f },
    { "inclinatio", "3.1.5 tilt of the beds (deg)",
        0.0f, 40.0f, 0.0f, 1.0f },
    { "tonus", "gray: 0 = dark .. 1 = pale",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "color", "2.3 color",
        0.0f, 5.0f, 1.0f, 1.0f },
    { "pumex", "4.1 pumice and pits", 0.0f, 1.0f, 0.5f, 0.05f },
    { "striae", "8.1.3 rain streaks from the rim",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "umor", "8.1.4 damp at the foot", 0.0f, 1.0f, 0.5f, 0.05f }
};

hic_manens constans GenitorCoetus COETUS_TOFI[IV] = {
    { "3.4 stack, cracks", TOFUS_STRUES, IV },
    { "3.1 beds", TOFUS_STRATA, IV },
    { "2.1 hardness, tilt, gray", TOFUS_DURITIES, V },
    { "8. color and surface", TOFUS_COLOR, IV }
};

hic_manens constans character* constans GENERA_STRUIS[III] = {
    "wall", "cap over a hollow", "steps"
};

hic_manens constans character* constans COLORES_TOFI[TOFUS_COLORES] = {
    "plain gray (shape only)", "golden brown", "yellow", "red",
    "cream to pink", "blue gray to pink"
};

hic_manens constans GenitorOptiones OPTIONES_TOFI[II] = {
    { TOFUS_STRUES, GENERA_STRUIS, III },
    { TOFUS_COLOR, COLORES_TOFI, TOFUS_COLORES }
};

hic_manens constans character* constans GRADUS_DURITIEI[IV] = {
    "loose ash", "hardened", "partly welded", "densely welded"
};

hic_manens constans GenitorDerivatum DERIVATA_TOFI[TOFUS_DERIVATA] = {
    { "gradus_duri", "2.1 grade, hard beds", GRADUS_DURITIEI, IV },
    { "gradus_mollis", "2.1 grade, soft beds", GRADUS_DURITIEI, IV }
};

interior f32
_gradus_duritiei (
    f32 durities)
{
    redde durities < 0.2f ? 0.0f : durities < 0.5f ? 1.0f
        : durities < 0.8f ? 2.0f : 3.0f;
}

interior vacuum
_derivare (
    constans f32* valores,
             f32* derivata)
{
    derivata[TOFUS_DERIVATUM_DURI] = _gradus_duritiei(
        valores[TOFUS_DURITIES]);
    derivata[TOFUS_DERIVATUM_MOLLIS] = _gradus_duritiei(
        valores[TOFUS_DURITIES_MOLLIS]);
}

constans GenitorFamilia TOFUS_FAMILIA = {
    "tofus", "tuff: level beds of hardened ash, hard over soft",
    PARAMETRA_TOFI, TOFUS_PARAMETRA,
    COETUS_TOFI, IV,
    OPTIONES_TOFI, II,
    DERIVATA_TOFI, TOFUS_DERIVATA,
    _derivare
};

interior f32
_valor (
    constans f32* valores,
             i32  index)
{
    constans GenitorParametrum* p = &PARAMETRA_TOFI[index];
                           f32  v = valores[index];

    si (!(v > p->minimum))
    {
        redde p->minimum;
    }
    redde v > p->maximum ? p->maximum : v;
}

f32
tofus_unitates (
    f32 pedes)
{
    redde pedes / TOFUS_PEDES_PER_UNITATEM;
}

vacuum
tofus_color (
    constans f32* valores,
             f32  color[III])
{
    f32 tonus;

    si (!valores || !color)
    {
        redde;
    }
    tonus            = _valor(valores, TOFUS_TONUS);
    color[ZEPHYRUM]  = 78.0f + 104.0f * tonus;
    color[I]         = 78.0f + 104.0f * tonus;
    color[II]        = 78.0f + 104.0f * tonus;
}

vacuum
tofus_colorem_strati (
    constans f32* valores,
             s32  stratum,
             b32  durum,
             f32  color[III])
{
    /* durum, deinde molle */
    hic_manens constans f32 COLORES[TOFUS_COLORES][II][III] = {
        { {   0.0f,   0.0f,   0.0f }, {   0.0f,   0.0f,   0.0f } },
        { { 226.0f, 170.0f, 104.0f }, { 248.0f, 206.0f, 142.0f } },
        { { 232.0f, 204.0f, 138.0f }, { 242.0f, 226.0f, 182.0f } },
        { { 206.0f, 136.0f, 102.0f }, { 226.0f, 182.0f, 146.0f } },
        { { 228.0f, 200.0f, 182.0f }, { 246.0f, 234.0f, 214.0f } },
        { { 172.0f, 170.0f, 178.0f }, { 208.0f, 184.0f, 178.0f } }
    };
    hic_manens constans f32 CLARITATES[III] = { 1.0f, 0.93f, 1.05f };
                        s32 genus;
                        f32 factor;
                        i32 k;

    si (!valores || !color)
    {
        redde;
    }
    genus = (s32)(_valor(valores, TOFUS_COLOR) + 0.5f);
    si (genus == TOFUS_COLOR_CANUS)
    {
        tofus_color(valores, color);
        redde;
    }
    /* paria strata (durum cum molli suo) claritatem communem habent */
    factor = CLARITATES[(i32)(stratum < ZEPHYRUM ? ZEPHYRUM : stratum
        / II) % III] * (0.86f + 0.28f * _valor(valores, TOFUS_TONUS));
    per (k = ZEPHYRUM; k < III; k++)
    {
        color[k] = COLORES[genus][durum ? ZEPHYRUM : I][k] * factor;
        /* calor cum strato paulum mutatur */
        si (k == II && stratum >= II)
        {
            color[k] *= 0.94f;
        }
        color[k] = color[k] > 255.0f ? 255.0f : color[k];
    }
}

b32
tofus_struem_parare (
    constans f32* valores,
             f32  altitudo,
          Strues* strues)
{
    s32 genus;

    si (!valores || !strues)
    {
        redde FALSUM;
    }
    genus = (s32)(_valor(valores, TOFUS_STRUES) + 0.5f);
    redde strues_alternare(strues, altitudo, genus == TOFUS_MURUS ? I
            : genus == TOFUS_PILEUS ? II
            : (i32)(_valor(valores, TOFUS_STRATA) + 0.5f),
        _valor(valores, TOFUS_PARS_MOLLIS),
        _valor(valores, TOFUS_DURITIES),
        _valor(valores, TOFUS_DURITIES_MOLLIS),
        _valor(valores, TOFUS_MUTATIO),
        tofus_unitates(_valor(valores, TOFUS_CAVUM)));
}

interior f32
_fortuna (
    s32 index,
    i32 ordo,
    i32 rivus)
{
    redde (f32)fixus_fortuitum((i32)index, ordo, rivus)
        / (f32)FIXUS_UNUM;
}

b32
tofus_iuncturam_quaerere (
     constans f32* valores,
              s32  stratum,
              s32  index,
    TofusIunctura* iunctura)
{
    f32 spatium;
    f32 variatio;
    f32 tractus = 0.0f;
    f32 modus;
    f32 fortuna;
    i32 rivus;

    si (!valores || !iunctura)
    {
        redde FALSUM;
    }
    spatium   = tofus_unitates(_valor(valores, TOFUS_SPATIUM));
    rivus     = fixus_dispersio((i32)stratum, ZEPHYRUM, RIVUS_STRATI);
    variatio  = _valor(valores, TOFUS_VARIATIO);
    si (index & I)
    {
        fortuna = _fortuna(index, ZEPHYRUM, rivus + RIVUS_LOCI);
        /* plerumque prope priorem, interdum paulum ultra medium */
        tractus = -TRACTUS_MAXIMUS + 0.95f * fortuna * fortuna;
    }
    iunctura->locus = ((f32)index + _fortuna(stratum, I,
        RIVUS_STRATI) + variatio * (tractus + TREMOR
        * (2.0f * _fortuna(index, I, rivus + RIVUS_LOCI) - 1.0f)))
        * spatium;
    /* iuncturae crebrae rectiores: aliter se secarent */
    modus = spatium < 5.0f ? spatium / 5.0f : 1.0f;
    iunctura->inclinatio = (2.0f * _fortuna(index, ZEPHYRUM,
        rivus + RIVUS_FORMAE) - 1.0f) * INCLINATIO_MAXIMA * modus;
    iunctura->obliquum = (2.0f * _fortuna(index, I,
        rivus + RIVUS_FORMAE) - 1.0f) * OBLIQUUM_MAXIMUM * modus;
    fortuna = (_fortuna(index, ZEPHYRUM, rivus + RIVUS_HIATUUM)
        - PARS_CLAUSA)
        / (1.0f - PARS_CLAUSA);
    iunctura->hiatus = fortuna > 0.0f ? (0.4f + 0.6f * fortuna
        * fortuna) * tofus_unitates(_valor(valores, TOFUS_HIATUS))
        : 0.0f;
    redde VERUM;
}
