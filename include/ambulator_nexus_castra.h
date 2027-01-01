/* ambulator_nexus_castra.h - CASTRA MERCATORUM: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -castra N      CASTRA MERCATORUM in terra infinita: I (ordinarium;
 *                cum -passus 0) mercator vagus hic illic tentorium
 *                suum ponit - sub castello, ante os antri, in ripa
 *                lacus, in prato - et accedentem salutat. 0 nulla.
 *                Mercator Iaponice loquitur (linguae/iaponica):
 */
#ifndef AMBULATOR_NEXUS_CASTRA_H
#define AMBULATOR_NEXUS_CASTRA_H

/* <aedilis corpus="lib/ambulator_nexus_castra.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 castra;  /* -I: I nisi passus fixus */
} OptionesCastrorum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_castra_optiones (
    OptionesCastrorum* o);

#endif /* AMBULATOR_NEXUS_CASTRA_H */
