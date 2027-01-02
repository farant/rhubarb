/* ambulator_nexus_unda.h - UNDA TERRAE ET CIRCULI
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
 *
 * -circuli N     CIRCULI UNDAE (circuli_undae.h): I (ordinarium); 0
 *                nulli; II persona in unda eos per se petit
 *                (pelliculae, probationes); III item, sine onere
 */
#ifndef AMBULATOR_NEXUS_UNDA_H
#define AMBULATOR_NEXUS_UNDA_H

/* <aedilis corpus="lib/ambulator_nexus_unda.c"/> */

#include "latina.h"
#include "statua_pictura.h"
#include "eventus.h"
#include "optiones_ludi.h"

structura Cursus;

nomen structura {
    s64 circuli;
} OptionesUndae;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_unda_optiones (
    OptionesUndae* o);

/* unda terrae incipit aut finitur, ubi persona libera est */
vacuum
ambulator_nexus_unda_premere (
    structura Cursus* cursus);

/* R: unda terrae. Redde: VERUM si clavis consumpta */
b32
ambulator_nexus_unda_clavem (
              structura Cursus* cursus,
    constans Eventus* e);

/* unda terrae, post pugnam et ante mundum. Redde: pingendum */
b32
ambulator_nexus_unda_curare (
    structura Cursus* cursus,
       s64  ms);

/* si @origo persona est, @locata in clivum undae inclinatur aut in
 * sella machinae volantis ponitur */
vacuum
ambulator_nexus_unda_personam_inclinare (
          constans structura Cursus* cursus,
    constans StatuaLocata* origo,
             StatuaLocata* locata);

#endif /* AMBULATOR_NEXUS_UNDA_H */
