/* genitor_frutex.c - vaccinium: vide genitor_frutex.h */
#include "genitor_frutex.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

enumeratio {
    PAR_STATURA = 0,
    PAR_ALTITUDO,
    PAR_LATITUDO,
    PAR_CAULES,
    PAR_FOLIA_DENSITAS,
    PAR_BACAE,
    PAR_VENTUS,
    PARAMETRA
};

hic_manens constans GenitorParametrum
PARAMETRA_VACCINII[PARAMETRA] = {
    { "statura", "stature (heath mat 0 .. tall bush 1)", 0.0f, 1.0f,
        0.6f, 0.05f },
    { "altitudo", "height scale", 0.6f, 1.6f, 1.0f, 0.05f },
    { "latitudo", "width scale", 0.6f, 1.8f, 1.0f, 0.05f },
    { "caules", "stems", 5.0f, 24.0f, 13.0f, 1.0f },
    { "folia_densitas", "leaf fullness", 0.5f, 1.6f, 1.0f, 0.05f },
    { "bacae", "berries (summer)", 0.0f, 1.0f, 0.5f, 0.05f },
    { "ventus", "wind lean (0 .. 1)", 0.0f, 1.0f, 0.0f, 0.05f }
};

#define PI_NUMERUS         3.14159265f
#define RIVUS_STRUCTURAE   CIII
#define RIVUS_FOLIORUM     CV
#define RIVUS_BACARUM      CVII
#define BACAE_PER_GLEBAM   IV
#define BACAE_RADIUS       0.04f

/* ver, aestas, autumnus, hiems (hieme folia nulla: color autumni) */
hic_manens constans f32 FOLIA_CLARA[IV][III] = {
    { 164.0f, 182.0f, 104.0f }, { 104.0f, 146.0f, 78.0f },
    { 196.0f, 58.0f, 44.0f },   { 150.0f, 60.0f, 46.0f }
};
hic_manens constans f32 FOLIA_OBSCURA[IV][III] = {
    { 150.0f, 140.0f, 86.0f },  { 76.0f, 118.0f, 66.0f },
    { 148.0f, 36.0f, 40.0f },   { 112.0f, 42.0f, 38.0f }
};
hic_manens constans f32 VIRGAE[IV][III] = {
    { 120.0f, 88.0f, 66.0f },   { 108.0f, 90.0f, 70.0f },
    { 124.0f, 82.0f, 64.0f },   { 142.0f, 76.0f, 62.0f }
};
/* quota pars foliorum per tempora */
hic_manens constans f32 COPIA_FOLIORUM[IV] = {
    0.6f, 1.0f, 0.85f, 0.0f
};
hic_manens constans f32 COPIA_BACARUM[IV] = {
    0.0f, 1.0f, 0.0f, 0.0f
};

interior f32
_inter (
    Sors* sors,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(sors);
}

interior s32
_materiam_temporis (
    StatuaStructor* structor,
      constans f32  colores[IV][III],
      constans f32* pondera,
               f32  tremula)
{
    f32 color[III];
    s32 materia;
    i32 c;
    i32 k;

    per (c = ZEPHYRUM; c < III; c++)
    {
        color[c] = 0.0f;
        per (k = ZEPHYRUM; k < IV; k++)
        {
            color[c] += colores[k][c] * pondera[k];
        }
    }
    materia = statua_structor_materia(structor, color[ZEPHYRUM],
        color[I], color[II], FALSUM);
    (vacuum)statua_structor_materiam_ventilare(structor, materia,
        1.0f, tremula);
    redde materia;
}

interior f32
_copia_temporis (
    constans f32* copia,
    constans f32* pondera)
{
    redde copia[ZEPHYRUM] * pondera[ZEPHYRUM] + copia[I] * pondera[I]
        + copia[II] * pondera[II] + copia[III] * pondera[III];
}

/* bacae in facie glebae foliorum, latere superiore et exteriore.
 * Baca duo coni est (VI triangula): gleba plena XX haberet, et bacae
 * plus quam dimidium fruticis fierent */
interior vacuum
_bacas_struere (
        StatuaStructor* structor,
                   s32  materia,
                  Sors* sors,
    StereometriaVector  locus,
    StereometriaVector  radii,
                   f32  copia)
{
    i32 k;

    per (k = ZEPHYRUM; k < BACAE_PER_GLEBAM; k++)
    {
        f32 versus  = _inter(sors, 0.0f, 2.0f * PI_NUMERUS);
        f32 supra   = _inter(sors, 0.0f, 0.7f);
        f32 planum  = (f32)sqrt((f64)(1.0f - supra * supra)) * 0.86f;
        b32 adest   = sors_f32(sors) < copia;

        StereometriaVector centrum;

        si (!adest)
        {
            perge;
        }
        centrum = stereometria_vector(
            locus.x + radii.x * planum * (f32)cos((f64)versus),
            locus.y + radii.y * supra * 0.86f,
            locus.z + radii.z * planum * (f32)sin((f64)versus));
        statua_structor_tubus(structor, materia, centrum,
            BACAE_RADIUS, stereometria_vector(centrum.x,
                centrum.y + BACAE_RADIUS, centrum.z), 0.0f, III,
            0.0f, 1.0f, FALSUM);
        statua_structor_tubus(structor, materia, centrum,
            BACAE_RADIUS, stereometria_vector(centrum.x,
                centrum.y - BACAE_RADIUS, centrum.z), 0.0f, III,
            0.0f, 1.0f, FALSUM);
    }
}

