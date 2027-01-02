/* ambulator_nexus_officina.c - vide ambulator_nexus_officina.h */

#include "ambulator_nexus_officina.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-genitor", OPTIO_TEXTUS,
      offsetof(OptionesOfficinae, genitor),
      NIHIL, NIHIL, NIHIL, "NAME",
      "open the test world of a generator" },
    { "-mundus", OPTIO_TEXTUS,
      offsetof(OptionesOfficinae, mundus),
      NIHIL, NIHIL, NIHIL, "NAME",
      "with -genitor: which test world" },
    { "-tempus", OPTIO_LONGUS,
      offsetof(OptionesOfficinae, tempus),
      "0", "3", "1", "N",
      "with -genitor: spring, summer, autumn, winter" },
    { "-semen", OPTIO_LONGUS,
      offsetof(OptionesOfficinae, semen),
      "0", "1000000", "0", "SEED",
      "with -genitor: the seed of the first thing" },
    { "-resumere", OPTIO_VEXILLUM,
      offsetof(OptionesOfficinae, resumere),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "with -genitor: go on where the panel was left" }
};

OptionesPars
ambulator_nexus_officina_optiones (
    OptionesOfficinae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Workshop";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
