/* vorago_structurae.c - vide vorago_structurae.h */

#include "vorago_structurae.h"
#include "compages.h"
#include <string.h>

#define LIGNUM   650.0f
#define FRICTIO  0.6f

nomen vacuum (*Structor) (
    CompagesStructor* s);

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}


/* ==================================================
 * Pomarium
 * ================================================== */

/* truncus cum radicibus patulis; coma levis, ne caput gravius sit. Imum
 * hexagonum est: octagonum quattuor punctis alternis tactum numquam
 * quiescit (vide vorago_ludus.worklog.md) */
interior vacuum
_malum_struere (
    CompagesStructor* s)
{
    hic_manens constans f32 POMA[IX][III] = {
        { 0.78f, 2.04f, 0.62f },   { -0.16f, 1.86f, 0.9f },
        { -0.86f, 2.12f, 0.28f },  { 0.98f, 2.2f, -0.06f },
        { 0.36f, 2.6f, 0.72f },    { -0.56f, 2.58f, 0.52f },
        { 0.0f, 2.22f, -0.92f },   { -0.8f, 1.98f, -0.42f },
        { 0.72f, 2.0f, -0.5f }
    };
    s32 cortex  = compages_materia(s, 112.0f, 84.0f, 62.0f);
    s32 coma    = compages_materia(s, 96.0f, 146.0f, 62.0f);
    s32 altera  = compages_materia(s, 118.0f, 164.0f, 70.0f);
    s32 pomum   = compages_materia(s, 206.0f, 46.0f, 38.0f);
    i32 k;

    compages_conum(s, COMPAGES_UTRUMQUE, cortex, _v(0.0f, 0.0f, 0.0f),
        0.4f, _v(0.0f, 0.22f, 0.0f), 0.17f, VI);
    compages_conum(s, COMPAGES_UTRUMQUE, cortex, _v(0.0f, 0.22f, 0.0f),
        0.17f, _v(0.0f, 1.7f, 0.0f), 0.11f, VIII);
    compages_densitatem(s, 0.06f);
    compages_glebam(s, COMPAGES_UTRUMQUE, coma, _v(0.0f, 2.3f, 0.0f),
        _v(1.1f, 0.9f, 1.05f), 0.25f, III);
    compages_glebam(s, COMPAGES_UTRUMQUE, altera,
        _v(0.62f, 2.1f, 0.3f), _v(0.75f, 0.6f, 0.75f), 0.25f, VIII);
    compages_glebam(s, COMPAGES_UTRUMQUE, coma,
        _v(-0.55f, 2.05f, -0.2f), _v(0.8f, 0.6f, 0.75f), 0.25f, XII);
    compages_glebam(s, COMPAGES_UTRUMQUE, altera,
        _v(-0.15f, 2.65f, 0.25f), _v(0.7f, 0.55f, 0.65f), 0.25f, XVII);
    per (k = ZEPHYRUM; k < IX; k++)
    {
        compages_glebam(s, COMPAGES_PICTA, pomum, _v(POMA[k][ZEPHYRUM],
            POMA[k][I], POMA[k][II]), _v(0.1f, 0.1f, 0.1f), 0.0f,
            ZEPHYRUM);
    }
}


/* pomum: sphaera vera; pediculus videtur solum */
interior vacuum
_pomum_colorare (
    CompagesStructor* s,
                 f32  rubrum,
                 f32  viride,
                 f32  caeruleum)
{
    s32 cutis      = compages_materia(s, rubrum, viride, caeruleum);
    s32 pediculus  = compages_materia(s, 92.0f, 68.0f, 40.0f);
    s32 folium     = compages_materia(s, 104.0f, 156.0f, 62.0f);

    compages_sphaeram(s, COMPAGES_UTRUMQUE, cutis, _v(0.0f, 0.14f,
        0.0f), 0.14f);
    compages_trabem(s, COMPAGES_PICTA, pediculus, _v(0.0f, 0.26f, 0.0f),
        _v(0.02f, 0.35f, 0.0f), _v(0.0f, 0.0f, 1.0f), 0.02f, 0.02f);
    compages_trabem(s, COMPAGES_PICTA, folium, _v(0.01f, 0.3f, 0.0f),
        _v(0.1f, 0.33f, 0.03f), _v(0.0f, 0.0f, 1.0f), 0.05f, 0.01f);
}