/*
 * Caulis quisque tres partes habet: exit ex radice, patet, ad
 * apicem erigitur; ex medio virga una exit. Glebae foliorum apices
 * et media tegunt; humiles et latae in tapete, rotundae in frutice.
 * Fortuita STRUCTURAE et FOLIORUM rivi separati sunt: tempus anni
 * virgas non mutat.
 */
interior Statua*
_vaccinium_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
      constans f32* v         = petitio->valores;
    StatuaStructor* structor  = statua_structor_creare(piscina);
              Sors  figura;
              Sors  frondes;
              Sors  sors_bacarum;
               f32  pondera[IV];
               f32  copia;
               f32  bacae;
               f32  statura  = v[PAR_STATURA];
               f32  altitudo = (0.42f + 1.75f * statura)
                   * v[PAR_ALTITUDO];
               f32 radius   = (0.55f + 0.42f * statura)
                   * v[PAR_LATITUDO];
               f32 crassa = 0.012f + 0.020f * statura;
               i32 caules = (i32)(v[PAR_CAULES] + 0.5f);
               s32 virgae;
               s32 clara;
               s32 obscura;
               s32 bacarum;
               i32 k;

    si (!structor)
    {
        redde NIHIL;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    copia    = _copia_temporis(COPIA_FOLIORUM, pondera);
    bacae    = _copia_temporis(COPIA_BACARUM, pondera)
        * v[PAR_BACAE];
    virgae   = _materiam_temporis(structor, VIRGAE, pondera, 0.0f);
    clara    = _materiam_temporis(structor, FOLIA_CLARA, pondera,
        1.0f);
    obscura  = _materiam_temporis(structor, FOLIA_OBSCURA, pondera,
        1.0f);
    bacarum  = statua_structor_materia(structor, 70.0f, 84.0f, 138.0f,
        FALSUM);
    (vacuum)statua_structor_materiam_ventilare(structor, bacarum,
        1.0f, 0.0f);
    sors_seminare(&figura, (i64)petitio->semen,
        (i64)RIVUS_STRUCTURAE);
    sors_seminare(&frondes, (i64)petitio->semen,
        (i64)RIVUS_FOLIORUM);
    sors_seminare(&sors_bacarum, (i64)petitio->semen,
        (i64)RIVUS_BACARUM);

    per (k = ZEPHYRUM; k < caules; k++)
    {
        f32 versus = (f32)k * 2.39996f + _inter(&figura, -0.4f, 0.4f);
        f32 pars   = (f32)sqrt((f64)(((f32)k + 0.5f)
            / (f32)caules));
        f32 foras  = radius * pars * _inter(&figura, 0.8f, 1.1f);
        f32 altum  = altitudo * (1.0f - 0.38f * pars * pars)
            * _inter(&figura, 0.80f, 1.0f);
        f32 c_x     = (f32)cos((f64)versus);
        f32 c_z     = (f32)sin((f64)versus);
        f32 flexus  = v[PAR_VENTUS] * altum * 0.45f;
        i32 g;

        StereometriaVector pes = stereometria_vector(
            foras * 0.15f * c_x, -0.05f, foras * 0.15f * c_z);
        StereometriaVector medium = stereometria_vector(
            foras * 0.72f * c_x + flexus * 0.3f, altum * 0.45f,
            foras * 0.72f * c_z);
        StereometriaVector apex = stereometria_vector(
            foras * c_x + flexus, altum, foras * c_z);
        f32 ramus = versus + _inter(&figura, -1.4f, 1.4f);
        StereometriaVector virga = stereometria_vector(
            medium.x + radius * 0.35f * (f32)cos((f64)ramus)
                + flexus * 0.3f,
            altum * _inter(&figura, 0.66f, 0.82f),
            medium.z + radius * 0.35f * (f32)sin((f64)ramus));

        statua_structor_tubus(structor, virgae, pes, crassa, medium,
            crassa * 0.7f, IV, 0.0f, 0.5f, FALSUM);
        statua_structor_tubus(structor, virgae, medium, crassa * 0.7f,
            apex, 0.0f, III, 0.5f, 1.0f, FALSUM);
        statua_structor_tubus(structor, virgae, medium, crassa * 0.5f,
            virga, 0.0f, III, 0.5f, 1.0f, FALSUM);

        per (g = ZEPHYRUM; g < III; g++)
        {
            StereometriaVector locus = g == ZEPHYRUM ? apex
                : g == I ? virga : medium;
            StereometriaVector radii;
            f32 mensura = radius * 0.40f * v[PAR_FOLIA_DENSITAS]
                * _inter(&frondes, 0.75f, 1.15f)
                * (g == II ? 0.8f : 1.0f);
            f32 sors_copiae   = sors_f32(&frondes);
            i32 semen_glebae  = (i32)(sors_f32(&frondes) * 65535.0f);

            si (sors_copiae >= copia)
            {
                perge;
            }
            mensura *= 0.7f + 0.3f * copia;
            locus.y -= mensura * 0.25f;
            si (locus.y < mensura * 0.35f)
            {
                locus.y = mensura * 0.35f;
            }
            radii = stereometria_vector(mensura,
                mensura * (0.45f + 0.25f * statura), mensura);
            statua_structor_gleba(structor,
                ((k + g) & I) ? obscura : clara, locus, radii,
                0.45f, semen_glebae);
            _bacas_struere(structor, bacarum, &sors_bacarum, locus,
                radii, bacae * 0.6f);
        }
    }

    redde statua_structor_finire(structor);
}

constans Genitor*
genitor_vaccinium (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "vaccinium", "blueberry shrub (heath mat to tall bush)",
        PARAMETRA_VACCINII, PARAMETRA, _vaccinium_gignere, NIHIL,
        NIHIL, FALSUM
    };

    redde &GENITOR;
}
