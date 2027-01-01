/* ambulator_nexus_alites.h - AVES, CORVI, LAMPYRIDES: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -aves N        AVES PARVAE: I (ordinarium; cum -passus 0) turdi et
 *                cardueles in prato, garruli, cardinales, pari in
 *                arboribus, lari ad mare, picus in truncis.
 *                Mores: aves.*. 0 nulli.
 * -corvi N       CORVI SUPRA ORA ANTRORUM: I (ordinarium ubi -antra;
 *                cum -passus 0) supra quodque os grex gyrat et e
 *                longinquo viam ad hypogeum monstrat; pauci in porta
 *                sedent, nocte omnes. Mores: corvi.*. 0 nulli.
 * -lampyrides N  LAMPYRIDES (lampyrides.h) vesperis veris exeuntis et
 *                aestatis super prata, ripas, margines silvarum: I
 *                (ordinarium; cum -passus 0) adsunt; 0 nullae;
 *                II probatio: prata semper in concentu micant
 */
#ifndef AMBULATOR_NEXUS_ALITES_H
#define AMBULATOR_NEXUS_ALITES_H

/* <aedilis corpus="lib/ambulator_nexus_alites.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 aves;  /* -I: I nisi passus fixus */
    s64 corvi;  /* -I: I nisi passus fixus */
    s64 lampyrides;  /* II in concentu; -I: I nisi passus fixus */
} OptionesAlitum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_alites_optiones (
    OptionesAlitum* o);

#endif /* AMBULATOR_NEXUS_ALITES_H */