interior vacuum
_pomum_struere (
    CompagesStructor* s)
{
    _pomum_colorare(s, 206.0f, 46.0f, 38.0f);
}

interior vacuum
_pomum_flavum_struere (
    CompagesStructor* s)
{
    _pomum_colorare(s, 224.0f, 186.0f, 60.0f);
}

/* cos, sin octavarum circuli */
hic_manens constans f32 OCTAVAE[VIII][II] = {
    { 1.0f, 0.0f }, { 0.70710678f, 0.70710678f }, { 0.0f, 1.0f },
    { -0.70710678f, 0.70710678f }, { -1.0f, 0.0f },
    { -0.70710678f, -0.70710678f }, { 0.0f, -1.0f },
    { 0.70710678f, -0.70710678f }
};

/* paries octo tabularum circa axem, sursum patens */
interior vacuum
_parietem_struere (
    CompagesStructor* s,
                 s32  materia,
                 f32  imum,
                 f32  radius_imus,
                 f32  summum,
                 f32  radius_summus,
                 f32  crassitudo)
{
    i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 x = OCTAVAE[k][ZEPHYRUM];
        f32 z = OCTAVAE[k][I];

        /* latus octagoni: 2 tan(pi / 8) */
        compages_trabem(s, COMPAGES_UTRUMQUE, materia,
            _v(x * radius_imus, imum, z * radius_imus),
            _v(x * radius_summus, summum, z * radius_summus),
            _v(-z, 0.0f, x), radius_summus * 0.83f, crassitudo);
    }
}

/* corbis: poma vera intus iacent; ansa manum non tangit */
interior vacuum
_corbem_struere (
    CompagesStructor* s)
{
    s32 vimen   = compages_materia(s, 190.0f, 146.0f, 84.0f);
    s32 fuscum  = compages_materia(s, 146.0f, 104.0f, 56.0f);
    i32 k;

    compages_conum(s, COMPAGES_UTRUMQUE, fuscum, _v(0.0f, 0.0f, 0.0f),
        0.32f, _v(0.0f, 0.05f, 0.0f), 0.33f, VIII);
    _parietem_struere(s, vimen, 0.03f, 0.31f, 0.4f, 0.4f, 0.04f);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        i32 n = (k + I) % VIII;

        compages_trabem(s, COMPAGES_PICTA, fuscum,
            _v(OCTAVAE[k][ZEPHYRUM] * 0.44f, 0.4f,
            OCTAVAE[k][I] * 0.44f), _v(OCTAVAE[n][ZEPHYRUM] * 0.44f,
            0.4f, OCTAVAE[n][I] * 0.44f), _v(0.0f, 1.0f, 0.0f), 0.05f,
            0.06f);
    }
    compages_trabem(s, COMPAGES_PICTA, fuscum, _v(-0.41f, 0.4f, 0.0f),
        _v(-0.25f, 0.72f, 0.0f), _v(0.0f, 0.0f, 1.0f), 0.05f, 0.03f);
    compages_trabem(s, COMPAGES_PICTA, fuscum, _v(-0.26f, 0.71f, 0.0f),
        _v(0.26f, 0.71f, 0.0f), _v(0.0f, 0.0f, 1.0f), 0.05f, 0.03f);
    compages_trabem(s, COMPAGES_PICTA, fuscum, _v(0.41f, 0.4f, 0.0f),
        _v(0.25f, 0.72f, 0.0f), _v(0.0f, 0.0f, 1.0f), 0.05f, 0.03f);
}

