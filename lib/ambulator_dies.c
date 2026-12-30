/* ambulator_dies.c - vide ambulator_dies.h */

#include "ambulator_dies.h"
#include "constitutio_mores.h"
#include <stddef.h>

#define HORAE_MINUTAE  LX

hic_manens constans ConstitutioMos MORES[] = {
    { "dies.secundae", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorDiesMores, secundae),
      "0", "86400", "60",
      "Seconds a whole day lasts; 0 stops the clock" },
    { "dies.tempori", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorDiesMores, tempori),
      "0", "1000", "1",
      "Days in each season; 0 keeps the season" }
};

AmbulatorDiesMores
ambulator_dies_mores_ordinarii (vacuum)
{
    AmbulatorDiesMores m;

    m.secundae  = 1200;
    m.tempori   = III;
    redde m;
}

b32
ambulator_dies_constitutio_instituere (
           Constitutio* tabula,
    AmbulatorDiesMores* mores,
      ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "dies", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

vacuum
ambulator_diem_scribere (
        PossessionesTempus* tempus,
    constans AmbulatorDies* dies)
{
    s32 minuta = (s32)(dies->hora * (f32)HORAE_MINUTAE);

    si (minuta < ZEPHYRUM)
    {
        minuta = ZEPHYRUM;
    }
    si (minuta >= (s32)POSSESSIONES_DIEI_MINUTAE)
    {
        minuta = (s32)POSSESSIONES_DIEI_MINUTAE - I;
    }
    tempus->notus   = I;
    tempus->minuta  = minuta;
    tempus->anni    = (s32)(dies->tempus_anni % IV);
    tempus->dies    = dies->dies_acti > POSSESSIONES_DIES_MAXIMI
        ? (s32)POSSESSIONES_DIES_MAXIMI : (s32)dies->dies_acti;
}

b32
ambulator_diem_legere (
    constans PossessionesTempus* tempus,
                  AmbulatorDies* dies)
{
    si (!tempus->notus)
    {
        redde FALSUM;
    }
    /* minuta media: iterum scripta eadem minuta redit, neque fractio
     * binaria eam paulatim retro trahit */
    dies->hora         = ((f32)tempus->minuta + 0.5f)
        / (f32)HORAE_MINUTAE;
    dies->tempus_anni  = (i32)tempus->anni;
    dies->dies_acti    = (i32)tempus->dies;
    redde VERUM;
}
