/* ambulator_nexus_viae.c - vide ambulator_nexus_viae.h */

#include "ambulator_nexus_viae.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-viae", OPTIO_LONGUS,
      offsetof(OptionesViarum, viae),
      "0", "1", NIHIL, "0/1",
      "roads on the new island" },
    { "-viatores", OPTIO_LONGUS,
      offsetof(OptionesViarum, viatores),
      "0", "64", NIHIL, "N",
      "how many travelers" }
};

OptionesPars
ambulator_nexus_viae_optiones (
    OptionesViarum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->viae       = -I;
    o->viatores   = -I;
    pars.titulus  = "Roads";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