/* scalae duplices: quattuor crura, gradus in uno latere */
interior vacuum
_scalas_struere (
    CompagesStructor* s)
{
    s32 lignum  = compages_materia(s, 196.0f, 158.0f, 104.0f);
    s32 gradus  = compages_materia(s, 168.0f, 128.0f, 80.0f);
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = k & I ? 1.0f : -1.0f;
        f32 z = k & II ? 1.0f : -1.0f;

        compages_trabem(s, COMPAGES_UTRUMQUE, lignum,
            _v(x * 0.4f, 0.0f, z * 0.55f),
            _v(x * 0.2f, 2.0f, z * 0.05f), _v(1.0f, 0.0f, 0.0f), 0.08f,
            0.08f);
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 y = 0.33f + 0.34f * (f32)k;
        f32 t = y / 2.0f;

        compages_trabem(s, COMPAGES_UTRUMQUE, gradus,
            _v(-0.4f + 0.2f * t, y, 0.55f - 0.5f * t),
            _v(0.4f - 0.2f * t, y, 0.55f - 0.5f * t),
            _v(0.0f, 0.0f, 1.0f), 0.12f, 0.05f);
    }
    compages_capsam(s, COMPAGES_UTRUMQUE, gradus, _v(0.0f, 1.97f, 0.0f),
        _v(0.52f, 0.05f, 0.26f));
}

/* alveus apium e stramento, in tabula */
interior vacuum
_alveum_struere (
    CompagesStructor* s)
{
    s32 lignum    = compages_materia(s, 134.0f, 104.0f, 72.0f);
    s32 stramen   = compages_materia(s, 222.0f, 182.0f, 98.0f);
    s32 alterum   = compages_materia(s, 202.0f, 158.0f, 76.0f);
    s32 ostium    = compages_materia(s, 58.0f, 40.0f, 28.0f);
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        compages_capsam(s, COMPAGES_UTRUMQUE, lignum, _v(k & I ? 0.28f
            : -0.28f, 0.0f, k & II ? 0.28f : -0.28f), _v(0.1f, 0.3f,
            0.1f));
    }
    compages_capsam(s, COMPAGES_UTRUMQUE, lignum, _v(0.0f, 0.3f, 0.0f),
        _v(0.8f, 0.07f, 0.8f));
    compages_conum(s, COMPAGES_UTRUMQUE, stramen, _v(0.0f, 0.37f, 0.0f),
        0.34f, _v(0.0f, 0.56f, 0.0f), 0.36f, XII);
    compages_conum(s, COMPAGES_UTRUMQUE, alterum, _v(0.0f, 0.56f, 0.0f),
        0.36f, _v(0.0f, 0.74f, 0.0f), 0.29f, XII);
    compages_conum(s, COMPAGES_UTRUMQUE, stramen, _v(0.0f, 0.74f, 0.0f),
        0.29f, _v(0.0f, 0.88f, 0.0f), 0.16f, XII);
    compages_conum(s, COMPAGES_UTRUMQUE, alterum, _v(0.0f, 0.88f, 0.0f),
        0.16f, _v(0.0f, 0.95f, 0.0f), 0.04f, XII);
    compages_capsam(s, COMPAGES_PICTA, ostium, _v(0.0f, 0.37f, 0.33f),
        _v(0.16f, 0.1f, 0.06f));
}

