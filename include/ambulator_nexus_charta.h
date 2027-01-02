/* ambulator_nexus_charta.h - CHARTA INSULAE et claves eius
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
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
#include "eventus.h"
#include "moderamen.h"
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

/* CHARTA: M aut bulla "view" eam aperit dum persona in terra est; dum
 * patet mundus stat */
b32
ambulator_nexus_charta_licet (
    constans structura Cursus* cursus);

/* via UNA: clavis, bulla, aut rota iussorum */
b32
ambulator_nexus_charta_aperire (
    structura Cursus* cursus);

/* Redde: VERUM si eventus chartae est */
b32
ambulator_nexus_charta_clavem (
              structura Cursus* cursus,
    constans Eventus* e);

b32
ambulator_nexus_charta_notitiam (
              structura Cursus* cursus,
    ModeramenNotitia* notitia);

/* charta spectatur, aut clausa adhuc evanescit */
vacuum
ambulator_nexus_charta_agere (
    structura Cursus* cursus,
       s64  ms);

/* post servatum apertum aut clausum: charta huius personae */
vacuum
ambulator_nexus_charta_reddere (
    structura Cursus* cursus);

#endif /* AMBULATOR_NEXUS_CHARTA_H */
