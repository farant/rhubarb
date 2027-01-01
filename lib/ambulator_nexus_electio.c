/* ambulator_nexus_electio.c - vide ambulator_nexus_electio.h */

#include "ambulator_nexus_electio.h"
#include "personae_ludi.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-electio", OPTIO_LONGUS,
      offsetof(OptionesElectionis, electio),
      "0", "1", NIHIL, "0/1",
      "the character menu before the world" },
    { "-persona", OPTIO_TEXTUS,
      offsetof(OptionesElectionis, persona),
      NIHIL, NIHIL, NIHIL, "NAME",
      "the character to look like" },
    { "-figura", OPTIO_TEXTUS,
      offsetof(OptionesElectionis, figura),
      NIHIL, NIHIL, NIHIL, "FILE",
      "wear the character in heroes/NAME.stml; saved changes show at"
      " once" }
};

OptionesPars
ambulator_nexus_electio_optiones (
    OptionesElectionis* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->electio    = -I;
    pars.titulus  = "Start menu";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_electio_perficere (
    OptionesElectionis* o,
         OptionesCausa* causa)
{
    si (   o->persona && personam_ludi_invenire(o->persona)
        >= PERSONAE_LUDI)
    {
        sprintf(causa->textus, "-persona: no such character: %.80s",
            o->persona);
        redde FALSUM;
    }
    redde VERUM;
}
