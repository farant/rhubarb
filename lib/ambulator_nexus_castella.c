/* ambulator_nexus_castella.c - vide ambulator_nexus_castella.h */

#include "ambulator_nexus_castella.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-castella", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, castella),
      "0", "1", "1", "0/1",
      "castles in the endless land" },
    { "-ad-castellum", OPTIO_VEXILLUM,
      offsetof(OptionesCastellorum, ad_castellum),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "start beside the nearest castle" },
    { "-castellum", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, semen),
      "0", "2000000000", NIHIL, "SEED",
      "one castle near the start" },
    { "-castelli-genus", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, genus),
      "0", "4", NIHIL, "N",
      "ring, headland, cliff, shore, lookout" },
    { "-castelli-aetas", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, aetas),
      "0", "16", "10", "N",
      "from new to fallen" },
    { "-castelli-lapis", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, lapis),
      "0", "2", "0", "N",
      "granite, sandstone, limestone" },
    { "-castelli-textura", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, textura),
      "0", "1", "1", "0/1",
      "textured walls" },
    { "-castelli-distantia", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, distantia),
      "0", "2000", NIHIL, "N",
      "how far from the start the castle stands" }
};

OptionesPars
ambulator_nexus_castella_optiones (
    OptionesCastellorum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen      = -I;
    o->genus      = -I;
    o->distantia  = -I;
    pars.titulus  = "Castles";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_castella_perficere (
    OptionesCastellorum* o)
{
    si (o->ad_castellum)
    {
        o->castella = I;
    }
    redde VERUM;
}
