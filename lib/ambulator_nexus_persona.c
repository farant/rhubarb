/* ambulator_nexus_persona.c - vide ambulator_nexus_persona.h */

#include "ambulator_nexus_persona.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-pedes", OPTIO_LONGUS,
      offsetof(OptionesPersonae, pedes),
      "0", "1", NIHIL, "0/1",
      "feet follow the ground" },
    { "-pannus", OPTIO_LONGUS,
      offsetof(OptionesPersonae, pannus),
      "0", "1", NIHIL, "0/1",
      "loose cloth" }
};

OptionesPars
ambulator_nexus_persona_optiones (
    OptionesPersonae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->pedes      = -I;
    o->pannus     = -I;
    pars.titulus  = "Character";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
