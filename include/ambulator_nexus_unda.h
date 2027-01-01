/* ambulator_nexus_unda.h - CIRCULI UNDAE: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -circuli N     CIRCULI UNDAE (circuli_undae.h): I (ordinarium); 0
 *                nulli; II persona in unda eos per se petit
 *                (pelliculae, probationes); III item, sine onere
 */
#ifndef AMBULATOR_NEXUS_UNDA_H
#define AMBULATOR_NEXUS_UNDA_H

/* <aedilis corpus="lib/ambulator_nexus_unda.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 circuli;
} OptionesUndae;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_unda_optiones (
    OptionesUndae* o);

#endif /* AMBULATOR_NEXUS_UNDA_H */
