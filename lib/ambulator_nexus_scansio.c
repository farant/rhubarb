/* ambulator_nexus_scansio.c - vide ambulator_nexus_scansio.h */

#include "ambulator_nexus_scansio.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-scansio", OPTIO_LONGUS,
      offsetof(OptionesScansionis, scansio),
      "0", "1", "0", "0/1",
      "climb houses and cliffs by hand" }
};

OptionesPars
ambulator_nexus_scansio_optiones (
    OptionesScansionis* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Climbing";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
