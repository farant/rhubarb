/* ambulator_nexus_oppidum.c - vide ambulator_nexus_oppidum.h */

#include "ambulator_nexus_oppidum.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-oppidum", OPTIO_LONGUS,
      offsetof(OptionesOppidi, semen),
      "0", "9999", NIHIL, "SEED",
      "the town; 0: none" },
    { "-oppidi-sedes", OPTIO_LONGUS,
      offsetof(OptionesOppidi, sedes),
      "0", "1", NIHIL, "0/1",
      "on the river cliff of the new island" },
    { "-oppidi-directio", OPTIO_LONGUS,
      offsetof(OptionesOppidi, directio),
      "0", "15", "0", "N",
      "which way the town goes down" },
    { "-oppidi-lapides", OPTIO_LONGUS,
      offsetof(OptionesOppidi, lapides),
      "0", "200", "40", "N",
      "houses this near get real stones; 0: none" },
    { "-munia", OPTIO_LONGUS,
      offsetof(OptionesOppidi, munia),
      "0", "1", "1", "0/1",
      "places where people work" },
    { "-vicani", OPTIO_LONGUS,
      offsetof(OptionesOppidi, vicani),
      "0", "40", "20", "N",
      "how many villagers" },
    { "-fumaria", OPTIO_LONGUS,
      offsetof(OptionesOppidi, fumaria),
      "0", "1", "1", "0/1",
      "smoke from the chimneys" },
    { "-oculus-vici", OPTIO_LONGUS,
      offsetof(OptionesOppidi, oculus),
      "0", "1", "1", "0/1",
      "the camera keeps clear of walls" },
    { "-lumina-foris", OPTIO_LONGUS,
      offsetof(OptionesOppidi, lumina),
      "0", "3", NIHIL, "N",
      "outdoor lights at night" },
    { "-foculus", OPTIO_LONGUS,
      offsetof(OptionesOppidi, foculus),
      "0", "1", "0", "0/1",
      "a camp fire burns before the start" }
};

OptionesPars
ambulator_nexus_oppidum_optiones (
    OptionesOppidi* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen      = -I;
    o->sedes      = -I;
    o->lumina     = -I;
    pars.titulus  = "Town";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
