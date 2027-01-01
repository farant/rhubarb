/* ambulator_nexus_conclavia.c - vide ambulator_nexus_conclavia.h */

#include "ambulator_nexus_conclavia.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-conclavia", OPTIO_LONGUS,
      offsetof(OptionesConclavium, conclavia),
      "0", "5", "1", "N",
      "open houses; 2 to 5 are tests" }
};

OptionesPars
ambulator_nexus_conclavia_optiones (
    OptionesConclavium* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Houses";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
