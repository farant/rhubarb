/* iactus.c - vide iactus.h */

#include "iactus.h"
#include <math.h>
#include <string.h>

#define MUTATIONES  IV           /* summa per modum */

nomen enumeratio {
    MUTATIO_NULLA = ZEPHYRUM,    /* finis seriei */
    MUTATIO_PONE,
    MUTATIO_ADDE,
    MUTATIO_MULTIPLICA,
    MUTATIONUM
} MutatioOperatio;

nomen structura {
    MutatioOperatio operatio;
       IactusCampus campus;
                f32 valor;
} Mutatio;

#define FINIS { MUTATIO_NULLA, IACTUS_QUOT, 0.0f }

hic_manens constans structura {
    constans character* titulus;
    constans character* descriptio;
               Mutatio  mutationes[MUTATIONES];
} MODI[IACTUS_MODI] = {
    { "Split", "Split: three acorns at once",
        { { MUTATIO_ADDE, IACTUS_QUOT, 2.0f }, FINIS, FINIS, FINIS } },
    { "Bounce", "Bounce: jumps on between enemies and off walls",
        { { MUTATIO_ADDE, IACTUS_SALTUS, 4.0f }, FINIS, FINIS,
            FINIS } },
    { "Big", "Big: a huge acorn that hits a wide circle",
        { { MUTATIO_MULTIPLICA, IACTUS_CORPUS, 2.4f },
          { MUTATIO_MULTIPLICA, IACTUS_AREA, 2.0f },
          { MUTATIO_MULTIPLICA, IACTUS_IMPULSUS, 1.6f }, FINIS } },
    { "Sprout", "Sprout: grows a little turret where it lands",
        { { MUTATIO_PONE, IACTUS_GERMEN, 1.0f }, FINIS, FINIS,
            FINIS } },
    { "Frost", "Frost: chills, freezes, and leaves ice on the floor",
        { { MUTATIO_ADDE, IACTUS_ONUS_FRIGORIS, 0.6f }, FINIS, FINIS,
            FINIS } },
    { "Fire", "Fire: sets enemies alight, and the fire spreads",
        { { MUTATIO_ADDE, IACTUS_ONUS_IGNIS, 1.0f }, FINIS, FINIS,
            FINIS } },
    { "Electric", "Electric: lightning that jumps from enemy to enemy",
        { { MUTATIO_ADDE, IACTUS_ONUS_FULMINIS, 1.0f }, FINIS, FINIS,
            FINIS } },
    { "Five", "Five: five acorns at once",
        { { MUTATIO_ADDE, IACTUS_QUOT, 2.0f }, FINIS, FINIS, FINIS } },
    { "Snowball", "Snowball: grows every time it bounces",
        { { MUTATIO_ADDE, IACTUS_SALTUS, 1.0f },
          { MUTATIO_ADDE, IACTUS_INCREMENTUM, 0.3f }, FINIS, FINIS } },
    { "Launch", "Launch: throws enemies up into the air",
        { { MUTATIO_ADDE, IACTUS_SUBLATIO, 9.0f }, FINIS, FINIS,
            FINIS } },
    { "Busy sprout", "Busy sprout: turrets shoot twice as fast",
        { { MUTATIO_MULTIPLICA, IACTUS_VIGOR, 2.2f }, FINIS, FINIS,
            FINIS } },
    { "Deep freeze", "Deep freeze: freezes solid with one hit",
        { { MUTATIO_ADDE, IACTUS_ONUS_FRIGORIS, 0.6f }, FINIS, FINIS,
            FINIS } },
    { "Wildfire", "Wildfire: leaves a much bigger fire",
        { { MUTATIO_ADDE, IACTUS_MACULA_IGNIS, 0.8f }, FINIS, FINIS,
            FINIS } },
    { "Lightning rod", "Lightning rod: a miss still strikes someone",
        { { MUTATIO_ADDE, IACTUS_FULMEN_CADENS, 5.0f }, FINIS, FINIS,
            FINIS } },
    { "Ring", "Ring: eight acorns, all around you",
        { { MUTATIO_ADDE, IACTUS_QUOT, 3.0f },
          { MUTATIO_PONE, IACTUS_ORBIS, 1.0f }, FINIS, FINIS } },
    { "Boomerang", "Boomerang: flies back, catch it to throw again",
        { { MUTATIO_PONE, IACTUS_REDITUS, 1.0f }, FINIS, FINIS,
            FINIS } },
    { "Giant", "Giant: an enormous acorn that hits even harder",
        { { MUTATIO_MULTIPLICA, IACTUS_CORPUS, 1.6f },
          { MUTATIO_MULTIPLICA, IACTUS_AREA, 1.5f },
          { MUTATIO_ADDE, IACTUS_DAMNUM, 1.0f }, FINIS } },
    { "Garden", "Garden: turrets shoot acorns that sprout too",
        { { MUTATIO_ADDE, IACTUS_GERMEN, 1.0f }, FINIS, FINIS,
            FINIS } },
    { "Ice trail", "Ice trail: leaves ice behind as it flies",
        { { MUTATIO_ADDE, IACTUS_VESTIGIUM_FRIGORIS, 0.8f }, FINIS,
            FINIS, FINIS } },
    { "Fire trail", "Fire trail: leaves fire behind as it flies",
        { { MUTATIO_ADDE, IACTUS_VESTIGIUM_IGNIS, 0.8f }, FINIS, FINIS,
            FINIS } },
    { "Storm", "Storm: lightning strikes whatever it flies over",
        { { MUTATIO_ADDE, IACTUS_FULMEN_VOLANS, 2.6f }, FINIS, FINIS,
            FINIS } }
};