/* carrus manualis duarum rotarum; fulcrum sub temone */
interior vacuum
_carrum_struere (
    CompagesStructor* s)
{
    s32 lignum  = compages_materia(s, 176.0f, 124.0f, 74.0f);
    s32 fuscum  = compages_materia(s, 118.0f, 82.0f, 52.0f);
    s32 ferrum  = compages_materia(s, 92.0f, 92.0f, 98.0f);
    i32 k;

    compages_capsam(s, COMPAGES_UTRUMQUE, fuscum, _v(0.0f, 0.55f, 0.0f),
        _v(1.7f, 0.08f, 1.0f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 p = k ? 1.0f : -1.0f;

        compages_capsam(s, COMPAGES_UTRUMQUE, lignum, _v(0.0f, 0.63f,
            p * 0.47f), _v(1.7f, 0.36f, 0.06f));
        compages_capsam(s, COMPAGES_UTRUMQUE, lignum, _v(p * 0.82f,
            0.63f, 0.0f), _v(0.06f, 0.36f, 0.88f));
        compages_conum(s, COMPAGES_UTRUMQUE, fuscum, _v(-0.1f, 0.45f,
            p * 0.55f), 0.45f, _v(-0.1f, 0.45f, p * 0.64f), 0.45f, XII);
        compages_conum(s, COMPAGES_PICTA, ferrum, _v(-0.1f, 0.45f,
            p * 0.63f), 0.12f, _v(-0.1f, 0.45f, p * 0.69f), 0.1f, VIII);
        compages_trabem(s, COMPAGES_UTRUMQUE, fuscum, _v(0.8f, 0.6f,
            p * 0.3f), _v(1.65f, 0.66f, p * 0.3f), _v(0.0f, 0.0f, 1.0f),
            0.07f, 0.07f);
        compages_capsam(s, COMPAGES_UTRUMQUE, fuscum, _v(0.75f, 0.0f,
            p * 0.3f), _v(0.09f, 0.55f, 0.09f));
    }
}


/* ==================================================
 * Ovile
 * ================================================== */

/* solidum: vellus et capsa occulta pedum, quattuor angulis stans;
 * crura et caput videntur solum. Facies ad z */
interior vacuum
_ovem_fingere (
    CompagesStructor* s,
                 f32  vellus,
                 b32  pascitur)
{
    s32 lana   = compages_materia(s, vellus, vellus * 0.97f,
        vellus * 0.89f);
    s32 fusca  = compages_materia(s, 62.0f, 54.0f, 50.0f);
    f32 y      = pascitur ? 0.34f : 0.8f;
    f32 z      = pascitur ? 0.66f : 0.56f;
    i32 k;

    compages_capsam(s, COMPAGES_OCCULTA, fusca, _v(0.0f, 0.0f, 0.0f),
        _v(0.44f, 0.4f, 0.7f));
    compages_glebam(s, COMPAGES_UTRUMQUE, lana, _v(0.0f, 0.6f, -0.02f),
        _v(0.36f, 0.32f, 0.54f), 0.12f, V);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        compages_capsam(s, COMPAGES_PICTA, fusca, _v(k & I ? 0.16f
            : -0.16f, 0.0f, k & II ? 0.28f : -0.28f), _v(0.09f, 0.42f,
            0.09f));
    }
    compages_glebam(s, COMPAGES_PICTA, lana, _v(0.0f, 0.64f,
        -0.55f), _v(0.09f, 0.1f, 0.1f), 0.1f, IX);
    /* collum, caput, aures, vertex lanatus */
    compages_conum(s, COMPAGES_PICTA, lana, _v(0.0f, 0.62f, 0.34f),
        0.19f, _v(0.0f, y, z - 0.08f), 0.12f, VI);
    compages_conum(s, COMPAGES_PICTA, fusca, _v(0.0f, y + 0.02f,
        z - 0.06f), 0.13f, _v(0.0f, y - 0.1f, z + 0.2f), 0.07f, VI);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 p = k ? 1.0f : -1.0f;

        compages_trabem(s, COMPAGES_PICTA, fusca, _v(p * 0.09f,
            y + 0.06f, z), _v(p * 0.24f, y + 0.02f, z - 0.02f),
            _v(0.0f, 0.0f, 1.0f), 0.08f, 0.03f);
    }
    compages_glebam(s, COMPAGES_PICTA, lana, _v(0.0f, y + 0.1f,
        z - 0.05f), _v(0.12f, 0.08f, 0.12f), 0.1f, III);
}

interior vacuum
_ovem_struere (
    CompagesStructor* s)
{
    _ovem_fingere(s, 238.0f, FALSUM);
}

interior vacuum
_ovem_pascentem_struere (
    CompagesStructor* s)
{
    _ovem_fingere(s, 238.0f, VERUM);
}

interior vacuum
_ovem_nigram_struere (
    CompagesStructor* s)
{
    _ovem_fingere(s, 84.0f, FALSUM);
}

interior vacuum
_ovem_nigram_pascentem_struere (
    CompagesStructor* s)
{
    _ovem_fingere(s, 84.0f, VERUM);
}

