/* ambulator_nexus_sonus.h - SONUS: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -soni V        plagulae soni ex V SOLA
 */
#ifndef AMBULATOR_NEXUS_SONUS_H
#define AMBULATOR_NEXUS_SONUS_H

/* <aedilis corpus="lib/ambulator_nexus_sonus.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
                   s64  sonus;  /* centesimae, 0 tacet */
    constans character* via;  /* NIHIL: bibliotheca */
} OptionesSoni;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_sonus_optiones (
    OptionesSoni* o);

#endif /* AMBULATOR_NEXUS_SONUS_H */
