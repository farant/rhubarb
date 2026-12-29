/* grex_constitutio.c - mores gregum in tabula communi; caput
 * include/grex_constitutio.h
 */

#include "grex_constitutio.h"
#include "constitutio_mores.h"

#include <stddef.h>

/* fines iidem quos grex.c cogit; XII est GREX_GREGIS_MAXIMA */
hic_manens constans ConstitutioMos OVES[] = {
    { "grex.oves.corpus", CONSTITUTIO_FRACTUS,
      offsetof(GrexMores, radius_corporis),
      "0.05", "2", "0.05",
      "Sheep: body radius on the ground" },
    { "grex.oves.gressus", CONSTITUTIO_FRACTUS,
      offsetof(GrexMores, celeritas_gressus),
      "0.1", "10", "0.1",
      "Sheep: walking speed, units per second" },
    { "grex.oves.cursus", CONSTITUTIO_FRACTUS,
      offsetof(GrexMores, celeritas_cursus),
      "0.1", "30", "0.25",
      "Sheep: running speed when they flee, never below walking" },
    { "grex.oves.radius", CONSTITUTIO_FRACTUS,
      offsetof(GrexMores, radius_gregis),
      "1", "40", "0.5",
      "Sheep: how far from the herd's centre they graze" },
    { "grex.oves.metus", CONSTITUTIO_FRACTUS,
      offsetof(GrexMores, metus),
      "0", "40", "0.5",
      "Sheep: how close you can come before they flee" },
    { "grex.oves.spatium", CONSTITUTIO_FRACTUS,
      offsetof(GrexMores, spatium_sedis),
      "8", "1000", "5",
      "Sheep: size of the cell that holds at most one herd" },
    { "grex.oves.frequentia", CONSTITUTIO_FRACTUS,
      offsetof(GrexMores, frequentia),
      "0", "1", "0.05",
      "Sheep: share of cells that have a herd" },
    { "grex.oves.minima", CONSTITUTIO_NUMERUS,
      offsetof(GrexMores, minima),
      "1", "12", "1",
      "Sheep: fewest animals in a herd" },
    { "grex.oves.maxima", CONSTITUTIO_NUMERUS,
      offsetof(GrexMores, maxima),
      "1", "12", "1",
      "Sheep: most animals in a herd" }
};

b32
grex_constitutio_instituere (
         Constitutio* tabula,
           GrexMores* oves,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "grex", I, OVES,
        (i32)(magnitudo(OVES) / magnitudo(OVES[ZEPHYRUM])), oves,
        causa);
}