/* crates pastoris: pali duo, asseres quattuor, pedes transversi */
interior vacuum
_cratem_struere (
    CompagesStructor* s)
{
    s32 lignum  = compages_materia(s, 186.0f, 156.0f, 116.0f);
    s32 fuscum  = compages_materia(s, 146.0f, 116.0f, 84.0f);
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = k ? 0.8f : -0.8f;

        compages_capsam(s, COMPAGES_UTRUMQUE, fuscum, _v(x, 0.0f, 0.0f),
            _v(0.1f, 0.08f, 0.6f));
        compages_capsam(s, COMPAGES_UTRUMQUE, lignum, _v(x, 0.08f,
            0.0f), _v(0.09f, 0.92f, 0.09f));
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        compages_capsam(s, COMPAGES_UTRUMQUE, k % II ? fuscum : lignum,
            _v(0.0f, 0.2f + 0.2f * (f32)k, 0.0f), _v(1.75f, 0.09f,
            0.05f));
    }
}

interior vacuum
_fenum_struere (
    CompagesStructor* s)
{
    s32 stramen  = compages_materia(s, 226.0f, 192.0f, 96.0f);
    s32 alterum  = compages_materia(s, 206.0f, 168.0f, 76.0f);
    s32 funis    = compages_materia(s, 150.0f, 92.0f, 56.0f);
    i32 k;

    compages_capsam(s, COMPAGES_UTRUMQUE, stramen, _v(0.0f, 0.0f, 0.0f),
        _v(1.0f, 0.46f, 0.5f));
    compages_capsam(s, COMPAGES_PICTA, alterum, _v(0.0f, 0.12f, 0.0f),
        _v(1.02f, 0.22f, 0.52f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        compages_capsam(s, COMPAGES_PICTA, funis, _v(k ? 0.27f : -0.27f,
            -0.005f, 0.0f), _v(0.04f, 0.47f, 0.53f));
    }
}

/* meta feni: conus cum pertica */
interior vacuum
_metam_struere (
    CompagesStructor* s)
{
    s32 fenum    = compages_materia(s, 218.0f, 184.0f, 92.0f);
    s32 alterum  = compages_materia(s, 198.0f, 162.0f, 76.0f);
    s32 lignum   = compages_materia(s, 128.0f, 96.0f, 66.0f);

    compages_conum(s, COMPAGES_UTRUMQUE, fenum, _v(0.0f, 0.0f, 0.0f),
        1.1f, _v(0.0f, 0.7f, 0.0f), 1.25f, XII);
    compages_conum(s, COMPAGES_UTRUMQUE, alterum, _v(0.0f, 0.7f, 0.0f),
        1.25f, _v(0.0f, 1.5f, 0.0f), 0.85f, XII);
    compages_conum(s, COMPAGES_UTRUMQUE, fenum, _v(0.0f, 1.5f, 0.0f),
        0.85f, _v(0.0f, 2.3f, 0.0f), 0.1f, XII);
    compages_conum(s, COMPAGES_PICTA, lignum, _v(0.0f, 2.2f, 0.0f),
        0.05f, _v(0.0f, 2.6f, 0.0f), 0.04f, VI);
}

interior vacuum
_situlam_struere (
    CompagesStructor* s)
{
    s32 lignum  = compages_materia(s, 172.0f, 130.0f, 86.0f);
    s32 ferrum  = compages_materia(s, 110.0f, 112.0f, 120.0f);

    compages_conum(s, COMPAGES_UTRUMQUE, lignum, _v(0.0f, 0.0f, 0.0f),
        0.15f, _v(0.0f, 0.04f, 0.0f), 0.155f, VIII);
    _parietem_struere(s, lignum, 0.02f, 0.15f, 0.34f, 0.2f, 0.03f);
    compages_conum(s, COMPAGES_PICTA, ferrum, _v(0.0f, 0.1f, 0.0f),
        0.2f, _v(0.0f, 0.13f, 0.0f), 0.207f, XVI);
    compages_trabem(s, COMPAGES_PICTA, ferrum, _v(-0.2f, 0.33f, 0.0f),
        _v(0.0f, 0.5f, 0.0f), _v(0.0f, 0.0f, 1.0f), 0.02f, 0.02f);
    compages_trabem(s, COMPAGES_PICTA, ferrum, _v(0.2f, 0.33f, 0.0f),
        _v(0.0f, 0.5f, 0.0f), _v(0.0f, 0.0f, 1.0f), 0.02f, 0.02f);
}

/* labrum aquarium, vacuum */
interior vacuum
_labrum_struere (
    CompagesStructor* s)
{
    s32 lignum  = compages_materia(s, 152.0f, 118.0f, 82.0f);
    s32 aqua    = compages_materia(s, 92.0f, 142.0f, 170.0f);
    i32 k;

    compages_capsam(s, COMPAGES_UTRUMQUE, lignum, _v(0.0f, 0.0f, 0.0f),
        _v(1.5f, 0.2f, 0.52f));
    compages_capsam(s, COMPAGES_PICTA, aqua, _v(0.0f, 0.2f, 0.0f),
        _v(1.4f, 0.12f, 0.42f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 p = k ? 1.0f : -1.0f;

        compages_capsam(s, COMPAGES_UTRUMQUE, lignum, _v(0.0f, 0.2f,
            p * 0.23f), _v(1.5f, 0.26f, 0.06f));
        compages_capsam(s, COMPAGES_UTRUMQUE, lignum, _v(p * 0.72f,
            0.2f, 0.0f), _v(0.06f, 0.26f, 0.4f));
    }
}

interior vacuum
_rapum_struere (
    CompagesStructor* s)
{
    s32 albus    = compages_materia(s, 236.0f, 228.0f, 220.0f);
    s32 purpura  = compages_materia(s, 158.0f, 84.0f, 138.0f);
    s32 folium   = compages_materia(s, 92.0f, 148.0f, 64.0f);
    i32 k;

    compages_sphaeram(s, COMPAGES_UTRUMQUE, albus, _v(0.0f, 0.14f,
        0.0f), 0.14f);
    compages_conum(s, COMPAGES_PICTA, purpura, _v(0.0f, 0.18f, 0.0f),
        0.143f, _v(0.0f, 0.285f, 0.0f), 0.04f, VIII);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 x = OCTAVAE[k * III % VIII][ZEPHYRUM];
        f32 z = OCTAVAE[k * III % VIII][I];

        compages_trabem(s, COMPAGES_PICTA, folium, _v(0.0f, 0.27f,
            0.0f), _v(x * 0.1f, 0.44f, z * 0.1f), _v(-z, 0.0f, x),
            0.07f, 0.02f);
    }
}

/* casa pastoris quattuor rotis: corpus plenum, tectum fastigatum */
interior vacuum
_casam_struere (
    CompagesStructor* s)
{
    s32 asser   = compages_materia(s, 112.0f, 140.0f, 132.0f);
    s32 tectum  = compages_materia(s, 166.0f, 82.0f, 60.0f);
    s32 fuscum  = compages_materia(s, 104.0f, 78.0f, 56.0f);
    s32 lignum  = compages_materia(s, 214.0f, 196.0f, 160.0f);
    i32 k;

    compages_capsam(s, COMPAGES_UTRUMQUE, asser, _v(0.0f, 0.5f, 0.0f),
        _v(2.4f, 1.3f, 1.4f));
    /* fastigium: prisma trilaterum solidum, tegulae pictae */
    compages_trabem(s, COMPAGES_UTRUMQUE, tectum, _v(-1.35f, 2.0f,
        0.42f), _v(1.35f, 2.0f, 0.42f), _v(0.0f, -0.55f, 0.84f),
        1.15f, 0.08f);
    compages_trabem(s, COMPAGES_UTRUMQUE, tectum, _v(-1.35f, 2.0f,
        -0.42f), _v(1.35f, 2.0f, -0.42f), _v(0.0f, 0.55f, 0.84f),
        1.15f, 0.08f);
    compages_capsam(s, COMPAGES_UTRUMQUE, asser, _v(0.0f, 1.8f, 0.0f),
        _v(2.3f, 0.26f, 0.5f));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = k & I ? 0.8f : -0.8f;
        f32 z = k & II ? 1.0f : -1.0f;

        compages_conum(s, COMPAGES_UTRUMQUE, fuscum, _v(x, 0.38f,
            z * 0.62f), 0.38f, _v(x, 0.38f, z * 0.74f), 0.38f, X);
    }
    compages_capsam(s, COMPAGES_PICTA, lignum, _v(-0.5f, 0.55f, 0.69f),
        _v(0.6f, 1.1f, 0.06f));
    compages_capsam(s, COMPAGES_PICTA, lignum, _v(0.6f, 1.05f, 0.69f),
        _v(0.5f, 0.45f, 0.06f));
}


