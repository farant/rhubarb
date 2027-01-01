/* ambulator_nexus_aliger.c - vide ambulator_nexus_aliger.h */

#include "ambulator_nexus_aliger.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-aliger", OPTIO_LONGUS,
      offsetof(OptionesAligeri, aliger),
      "0", "1", "0", "0/1",
      "start in the flying machine" }
};

OptionesPars
ambulator_nexus_aliger_optiones (
    OptionesAligeri* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Flying machine";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
