/* ambulator_nexus_unda.c - vide ambulator_nexus_unda.h */

#include "ambulator_nexus_unda.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-circuli", OPTIO_LONGUS,
      offsetof(OptionesUndae, circuli),
      "0", "3", "1", "N",
      "rings for the earth wave; 2 and 3 are tests" }
};

OptionesPars
ambulator_nexus_unda_optiones (
    OptionesUndae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Surfing";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
