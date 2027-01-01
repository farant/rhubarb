/* ambulator_nexus_castra.c - vide ambulator_nexus_castra.h */

#include "ambulator_nexus_castra.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-castra", OPTIO_LONGUS,
      offsetof(OptionesCastrorum, castra),
      "0", "1", NIHIL, "0/1",
      "travelling merchants and their camps" }
};

OptionesPars
ambulator_nexus_castra_optiones (
    OptionesCastrorum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->castra     = -I;
    pars.titulus  = "Camps";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
