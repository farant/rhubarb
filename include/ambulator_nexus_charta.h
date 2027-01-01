/* ambulator_nexus_charta.h - CHARTA INSULAE: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -mappa N       CHARTA INSULAE manu ducta post ludum pingitur dum
 *                persona ambulat (ambulator_charta.h): homini 1, cursui
 *                occulto 0 (ordinaria). M aut bulla "view" eam aperit.
 *                0 nulla, 1 charta tota in 3584 pixelis .. 4. In
 *                fine tempus fili ludi nuntiatur
 */
#ifndef AMBULATOR_NEXUS_CHARTA_H
#define AMBULATOR_NEXUS_CHARTA_H

/* <aedilis corpus="lib/ambulator_nexus_charta.c"/> */

#include "latina.h"
#include "charta_notitia.h"
#include "optiones_ludi.h"

structura Cursus;

nomen structura {
    s64 mappa;  /* gradus; -I: I homini, aliter 0 */
} OptionesChartae;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_charta_optiones (
    OptionesChartae* o);

/* quid in charta huius mundi notum sit; mundus alius: NIHIL */
ChartaMemoria*
ambulator_nexus_charta_memoria (
    structura Cursus* cursus);

#endif /* AMBULATOR_NEXUS_CHARTA_H */
