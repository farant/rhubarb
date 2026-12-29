/* harena_mores.c - vide harena_mores.h */

#include "harena_mores.h"
#include "constitutio_mores.h"
#include <stddef.h>

hic_manens constans ConstitutioMos MORES[] = {
    { "harena.oculus.altitudo", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_altitudo),
      "4", "30", "0.5",
      "Camera: how much of the room you see, top to bottom" },
    { "harena.oculus.campus", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_campus),
      "4", "70", "1",
      "Camera: view angle; small is flatter" },
    { "harena.oculus.inclinatio", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_inclinatio),
      "15", "80", "1",
      "Camera: degrees it looks down" },
    { "harena.oculus.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_celeritas),
      "0.5", "30", "0.5",
      "Camera: how quickly it follows" },
    { "harena.oculus.sequela", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_sequela),
      "0", "1", "0.05",
      "Camera: 0 stays on the room, 1 stays on you" },
    { "harena.quassatio", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, quassatio),
      "0", "4", "0.1",
      "Screen shake; 0 is none" },
    { "harena.spora_altitudo", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, spora_altitudo),
      "0.3", "3", "0.05",
      "Sporeling: height; you are 2" },
    { "harena.vestigium", CONSTITUTIO_VERITAS,
      offsetof(HarenaMores, vestigium),
      NIHIL, NIHIL, NIHIL,
      "Show the trail of the weapon" },
    { "harena.candor", CONSTITUTIO_VERITAS,
      offsetof(HarenaMores, candor),
      NIHIL, NIHIL, NIHIL,
      "Flash white when hit" },
    { "harena.admonitio", CONSTITUTIO_VERITAS,
      offsetof(HarenaMores, admonitio),
      NIHIL, NIHIL, NIHIL,
      "Creatures turn red before they attack" }
};

HarenaMores
harena_mores_ordinarii (vacuum)
{
    HarenaMores m;

    m.oculi_altitudo    = 9.5f;
    m.oculi_campus      = 16.0f;
    m.oculi_inclinatio  = 35.0f;
    m.oculi_celeritas   = 5.0f;
    m.oculi_sequela     = 0.7f;
    m.quassatio         = 1.0f;
    m.spora_altitudo    = 1.1f;
    m.vestigium         = VERUM;
    m.candor            = VERUM;
    m.admonitio         = VERUM;
    redde m;
}

b32
harena_mores_instituere (
         Constitutio* tabula,
         HarenaMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "harena", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
