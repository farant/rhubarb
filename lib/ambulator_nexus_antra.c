/* ambulator_nexus_antra.c - vide ambulator_nexus_antra.h */

#include "ambulator_nexus_antra.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-antra", OPTIO_LONGUS,
      offsetof(OptionesAntrorum, antra),
      "0", "3", NIHIL, "N",
      "cave mouths; 2 and 3 are tests" }
};

OptionesPars
ambulator_nexus_antra_optiones (
    OptionesAntrorum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->antra      = -I;
    pars.titulus  = "Caves";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
