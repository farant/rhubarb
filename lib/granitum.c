/* granitum.c - familia graniti: vide granitum.h */
#include "granitum.h"

hic_manens constans GenitorParametrum PARAMETRA_GRANITI[
    GRANITUM_PARAMETRA] = {
    { "quarzum", "2.1.1 quartz", 0.20f, 0.40f, 0.28f, 0.01f },
    { "orthoclasium", "2.1.2 K-feldspar",
        0.20f, 0.50f, 0.32f, 0.01f },
    { "plagioclasium", "2.1.3 plagioclase",
        0.15f, 0.40f, 0.30f, 0.01f },
    { "obscura", "2.1.4 dark minerals", 0.02f, 0.20f, 0.08f, 0.01f },
    { "mica", "2.1.5 muscovite", 0.00f, 0.05f, 0.02f, 0.01f },
    { "color_orthoclasii", "2.2.1 K-feldspar hue",
        0.0f, 4.0f, 0.0f, 1.0f },
    { "tonus_plagioclasii", "2.2.2 plagioclase tone",
        0.0f, 1.0f, 0.30f, 0.05f },
    { "tonus_quarzi", "2.2.3 quartz tone",
        0.0f, 1.0f, 0.30f, 0.05f },
    { "genus_obscurorum", "2.2.4 dark mineral type",
        0.0f, 2.0f, 0.0f, 1.0f },
    { "granum", "2.3.1 grain size (in)",
        0.02f, 1.00f, 0.08f, 0.02f },
    { "aequalitas", "2.3.2 grain uniformity",
        0.0f, 1.0f, 0.80f, 0.05f },
    { "crystalli", "2.3.3 large crystals",
        0.0f, 0.4f, 0.0f, 0.02f },
    { "crystalli_mensura", "2.3.4 crystal size (in)",
        0.5f, 4.0f, 1.0f, 0.25f },
    { "crystalli_ordo", "2.3.5 crystal alignment",
        0.0f, 1.0f, 0.0f, 0.05f },
    { "orae", "2.3.6 rimmed feldspars", 0.0f, 1.0f, 0.0f, 1.0f },
    { "directio", "3.1.1 strike (deg)", 0.0f, 360.0f, 20.0f, 5.0f },
    { "angulus", "3.1.6 angle between sets (deg)",
        60.0f, 90.0f, 90.0f, 5.0f },
    { "inclinatio_prima", "3.1.2 dip, set A (deg)",
        70.0f, 90.0f, 90.0f, 2.0f },
    { "inclinatio_altera", "3.1.2 dip, set B (deg)",
        70.0f, 90.0f, 90.0f, 2.0f },
    { "spatium_primum", "3.1.3 spacing, set A (ft)",
        0.5f, 300.0f, 6.0f, 0.5f },
    { "spatium_alterum", "3.1.3 spacing, set B (ft)",
        0.5f, 300.0f, 8.0f, 0.5f },
    { "variatio", "3.1.4 spacing variance", 0.0f, 1.0f, 0.3f, 0.05f },
    { "crusta", "3.2.2 sheet thickness (ft)",
        0.3f, 30.0f, 4.0f, 0.1f }
};

hic_manens constans GenitorCoetus COETUS_GRANITI[IV] = {
    { "2.1 mineral mix", GRANITUM_QUARZUM, GRANITUM_MINERALIA },
    { "2.2 colour", GRANITUM_COLOR_ORTHOCLASII, IV },
    { "2.3 texture", GRANITUM_GRANUM, VI },
    { "3.1 joints", GRANITUM_DIRECTIO, VIII }
};

hic_manens constans character* constans COLORES_ORTHOCLASII[V] = {
    "white", "cream", "salmon", "pink", "brick red"
};

hic_manens constans character* constans GENERA_OBSCURORUM[III] = {
    "biotite", "hornblende", "both"
};

hic_manens constans character* constans NON_ITA[II] = {
    "off", "on"
};

hic_manens constans GenitorOptiones OPTIONES_GRANITI[III] = {
    { GRANITUM_COLOR_ORTHOCLASII, COLORES_ORTHOCLASII, V },
    { GRANITUM_GENUS_OBSCURORUM, GENERA_OBSCURORUM, III },
    { GRANITUM_ORAE, NON_ITA, II }
};

hic_manens constans character* constans CLASSES_GRANI[III] = {
    "fine", "medium", "coarse"
};

hic_manens constans character* constans REGIMINA[III] = {
    "wide (dome)", "medium (block)", "close (pinnacle)"
};

