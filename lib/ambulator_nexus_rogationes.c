/* ambulator_nexus_rogationes.c - vide ambulator_nexus_rogationes.h */

#include "ambulator_nexus_rogationes.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-rogationes", OPTIO_LONGUS,
      offsetof(OptionesRogationum, rogationes),
      "0", "2", "1", "N",
      "answer on a local port; 2: take orders too" }
};

OptionesPars
ambulator_nexus_rogationes_optiones (
    OptionesRogationum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Questions from outside";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
