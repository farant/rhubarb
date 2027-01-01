/* ambulator_nexus_pugna.c - vide ambulator_nexus_pugna.h */

#include "ambulator_nexus_pugna.h"
#include "ambulator_cursus.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-pugna", OPTIO_LONGUS,
      offsetof(OptionesPugnae, pugna),
      "0", "1", NIHIL, "0/1",
      "slimes and fighting" }
};

OptionesPars
ambulator_nexus_pugna_optiones (
    OptionesPugnae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->pugna      = -I;
    pars.titulus  = "Fighting";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

vacuum
ambulator_nexus_pugna_telum_solvere (
    Cursus* cursus)
{
    cursus->iactus_bulla     = FALSUM;
    cursus->iactus_clavis    = FALSUM;
    cursus->adductus_bulla   = FALSUM;
    cursus->adductus_clavis  = FALSUM;
}