hic_manens constans GenitorDerivatum DERIVATA_GRANITI[
    GRANITUM_DERIVATA] = {
    { "pars_quarzi", "quartz share", NIHIL, ZEPHYRUM },
    { "pars_orthoclasii", "K-feldspar share", NIHIL, ZEPHYRUM },
    { "pars_plagioclasii", "plagioclase share", NIHIL, ZEPHYRUM },
    { "pars_obscurorum", "dark mineral share", NIHIL, ZEPHYRUM },
    { "pars_micae", "muscovite share", NIHIL, ZEPHYRUM },
    { "classis_grani", "2.3.1 grain class", CLASSES_GRANI, III },
    { "rotundatio", "2.4.1 rounding", NIHIL, ZEPHYRUM },
    { "rubigo", "2.4.2 rust potential", NIHIL, ZEPHYRUM },
    { "acies", "2.4.3 edge sharpness", NIHIL, ZEPHYRUM },
    { "regimen", "3.3 joint regime", REGIMINA, III }
};

/* fines regiminum (3.3), pedes */
#define SPATIUM_LATUM  60.0f
#define SPATIUM_ARTUM  5.0f

/* fines classium grani documenti (2.3.1), pollices */
#define GRANUM_MINIMUM   0.02f
#define GRANUM_MEDIUM    0.04f
#define GRANUM_GROSSUM   0.20f
#define GRANUM_MAXIMUM   1.00f

interior f32
_intra (
    f32 valor)
{
    redde valor < 0.0f ? 0.0f : valor > 1.0f ? 1.0f : valor;
}

/* magnitudo grani in 0 .. 1: quaeque classis documenti tertiam
 * partem tenet (classes logarithmice crescunt; sic sine functionibus
 * mathematicis machinae) */
interior f32
_granum_normale (
    f32 pollices)
{
    si (pollices < GRANUM_MEDIUM)
    {
        redde _intra((pollices - GRANUM_MINIMUM)
            / (GRANUM_MEDIUM - GRANUM_MINIMUM)) / 3.0f;
    }
    si (pollices < GRANUM_GROSSUM)
    {
        redde (1.0f + (pollices - GRANUM_MEDIUM)
            / (GRANUM_GROSSUM - GRANUM_MEDIUM)) / 3.0f;
    }
    redde (2.0f + _intra((pollices - GRANUM_GROSSUM)
        / (GRANUM_MAXIMUM - GRANUM_GROSSUM))) / 3.0f;
}

interior vacuum
_partes (
    constans f32* valores,
             f32  partes[GRANITUM_MINERALIA])
{
    f32 summa = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < GRANITUM_MINERALIA; k++)
    {
        summa += valores[k];
    }
    per (k = ZEPHYRUM; k < GRANITUM_MINERALIA; k++)
    {
        /* fines parametrorum summam supra 0.57 tenent */
        partes[k] = summa > 0.0f ? valores[k] / summa : 0.2f;
    }
}

interior vacuum
_derivare (
    constans f32* valores,
             f32* derivata)
{
    f32 granum   = _granum_normale(valores[GRANITUM_GRANUM]);
    f32 obscura  = _intra((valores[GRANITUM_OBSCURA] - 0.02f) / 0.18f);
    f32 spatium;

    _partes(valores, derivata);
    derivata[GRANITUM_DERIVATUM_CLASSIS]
        = valores[GRANITUM_GRANUM] < GRANUM_MEDIUM ? 0.0f
        : valores[GRANITUM_GRANUM] < GRANUM_GROSSUM ? 1.0f : 2.0f;
    /* 2.4.1: crescit cum grano et cum obscuris. Pondera 0.7 et 0.3
     * aestimatio nostra est, non documenti */
    derivata[GRANITUM_DERIVATUM_ROTUNDATIO]
        = 0.7f * granum + 0.3f * obscura;
    /* 2.4.2 */
    derivata[GRANITUM_DERIVATUM_RUBIGO] = obscura;
    /* 2.4.3: cadit cum grano */
    derivata[GRANITUM_DERIVATUM_ACIES] = 1.0f - granum;
    /* 3.3: ex spatio medio duorum ordinum */
    spatium = (valores[GRANITUM_SPATIUM_PRIMUM]
        + valores[GRANITUM_SPATIUM_ALTERUM]) * 0.5f;
    derivata[GRANITUM_DERIVATUM_REGIMEN]
        = spatium > SPATIUM_LATUM ? 0.0f
        : spatium >= SPATIUM_ARTUM ? 1.0f : 2.0f;
}

constans GenitorFamilia GRANITUM_FAMILIA = {
    "granitum", "granite", PARAMETRA_GRANITI, GRANITUM_PARAMETRA,
    COETUS_GRANITI, IV, OPTIONES_GRANITI, III, DERIVATA_GRANITI,
    GRANITUM_DERIVATA, _derivare
};

f32
granitum_unitates (
    f32 pedes)
{
    redde pedes / GRANITUM_PEDES_PER_UNITATEM;
}

