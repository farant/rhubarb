/* ambulator_nexus_rota.h - ROTA IUSSUUM: iussa, claves, bullae
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
 *
 * Tab aut crux sinistra rotam (ambulator_rota.h) aperit: castra,
 * charta, hortus, machina volans, unda, tormentum, artes, ornatus,
 * mundi. Quod electum est circuitus ambulatoris ipse perficit
 * (tools/ambulator.c: _iussum_rotae_perficere)
 */
#ifndef AMBULATOR_NEXUS_ROTA_H
#define AMBULATOR_NEXUS_ROTA_H

/* <aedilis corpus="lib/ambulator_nexus_rota.c"/> */

#include "latina.h"
#include "eventus.h"
#include "moderamen.h"

structura Cursus;

nomen enumeratio {
    IUSSUM_CASTRA = ZEPHYRUM,
    IUSSUM_ALIGER,
    IUSSUM_TORMENTUM,
    IUSSUM_UNDA,
    IUSSUM_ARTES,
    IUSSUM_INDEX,
    IUSSUM_CHARTA,
    IUSSUM_HORTUS,
    IUSSUM_ORNATUS,
    IUSSUM_SCIDULAE
} IussumRotae;

/* cur hortus lapidum inventorum nunc adiri non possit; NIHIL: potest */
constans character*
ambulator_nexus_rota_horti_negatio (
    constans structura Cursus* cursus);

vacuum
ambulator_nexus_rota_aperire (
    structura Cursus* cursus,
       b32  per_moderamen);

/* rota aut castra tenent: omnia eis dantur; aliter Tab rotam aperit.
 * Redde: VERUM si clavis consumpta */
b32
ambulator_nexus_rota_clavem (
              structura Cursus* cursus,
    constans Eventus* e);

/* ut _notitiam_artium */
b32
ambulator_nexus_rota_notitiam (
              structura Cursus* cursus,
    ModeramenNotitia* notitia);

#endif /* AMBULATOR_NEXUS_ROTA_H */
