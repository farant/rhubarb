/* ambulator_nexus_scansio.h - SCANSIO: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 */
#ifndef AMBULATOR_NEXUS_SCANSIO_H
#define AMBULATOR_NEXUS_SCANSIO_H

/* <aedilis corpus="lib/ambulator_nexus_scansio.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 scansio;
} OptionesScansionis;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_scansio_optiones (
    OptionesScansionis* o);

#endif /* AMBULATOR_NEXUS_SCANSIO_H */
