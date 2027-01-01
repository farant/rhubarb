/* ambulator_nexus_oves.h - OVES: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 */
#ifndef AMBULATOR_NEXUS_OVES_H
#define AMBULATOR_NEXUS_OVES_H

/* <aedilis corpus="lib/ambulator_nexus_oves.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 oves;  /* I greges ordinarii, II densi (mensura) */
} OptionesOvium;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_oves_optiones (
    OptionesOvium* o);

#endif /* AMBULATOR_NEXUS_OVES_H */
