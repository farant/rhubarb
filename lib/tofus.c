/* tofus.c - vide tofus.h */
#include "tofus.h"
#include "fixus.h"

#define RIVUS_LOCI      613u
#define RIVUS_FORMAE    617u
#define RIVUS_HIATUUM   619u

/* iunctura impar ad priorem trahitur: par vicinum, deinde vacuum */
#define TRACTUS_MAXIMUS     0.7f
#define TREMOR              0.12f
/* 3.3.1: LXXXVI .. XC gradus */
#define INCLINATIO_MAXIMA   0.07f
#define OBLIQUUM_MAXIMUM    0.35f
/* pars iuncturarum quae clausae manent */
#define PARS_CLAUSA         0.4f

hic_manens constans GenitorParametrum PARAMETRA_TOFI[TOFUS_PARAMETRA] = {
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
        0.0f, 1.0f, 0.5f, 0.05f }
};

hic_manens constans GenitorCoetus COETUS_TOFI[III] = {
    { "3.4 stack, cracks", TOFUS_STRUES, IV },
    { "3.1 beds", TOFUS_STRATA, IV },
    { "2.1 hardness, tilt, gray", TOFUS_DURITIES, V }
};

hic_manens constans character* constans GENERA_STRUIS[III] = {
    "wall", "cap over a hollow", "steps"
};

hic_manens constans GenitorOptiones OPTIONES_TOFI[I] = {
    { TOFUS_STRUES, GENERA_STRUIS, III }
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
    COETUS_TOFI, III,
    OPTIONES_TOFI, I,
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
              s32  index,
    TofusIunctura* iunctura)
{
    f32 spatium;
    f32 variatio;
    f32 tractus = 0.0f;
    f32 modus;
    f32 fortuna;

    si (!valores || !iunctura)
    {
        redde FALSUM;
    }
    spatium   = tofus_unitates(_valor(valores, TOFUS_SPATIUM));
    variatio  = _valor(valores, TOFUS_VARIATIO);
    si (index & I)
    {
        fortuna = _fortuna(index, ZEPHYRUM, RIVUS_LOCI);
        /* plerumque prope priorem, interdum paulum ultra medium */
        tractus = -TRACTUS_MAXIMUS + 0.95f * fortuna * fortuna;
    }
    iunctura->locus = ((f32)index + variatio * (tractus + TREMOR
        * (2.0f * _fortuna(index, I, RIVUS_LOCI) - 1.0f))) * spatium;
    /* iuncturae crebrae rectiores: aliter se secarent */
    modus = spatium < 5.0f ? spatium / 5.0f : 1.0f;
    iunctura->inclinatio = (2.0f * _fortuna(index, ZEPHYRUM,
        RIVUS_FORMAE) - 1.0f) * INCLINATIO_MAXIMA * modus;
    iunctura->obliquum = (2.0f * _fortuna(index, I, RIVUS_FORMAE)
        - 1.0f) * OBLIQUUM_MAXIMUM * modus;
    fortuna = (_fortuna(index, ZEPHYRUM, RIVUS_HIATUUM) - PARS_CLAUSA)
        / (1.0f - PARS_CLAUSA);
    iunctura->hiatus = fortuna > 0.0f ? (0.4f + 0.6f * fortuna
        * fortuna) * tofus_unitates(_valor(valores, TOFUS_HIATUS))
        : 0.0f;
    redde VERUM;
}