/* colores mineralium, sRGB 0 .. 255 */
hic_manens constans f32 ORTHOCLASIUM[V][III] = {
    { 232.0f, 228.0f, 220.0f },   /* album */
    { 226.0f, 210.0f, 180.0f },   /* eburneum */
    { 222.0f, 160.0f, 130.0f },   /* salmoneum */
    { 214.0f, 150.0f, 150.0f },   /* roseum */
    { 170.0f, 84.0f, 66.0f }      /* latericium */
};

hic_manens constans f32 QUARZUM_CLARUM[III]
    = { 176.0f, 178.0f, 180.0f };
hic_manens constans f32 QUARZUM_FUMOSUM[III]
    = { 104.0f, 98.0f, 94.0f };
hic_manens constans f32 PLAGIOCLASIUM_ALBUM[III]
    = { 236.0f, 236.0f, 232.0f };
hic_manens constans f32 PLAGIOCLASIUM_CINEREUM[III]
    = { 140.0f, 142.0f, 146.0f };
hic_manens constans f32 NIGRUM_FOLIATUM[III]
    = { 36.0f, 32.0f, 30.0f };
hic_manens constans f32 NIGRUM_VIRIDE[III]
    = { 30.0f, 38.0f, 34.0f };
hic_manens constans f32 MICA_ALBA[III]
    = { 200.0f, 200.0f, 190.0f };

vacuum
granitum_colores (
    constans f32* valores,
             f32  colores[GRANITUM_MINERALIA_COLORATA][III])
{
    f32 tonus_quarzi;
    f32 tonus_plagioclasii;
    i32 electus;
    i32 k;

    si (!valores || !colores)
    {
        redde;
    }
    tonus_quarzi        = _intra(valores[GRANITUM_TONUS_QUARZI]);
    tonus_plagioclasii  = _intra(valores[GRANITUM_TONUS_PLAGIOCLASII]);
    electus = valores[GRANITUM_COLOR_ORTHOCLASII] > 0.0f
        ? (i32)(valores[GRANITUM_COLOR_ORTHOCLASII] + 0.5f) : ZEPHYRUM;
    electus = electus > IV ? IV : electus;
    per (k = ZEPHYRUM; k < III; k++)
    {
        colores[GRANITUM_MINERALE_QUARZUM][k] = QUARZUM_CLARUM[k]
            + (QUARZUM_FUMOSUM[k] - QUARZUM_CLARUM[k]) * tonus_quarzi;
        colores[GRANITUM_MINERALE_ORTHOCLASIUM][k]
            = ORTHOCLASIUM[electus][k];
        colores[GRANITUM_MINERALE_PLAGIOCLASIUM][k]
            = PLAGIOCLASIUM_ALBUM[k] + (PLAGIOCLASIUM_CINEREUM[k]
                - PLAGIOCLASIUM_ALBUM[k]) * tonus_plagioclasii;
        colores[GRANITUM_MINERALE_NIGRUM_FOLIATUM][k]
            = NIGRUM_FOLIATUM[k];
        colores[GRANITUM_MINERALE_NIGRUM_VIRIDE][k]  = NIGRUM_VIRIDE[k];
        colores[GRANITUM_MINERALE_MICA][k]           = MICA_ALBA[k];
    }
}

vacuum
granitum_color_medius (
    constans f32* valores,
             f32  color[III])
{
    f32 partes[GRANITUM_MINERALIA];
    f32 colores[GRANITUM_MINERALIA_COLORATA][III];
    i32 genus;
    i32 k;

    si (!valores || !color)
    {
        redde;
    }
    _partes(valores, partes);
    granitum_colores(valores, colores);
    genus = valores[GRANITUM_GENUS_OBSCURORUM] > 0.0f
        ? (i32)(valores[GRANITUM_GENUS_OBSCURORUM] + 0.5f) : ZEPHYRUM;
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 foliatum  = colores[GRANITUM_MINERALE_NIGRUM_FOLIATUM][k];
        f32 viride    = colores[GRANITUM_MINERALE_NIGRUM_VIRIDE][k];
        f32 obscura = genus == ZEPHYRUM ? foliatum
            : genus == I ? viride : (foliatum + viride) * 0.5f;

        color[k] = partes[GRANITUM_QUARZUM]
                * colores[GRANITUM_MINERALE_QUARZUM][k]
            + partes[GRANITUM_ORTHOCLASIUM]
                * colores[GRANITUM_MINERALE_ORTHOCLASIUM][k]
            + partes[GRANITUM_PLAGIOCLASIUM]
                * colores[GRANITUM_MINERALE_PLAGIOCLASIUM][k]
            + partes[GRANITUM_OBSCURA] * obscura
            + partes[GRANITUM_MICA]
                * colores[GRANITUM_MINERALE_MICA][k];
    }
}
