/* ambulator_nexus_sonus.c - vide ambulator_nexus_sonus.h */

#include "ambulator_nexus_sonus.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-sonus", OPTIO_LONGUS,
      offsetof(OptionesSoni, sonus),
      "0", "200", "100", "N",
      "loudness" },
    { "-soni", OPTIO_TEXTUS,
      offsetof(OptionesSoni, via),
      NIHIL, NIHIL, NIHIL, "DIR",
      "take sounds from here only" }
};

OptionesPars
ambulator_nexus_sonus_optiones (
    OptionesSoni* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Sound";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
