/* ambulator_nexus_scansio.h - SCANSIO: manus in muro
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
 */
#ifndef AMBULATOR_NEXUS_SCANSIO_H
#define AMBULATOR_NEXUS_SCANSIO_H

/* <aedilis corpus="lib/ambulator_nexus_scansio.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

structura Cursus;

nomen structura {
    s64 scansio;
} OptionesScansionis;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_scansio_optiones (
    OptionesScansionis* o);

/* manus in muro, post machinam et ante mundum. Redde: pingendum */
b32
ambulator_nexus_scansio_curare (
    structura Cursus* cursus,
       s64  ms);

#endif /* AMBULATOR_NEXUS_SCANSIO_H */
