/* ambulator_nexus_stelae.c - vide ambulator_nexus_stelae.h */

#include "ambulator_nexus_stelae.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-stelae", OPTIO_LONGUS,
      offsetof(OptionesStelarum, stelae),
      "0", "1", NIHIL, "0/1",
      "carved stones in the land" },
    { "-stelarum-manus", OPTIO_LONGUS,
      offsetof(OptionesStelarum, manus),
      "0", "1", "0", "0/1",
      "test: a hand that traces by itself" },
    { "-verba", OPTIO_TEXTUS,
      offsetof(OptionesStelarum, verba),
      NIHIL, NIHIL, NIHIL, "LIST",
      "words already found, or \"all\"" },
    { "-kana", OPTIO_TEXTUS,
      offsetof(OptionesStelarum, kana),
      NIHIL, NIHIL, NIHIL, "LIST",
      "letters already known, or \"all\"" }
};

OptionesPars
ambulator_nexus_stelae_optiones (
    OptionesStelarum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->stelae     = -I;
    pars.titulus  = "Carved stones and words";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}
