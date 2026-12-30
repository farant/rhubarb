/*
 * genitor_filix.h - filices silvae: "athyrium" et "polystichum"
 * (genitor.h). Duo genitores, machinatio et parametra communia.
 *
 * Filix ex radice una frondes in vasis formam emittit; quaeque frons
 * arcu cadit et pinnas binas fert, in media parte longissimas, ad
 * apicem breves.
 *
 * ATHYRIUM ("athyrium"; Athyrium angustum): genu altior, tenera,
 * viridis clara; solum udum et umbram amat. Autumno flavescit, hieme
 * fusca humi iacet.
 *
 * POLYSTICHUM ("polystichum"; Polystichum acrostichoides): humilis,
 * angusta, obscura, coriacea; in saxis et clivis crescit et HIEME
 * QUOQUE VIRET, tum humo appressa.
 *
 * Mensurae: unitates mundi (persona II alta); pes in origine.
 */

#ifndef GENITOR_FILIX_H
#define GENITOR_FILIX_H

/* <aedilis corpus="lib/genitor_filix.c"/> */

#include "genitor.h"

constans Genitor*
genitor_athyrium (vacuum);

constans Genitor*
genitor_polystichum (vacuum);

/* PHYLLITIS (Asplenium scolopendrium): frondes indivisae, linguae
 * similes; vallium umbrosarum, semper viridis */
constans Genitor*
genitor_phyllitis (vacuum);

#endif /* GENITOR_FILIX_H */
