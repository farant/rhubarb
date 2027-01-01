/* ambulator_nexus_alites.c - vide ambulator_nexus_alites.h */

#include "ambulator_nexus_alites.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-aves", OPTIO_LONGUS,
      offsetof(OptionesAlitum, aves),
      "0", "1", NIHIL, "0/1",
      "small birds" },
    { "-corvi", OPTIO_LONGUS,
      offsetof(OptionesAlitum, corvi),
      "0", "1", NIHIL, "0/1",
      "crows above the cave mouths" },
    { "-lampyrides", OPTIO_LONGUS,
      offsetof(OptionesAlitum, lampyrides),
      "0", "2", NIHIL, "N",
      "fireflies; 2 is a test" }
};

OptionesPars
ambulator_nexus_alites_optiones (
    OptionesAlitum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->aves        = -I;
    o->corvi       = -I;
    o->lampyrides  = -I;
    pars.titulus   = "Birds and fireflies";
    pars.tabula    = OPTIONES;
    pars.numerus   = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes     = o;
    redde pars;
}