/* ==================================================
 * Tabula
 * ================================================== */

hic_manens constans structura {
    constans character* titulus;
              Structor  structor;
              Structor  altera;       /* figura pascens; NIHIL */
                   f32  densitas;
                   f32  frictio;
} TABULA[] = {
    { "malus", _malum_struere, NIHIL,
      LIGNUM, FRICTIO },
    { "pomum", _pomum_struere, NIHIL,
      800.0f, FRICTIO },
    { "pomum_flavum", _pomum_flavum_struere, NIHIL,
      800.0f, FRICTIO },
    { "corbis", _corbem_struere, NIHIL,
      350.0f, FRICTIO },
    { "scalae", _scalas_struere, NIHIL,
      LIGNUM, FRICTIO },
    { "alveus", _alveum_struere, NIHIL,
      300.0f, FRICTIO },
    { "carrus", _carrum_struere, NIHIL,
      LIGNUM, FRICTIO },
    { "ovis", _ovem_struere, _ovem_pascentem_struere, 180.0f, 0.5f },
    { "ovis_nigra", _ovem_nigram_struere,
      _ovem_nigram_pascentem_struere, 180.0f, 0.5f },
    { "saepes", _cratem_struere, NIHIL, 500.0f, FRICTIO },
    { "fenum", _fenum_struere, NIHIL, 160.0f, 0.8f },
    { "meta", _metam_struere, NIHIL, 120.0f, 0.8f },
    { "situla", _situlam_struere, NIHIL, 500.0f, FRICTIO },
    { "labrum", _labrum_struere, NIHIL, LIGNUM, FRICTIO },
    { "rapum", _rapum_struere, NIHIL, 900.0f, FRICTIO },
    { "casa", _casam_struere, NIHIL, 220.0f, FRICTIO }
};

