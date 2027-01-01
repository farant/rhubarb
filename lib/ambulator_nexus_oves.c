/* ambulator_nexus_oves.c - vide ambulator_nexus_oves.h */

#include "ambulator_nexus_oves.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-oves", OPTIO_LONGUS,
      offsetof(OptionesOvium, oves),
      "0", "2", "1", "N",
      "flocks of sheep; 2: many" }
};

OptionesPars
ambulator_nexus_oves_optiones (
    OptionesOvium* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Sheep";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
