/* ambulator_nexus_tempus.c - vide ambulator_nexus_tempus.h */

#include "ambulator_nexus_tempus.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-hora", OPTIO_LONGUS,
      offsetof(OptionesTemporis, hora),
      "0", "23", NIHIL, "H",
      "the hour at the start" },
    { "-minuta", OPTIO_LONGUS,
      offsetof(OptionesTemporis, minuta),
      "0", "59", "0", "M",
      "with -hora: the minute" },
    { "-dies", OPTIO_LONGUS,
      offsetof(OptionesTemporis, dies),
      "0", "1000000", NIHIL, "SECONDS",
      "how long a day lasts; 0: the clock stands" },
    { "-tempus-anni", OPTIO_LONGUS,
      offsetof(OptionesTemporis, tempus_anni),
      "0", "3", "1", "N",
      "spring, summer, autumn, winter" },
    { "-tempus-dies", OPTIO_LONGUS,
      offsetof(OptionesTemporis, tempus_dies),
      "0", "1000", NIHIL, "N",
      "days per season; 0: it stays" },
    { "-lactea", OPTIO_LONGUS,
      offsetof(OptionesTemporis, lactea),
      "0", "1000", "100", "N",
      "how bright the milky way is" }
};

OptionesPars
ambulator_nexus_tempus_optiones (
    OptionesTemporis* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->hora         = -I;
    o->dies         = -I;
    o->tempus_dies  = -I;
    pars.titulus    = "Hour and season";
    pars.tabula     = OPTIONES;
    pars.numerus    = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes      = o;
    redde pars;
}
