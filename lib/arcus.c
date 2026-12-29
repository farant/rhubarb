/* arcus.c - vide arcus.h */

#include "arcus.h"
#include <string.h>

#define FINIS { IACTUS_MUTATIO_NULLA, IACTUS_QUOT, 0.0f }

hic_manens constans IactusModusForma MODI[ARCUS_MODI] = {
    { "Pierce", "Pierce: goes straight through three enemies",
        { { IACTUS_MUTATIO_ADDE, IACTUS_PENETRAT, 3.0f }, FINIS, FINIS,
            FINIS } },
    { "Twin", "Twin: two arrows side by side",
        { { IACTUS_MUTATIO_ADDE, IACTUS_QUOT, 1.0f },
          { IACTUS_MUTATIO_PONE, IACTUS_PARALLELA, 0.55f }, FINIS,
              FINIS } },
    { "Quick draw", "Quick draw: draws the bow twice as fast",
        { { IACTUS_MUTATIO_MULTIPLICA, IACTUS_TENDIT, 2.2f }, FINIS,
            FINIS, FINIS } },
    { "Ricochet", "Ricochet: bounces to the next enemy, and off walls",
        { { IACTUS_MUTATIO_ADDE, IACTUS_SALTUS, 3.0f }, FINIS, FINIS,
            FINIS } },
    { "Frost", "Frost: chills, freezes, and leaves ice where it hits",
        { { IACTUS_MUTATIO_ADDE, IACTUS_ONUS_FRIGORIS, 0.7f },
          { IACTUS_MUTATIO_ADDE, IACTUS_AREA, 0.5f }, FINIS, FINIS } },
    { "Fire", "Fire: sets enemies alight, and the fire spreads",
        { { IACTUS_MUTATIO_ADDE, IACTUS_ONUS_IGNIS, 1.0f },
          { IACTUS_MUTATIO_ADDE, IACTUS_AREA, 0.5f }, FINIS, FINIS } },
    { "Electric", "Electric: lightning that jumps from enemy to enemy",
        { { IACTUS_MUTATIO_ADDE, IACTUS_ONUS_FULMINIS, 1.0f }, FINIS,
            FINIS, FINIS } },
    { "Skewer", "Skewer: carries everyone it hits along with it",
        { { IACTUS_MUTATIO_PONE, IACTUS_TRAHIT, 1.0f },
          { IACTUS_MUTATIO_ADDE, IACTUS_PENETRAT, 3.0f }, FINIS,
              FINIS } },
    { "Fan", "Fan: five arrows, spread out",
        { { IACTUS_MUTATIO_ADDE, IACTUS_QUOT, 3.0f },
          { IACTUS_MUTATIO_MULTIPLICA, IACTUS_PARALLELA, 0.0f }, FINIS,
              FINIS } },
    { "Triple shot", "Triple shot: a full draw shoots three in a row",
        { { IACTUS_MUTATIO_ADDE, IACTUS_SERIES, 2.0f }, FINIS, FINIS,
            FINIS } },
    { "Splinter", "Splinter: breaks into more arrows at every bounce",
        { { IACTUS_MUTATIO_ADDE, IACTUS_FRAGMENTA, 2.0f }, FINIS, FINIS,
            FINIS } },
    { "Ice lane", "Ice lane: freezes the whole floor along its path",
        { { IACTUS_MUTATIO_ADDE, IACTUS_VESTIGIUM_FRIGORIS, 0.8f },
            FINIS, FINIS, FINIS } },
    { "Fire lane", "Fire lane: burns the whole floor along its path",
        { { IACTUS_MUTATIO_ADDE, IACTUS_VESTIGIUM_IGNIS, 0.8f }, FINIS,
            FINIS, FINIS } },
    { "Live wire", "Live wire: lightning strikes whoever it flies past",
        { { IACTUS_MUTATIO_ADDE, IACTUS_FULMEN_VOLANS, 2.6f }, FINIS,
            FINIS, FINIS } },
    { "Nail", "Nail: pins skewered enemies to the wall",
        { { IACTUS_MUTATIO_PONE, IACTUS_FIGIT, 3.0f }, FINIS, FINIS,
            FINIS } },
    { "Arrow rain", "Arrow rain: eight arrows fall where it ends",
        { { IACTUS_MUTATIO_ADDE, IACTUS_PLUVIA, 8.0f }, FINIS, FINIS,
            FINIS } },
    { "Ballista", "Ballista: a full draw shoots a tree trunk",
        { { IACTUS_MUTATIO_PONE, IACTUS_TRABS, 3.2f }, FINIS, FINIS,
            FINIS } },
    { "Seeker", "Seeker: bends in the air towards enemies",
        { { IACTUS_MUTATIO_ADDE, IACTUS_QUAERIT, 5.0f }, FINIS, FINIS,
            FINIS } },
    { "Blizzard", "Blizzard: bursts into a huge circle of ice",
        { { IACTUS_MUTATIO_ADDE, IACTUS_AREA, 1.8f },
          { IACTUS_MUTATIO_ADDE, IACTUS_ONUS_FRIGORIS, 0.6f }, FINIS,
              FINIS } },
    { "Firework", "Firework: blows up into a ring of burning arrows",
        { { IACTUS_MUTATIO_ADDE, IACTUS_SCINTILLAE, 8.0f },
          { IACTUS_MUTATIO_ADDE, IACTUS_AREA, 0.6f }, FINIS, FINIS } },
    { "Thunderbolt",
        "Thunderbolt: lightning strikes near where it ends",
        { { IACTUS_MUTATIO_ADDE, IACTUS_FULMEN_CADENS, 6.0f },
          { IACTUS_MUTATIO_ADDE, IACTUS_ONUS_FULMINIS, 1.0f }, FINIS,
              FINIS } }
};

IactusForma
arcus_sagitta (vacuum)
{
    IactusForma f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.campi[IACTUS_QUOT]       = 1.0f;
    f.campi[IACTUS_LATITUDO]   = 0.16f;
    f.campi[IACTUS_CELERITAS]  = 30.0f;
    f.campi[IACTUS_PORTATA]    = 15.0f;
    f.campi[IACTUS_CORPUS]     = 0.14f;
    f.campi[IACTUS_AREA]       = 0.1f;
    f.campi[IACTUS_DAMNUM]     = 2.0f;
    f.campi[IACTUS_IMPULSUS]   = 5.0f;
    f.campi[IACTUS_VIGOR]      = 1.0f;
    f.campi[IACTUS_RECTA]      = 1.0f;
    f.campi[IACTUS_TENDIT]     = 1.0f;
    redde f;
}

constans character*
arcus_modi_titulus (
    ArcusModus modus)
{
    redde (i32)modus < ARCUS_MODI ? MODI[modus].titulus : "";
}

constans character*
arcus_modi_descriptio (
    ArcusModus modus)
{
    redde (i32)modus < ARCUS_MODI ? MODI[modus].descriptio : "";
}

vacuum
arcus_componere (
    constans IactusForma* forma,
                     i32  modi,
             IactusForma* exitus)
{
    iactus_modos_componere(forma, MODI, ARCUS_MODI, modi, exitus);
}
