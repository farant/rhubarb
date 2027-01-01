/* ambulator_nexus_aliger.h - MACHINA VOLANS: ascensus et motus
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
 */
#ifndef AMBULATOR_NEXUS_ALIGER_H
#define AMBULATOR_NEXUS_ALIGER_H

/* <aedilis corpus="lib/ambulator_nexus_aliger.c"/> */

#include "latina.h"
#include "eventus.h"
#include "optiones_ludi.h"

structura Cursus;

nomen structura {
    s64 aliger;
} OptionesAligeri;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_aliger_optiones (
    OptionesAligeri* o);

/* persona libera est: machina volans vocari et ascendi potest */
b32
ambulator_nexus_aliger_licet (
    constans structura Cursus* cursus);

/* machina a tergo ad personam venit */
vacuum
ambulator_nexus_aliger_vocare (
    structura Cursus* cursus);

/* bulla agendi iuxta machinam ascendit (ostium propinquum praecedit);
 * vehens descendit. Redde: VERUM si bulla consumpta est */
b32
ambulator_nexus_aliger_agere (
    structura Cursus* cursus);

/* A iuxta machinam ascendit, B vehentem in solo dimittit (vehens B
 * numquam ferit). Bulla consumpta ambulatori non traditur donec
 * solvitur. Crux dextra machinam vocat */
i32
ambulator_nexus_aliger_bullas (
    structura Cursus* cursus,
       i32  bullae,
       i32  pressae);

/* G machinam volantem vocat; E ascendit et descendit. Redde: VERUM si
 * clavis consumpta */
b32
ambulator_nexus_aliger_clavem (
              structura Cursus* cursus,
    constans Eventus* e);

/* machina volans, post undam et ante mundum. Redde: pingendum */
b32
ambulator_nexus_aliger_curare (
    structura Cursus* cursus,
       s64  ms);

#endif /* AMBULATOR_NEXUS_ALIGER_H */
