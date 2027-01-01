/* ambulator_nexus_aliger.h - MACHINA VOLANS: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 */
#ifndef AMBULATOR_NEXUS_ALIGER_H
#define AMBULATOR_NEXUS_ALIGER_H

/* <aedilis corpus="lib/ambulator_nexus_aliger.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 aliger;
} OptionesAligeri;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_aliger_optiones (
    OptionesAligeri* o);

#endif /* AMBULATOR_NEXUS_ALIGER_H */
