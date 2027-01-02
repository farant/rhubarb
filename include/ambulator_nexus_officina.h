/* ambulator_nexus_officina.h - OFFICINA GENITORUM: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 */
#ifndef AMBULATOR_NEXUS_OFFICINA_H
#define AMBULATOR_NEXUS_OFFICINA_H

/* <aedilis corpus="lib/ambulator_nexus_officina.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    constans character* genitor;  /* NIHIL: nulla */
    constans character* mundus;  /* NIHIL ordinarius */
                   s64  tempus;
                   s64  semen;
                   b32  resumere;  /* statum tabellae ultimum */
} OptionesOfficinae;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_officina_optiones (
    OptionesOfficinae* o);

#endif /* AMBULATOR_NEXUS_OFFICINA_H */