/* octo directiones: numeri certi, sine sinu */
#define DIAGONALIS  0.70710678f

hic_manens constans f32 ORBIS[VIII][II] = {
    { 1.0f, 0.0f }, { DIAGONALIS, DIAGONALIS }, { 0.0f, 1.0f },
    { -DIAGONALIS, DIAGONALIS }, { -1.0f, 0.0f },
    { -DIAGONALIS, -DIAGONALIS }, { 0.0f, -1.0f },
    { DIAGONALIS, -DIAGONALIS }
};

IactusForma
iactus_glandis (vacuum)
{
    IactusForma f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.campi[IACTUS_QUOT]       = 1.0f;
    f.campi[IACTUS_LATITUDO]   = 0.3f;
    f.campi[IACTUS_CELERITAS]  = 13.0f;
    f.campi[IACTUS_GRAVITAS]   = 18.0f;
    f.campi[IACTUS_PORTATA]    = 8.0f;
    f.campi[IACTUS_CORPUS]     = 0.2f;
    f.campi[IACTUS_AREA]       = 0.9f;
    f.campi[IACTUS_DAMNUM]     = 1.0f;
    f.campi[IACTUS_IMPULSUS]   = 4.0f;
    f.campi[IACTUS_SALTUS]     = 0.0f;
    f.campi[IACTUS_GERMEN]     = 0.0f;
    f.campi[IACTUS_VIGOR]      = 1.0f;
    redde f;
}

constans character*
iactus_modi_titulus (
    IactusModus modus)
{
    redde (i32)modus < IACTUS_MODI ? MODI[modus].titulus : "";
}

constans character*
iactus_modi_descriptio (
    IactusModus modus)
{
    redde (i32)modus < IACTUS_MODI ? MODI[modus].descriptio : "";
}

vacuum
iactus_componere (
    constans IactusForma* forma,
                     i32  modi,
             IactusForma* exitus)
{
    IactusForma f = *forma;
            i32 operatio;
            i32 k;
            i32 j;

    per (operatio = MUTATIO_PONE; operatio < MUTATIONUM; operatio++)
    {
        per (k = ZEPHYRUM; k < IACTUS_MODI; k++)
        {
            si (!(modi & IACTUS_VEXILLUM(k)))
            {
                perge;
            }
            per (j = ZEPHYRUM; j < MUTATIONES; j++)
            {
                constans Mutatio* m = &MODI[k].mutationes[j];
                             f32* v = &f.campi[m->campus];

                si ((i32)m->operatio != operatio)
                {
                    perge;
                }
                *v = m->operatio == MUTATIO_PONE ? m->valor
                    : (m->operatio == MUTATIO_ADDE ? *v + m->valor
                    : *v * m->valor);
            }
        }
    }
    *exitus = f;
}

i32
iactus_numerus (
    constans IactusForma* forma,
            IactusCampus  campus)
{
    f32 v = forma->campi[campus];

    redde v > 0.0f ? (i32)(v + 0.5f) : ZEPHYRUM;
}

vacuum
iactus_directio (
    constans IactusForma* forma,
                     i32  index,
                     f32* x,
                     f32* z)
{
    f32 quot     = (f32)iactus_numerus(forma, IACTUS_QUOT);
    f32 latus    = ((f32)index - (quot - 1.0f) * 0.5f)
        * forma->campi[IACTUS_LATITUDO];
    f32 ratio     = 1.0f / (f32)sqrt((f64)(1.0f + latus * latus));
    f32 rectum_x  = *x;
    f32 rectum_z  = *z;

    si (forma->campi[IACTUS_ORBIS] > 0.0f)
    {
        constans f32* d = ORBIS[index * VIII / iactus_numerus(forma,
            IACTUS_QUOT) % VIII];

        *x = rectum_x * d[ZEPHYRUM] - rectum_z * d[I];
        *z = rectum_z * d[ZEPHYRUM] + rectum_x * d[I];
        redde;
    }
    *x = (rectum_x - rectum_z * latus) * ratio;
    *z = (rectum_z + rectum_x * latus) * ratio;
}
