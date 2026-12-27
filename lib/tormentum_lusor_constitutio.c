/* tormentum_lusor_constitutio.c - mores tormenti dirigendi in tabula
 * communi; caput include/tormentum_lusor_constitutio.h
 */

#include "tormentum_lusor_constitutio.h"
#include "constitutio_mores.h"

#include <stddef.h>

hic_manens constans ConstitutioMos MORES[] = {
    { "tormentum.meta.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(TormentumLusorMores, celeritas),
      "5", "200", "5",
      "Catapult: how fast the target moves while aiming, units per "
      "second" },
    { "tormentum.oculus.inclinatio", CONSTITUTIO_FRACTUS,
      offsetof(TormentumLusorMores, inclinatio),
      "10", "80", "1",
      "Catapult camera: tilt while aiming, degrees looking down" },
    { "tormentum.oculus.distantia", CONSTITUTIO_FRACTUS,
      offsetof(TormentumLusorMores, distantia),
      "5", "100", "1",
      "Catapult camera: distance for a very short throw" },
    { "tormentum.oculus.distantia_per_iter", CONSTITUTIO_FRACTUS,
      offsetof(TormentumLusorMores, distantia_per_iter),
      "0", "3", "0.05",
      "Catapult camera: extra distance per unit of throw length" },
    { "tormentum.oculus.altitudinis_pars", CONSTITUTIO_FRACTUS,
      offsetof(TormentumLusorMores, altitudinis_pars),
      "0", "5", "0.1",
      "Catapult camera: how much a high arc counts as throw length" },
    { "tormentum.oculus.scopi_pars", CONSTITUTIO_FRACTUS,
      offsetof(TormentumLusorMores, scopi_pars),
      "0", "1", "0.05",
      "Catapult camera: how far up the arc it looks, 0 to 1" }
};

b32
tormentum_lusor_constitutio_instituere (
            Constitutio* tabula,
    TormentumLusorMores* mores,
       ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "tormentum", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
