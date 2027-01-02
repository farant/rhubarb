/* ambulator_nexus_alites.h - AVES, CORVI, LAMPYRIDES: volantia
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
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
#include "statua_pictrix.h"
#include "optiones_ludi.h"

structura Cursus;

nomen structura {
    s64 aves;  /* -I: I nisi passus fixus */
    s64 corvi;  /* -I: I nisi passus fixus */
    s64 lampyrides;  /* II in concentu; -I: I nisi passus fixus */
} OptionesAlitum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_alites_optiones (
    OptionesAlitum* o);

/* corvi ab initio etiam longe adsint: cellae omnes statim */
vacuum
ambulator_nexus_alites_corvos_parare (
    structura Cursus* cursus,
       f32  x,
       f32  z);

/* lampyrides vesperis aestivi: punctis lucentibus lux additur */
vacuum
ambulator_nexus_alites_in_lucem (
                   structura Cursus* cursus,
    constans StatuaOculus* oculus,
         StatuaPictrixLux* lux);

/* corvi supra ora volant; persona proxima sedentes fugat */
b32
ambulator_nexus_alites_corvos_curare (
    structura Cursus* cursus,
       s64  ms);

/* aves parvae circa personam */
b32
ambulator_nexus_alites_aves_curare (
    structura Cursus* cursus,
       s64  ms);

#endif /* AMBULATOR_NEXUS_ALITES_H */
