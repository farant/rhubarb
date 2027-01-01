/* ambulator_nexus_conclavia.h - DOMUS INTRANDAE: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 */
#ifndef AMBULATOR_NEXUS_CONCLAVIA_H
#define AMBULATOR_NEXUS_CONCLAVIA_H

/* <aedilis corpus="lib/ambulator_nexus_conclavia.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    /* I: domus intrantur. Probationes: II persona ipsa intrat et exit;
     * III omnes domus ordine; IV prima, et manet; V ordine inverso */
    s64 conclavia;
} OptionesConclavium;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_conclavia_optiones (
    OptionesConclavium* o);

#endif /* AMBULATOR_NEXUS_CONCLAVIA_H */
