/* ambulator_nexus_persona.h - PEDES ET TUNICA PERSONAE: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -pedes N       PEDES IN CLIVO ET SCALIS (pedes.h): I (ordinarium; 0
 *                sub passu fixo) plantae et genua lusoris solo se
 *                aptant, sola pictura; 0 positura cycli nuda
 * -pannus N      TUNICA LAXA personae (pannus.h): I (ordinarium; 0 sub
 *                passu fixo) ima pars movetur et crura vitat; 0 rigida
 */
#ifndef AMBULATOR_NEXUS_PERSONA_H
#define AMBULATOR_NEXUS_PERSONA_H

/* <aedilis corpus="lib/ambulator_nexus_persona.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

structura Cursus;

nomen structura {
    s64 pedes;  /* 0 positura nuda; -I: I nisi passus fixus */
    s64 pannus;  /* 0 tunica rigida; -I: I nisi passus fixus */
} OptionesPersonae;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_persona_optiones (
    OptionesPersonae* o);

/* mundus stabit: iussa tenta solvuntur */
vacuum
ambulator_nexus_persona_sistere (
    structura Cursus* cursus);

/* crux deorsum aut rota: ornatus personae, si quem habet. Statim in
 * plagulam */
vacuum
ambulator_nexus_persona_ornatum_mutare (
    structura Cursus* cursus);

#endif /* AMBULATOR_NEXUS_PERSONA_H */
