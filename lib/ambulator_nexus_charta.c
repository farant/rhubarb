/* ambulator_nexus_charta.c - vide ambulator_nexus_charta.h */

#include "ambulator_nexus_charta.h"
#include "ambulator_cursus.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-mappa", OPTIO_LONGUS,
      offsetof(OptionesChartae, mappa),
      "0", "4", NIHIL, "N",
      "the map and how fine it is; 0: none" }
};

OptionesPars
ambulator_nexus_charta_optiones (
    OptionesChartae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->mappa      = -I;
    pars.titulus  = "Map";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

ChartaMemoria*
ambulator_nexus_charta_memoria (
    Cursus* cursus)
{
    redde cursus->mundus_communis == AMBULATOR_MUNDUS_NOVUS
        ? &cursus->possessiones.charta_insulae
        : cursus->mundus_communis == AMBULATOR_MUNDUS_VETUS
        ? &cursus->possessiones.charta : NIHIL;
}
