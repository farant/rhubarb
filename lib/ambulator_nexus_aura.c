/* ambulator_nexus_aura.c - vide ambulator_nexus_aura.h */

#include "ambulator_nexus_aura.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-aura", OPTIO_LONGUS,
      offsetof(OptionesAurae, aura),
      "0", "4", NIHIL, "N",
      "clear, clouds, rain, storm, snow" },
    { "-nubes", OPTIO_LONGUS,
      offsetof(OptionesAurae, nubes),
      "0", "100", NIHIL, "N",
      "how much of the sky is cloud" },
    { "-nix", OPTIO_LONGUS,
      offsetof(OptionesAurae, nix),
      "0", "100", NIHIL, "N",
      "snow on the ground" },
    { "-ventus", OPTIO_LONGUS,
      offsetof(OptionesAurae, ventus),
      "0", "100", "16", "N",
      "wind" },
    { "-cadentia", OPTIO_LONGUS,
      offsetof(OptionesAurae, cadentia),
      "0", "1", "1", "0/1",
      "falling snow and leaves" },
    { "-pulvis", OPTIO_LONGUS,
      offsetof(OptionesAurae, pulvis),
      "0", "1", "1", "0/1",
      "dust under the feet" }
};

OptionesPars
ambulator_nexus_aura_optiones (
    OptionesAurae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->aura       = -I;
    o->nubes      = -I;
    o->nix        = -I;
    pars.titulus  = "Weather";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
