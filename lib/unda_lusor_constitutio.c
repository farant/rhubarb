/* unda_lusor_constitutio.c - vide unda_lusor_constitutio.h */

#include "unda_lusor_constitutio.h"
#include "constitutio_mores.h"

#include <stddef.h>

hic_manens constans ConstitutioMos MORES[] = {
    { "unda.activa", CONSTITUTIO_VERITAS,
      offsetof(UndaLusorMores, activa),
      NIHIL, NIHIL, NIHIL,
      "Earth surfing: the player can ride a wave of earth" },
    { "unda.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, celeritas),
      "5", "40", "1",
      "Earth surfing: speed along the ground, units per second "
      "(running is 9)" },
    { "unda.acceleratio", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, acceleratio),
      "5", "200", "5",
      "Earth surfing: how fast it reaches full speed" },
    { "unda.versura", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, versura),
      "30", "720", "10",
      "Earth surfing: how fast it turns, degrees per second" },
    { "unda.altitudo", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, altitudo),
      "0", "3", "0.1",
      "Earth surfing: how high the wave lifts the player" },
    { "unda.tegit", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, tegit),
      "0", "3", "0.1",
      "Earth surfing: boulders up to this height disappear under the "
      "wave; keep it below unda.altitudo" },
    { "unda.saltus", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, saltus),
      "0", "40", "1",
      "Earth surfing: upward speed when leaping off the wave" },
    { "unda.volatus", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, volatus),
      "0", "40", "1",
      "Earth surfing: highest upward speed when flying off a cliff "
      "top" },
    { "unda.agger", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, agger),
      "0", "1", "0.1",
      "Earth surfing: how much a charged ride up a cliff turns upward, "
      "0 = it flies on over the top" },
    { "unda.onus", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, onerandi_tempus),
      "0.1", "3", "0.1",
      "Earth surfing: seconds of holding the jump button for a full "
      "charge" },
    { "unda.impetus", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, impetus),
      "0", "40", "1",
      "Earth surfing: speed a full charge adds when it is released" },
    { "unda.summa", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, summa),
      "10", "60", "1",
      "Earth surfing: highest speed of all, with bursts and downhill "
      "runs" },
    { "unda.oculus.recessus", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, oculi_recessus),
      "1", "3", "0.05",
      "Earth surfing camera: how much further back it goes" },
    { "unda.oculus.sequela", CONSTITUTIO_FRACTUS,
      offsetof(UndaLusorMores, oculi_sequela),
      "0", "10", "0.25",
      "Earth surfing camera: how fast it swings behind the player, "
      "0 = never" }
};

b32
unda_lusor_constitutio_instituere (
         Constitutio* tabula,
      UndaLusorMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "unda", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