#define STRUCTURARUM \
    ((i32)(magnitudo(TABULA) / magnitudo(TABULA[ZEPHYRUM])))

interior b32
_compagem_struere (
    Structor  structor,
    Compages* c,
     Piscina* piscina)
{
    CompagesStructor s;

    si (!compages_incipere(&s, piscina))
    {
        redde FALSUM;
    }
    structor(&s);
    redde compages_finire(&s, c);
}

b32
vorago_structuram_struere (
    constans character* titulus,
           VoragoForma* f,
               Piscina* piscina)
{
            Compages c;
                 i32 k;

    per (k = ZEPHYRUM; k < STRUCTURARUM; k++)
    {
        si (strcmp(TABULA[k].titulus, titulus) == ZEPHYRUM)
        {
            frange;
        }
    }
    si (k == STRUCTURARUM)
    {
        redde FALSUM;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    si (TABULA[k].altera)
    {
        si (!_compagem_struere(TABULA[k].altera, &c, piscina))
        {
            redde FALSUM;
        }
        f->altera = c.statua;
    }
    si (!_compagem_struere(TABULA[k].structor, &c, piscina))
    {
        redde FALSUM;
    }
    strcpy(f->titulus, titulus);
    f->genus     = VORAGO_COMPOSITA;
    f->partes    = c.partes;
    f->partium   = c.partium;
    f->latitudo  = c.latitudo;
    f->extensio  = c.extensio;
    f->densitas  = TABULA[k].densitas;
    f->frictio   = TABULA[k].frictio;
    f->medium    = c.medium;
    f->ambitus   = c.ambitus;
    f->statua    = c.statua;
    f->scala     = 1.0f;
    redde VERUM;
}

constans character*
vorago_structurae_titulus (
    i32 k)
{
    redde k < STRUCTURARUM ? TABULA[k].titulus : NIHIL;
}
