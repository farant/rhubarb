/* ambulator_nexus_servata.c - vide ambulator_nexus_servata.h */

#include "ambulator_nexus_servata.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-possessiones", OPTIO_TEXTUS,
      offsetof(OptionesServatorum, possessiones),
      NIHIL, NIHIL, NIHIL, "FILE",
      "the save to use" }
};

OptionesPars
ambulator_nexus_servata_optiones (
    OptionesServatorum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Saves";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
