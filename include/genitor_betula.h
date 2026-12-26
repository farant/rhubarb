/*
 * genitor_betula.h - betula: genitor arboris (genitor.h)
 *
 * Truncus tenuis albus (unus ad tres), paulum inclinatus et curvus,
 * cortice lenticellis obscuris notato; rami tenues obscuri sursum
 * exeunt et apicibus pendent; coma ex glebis foliorum per ramos
 * sparsis, aeria.
 *
 * TEMPORA: ver folia parva et clara; aestas plena et viridia;
 * autumnus flava, pars iam lapsa; hiems nuda. Truncus et rami per
 * annum IDEM sunt (fortuita structurae a tempore non pendent).
 *
 * Mensurae: unitates mundi (persona II alta); pes in origine.
 *
 * BETULA LUTEA (Betula alleghaniensis; genitor "betula_lutea"): idem
 * structor, species alia - cortex aeneus flavescens lamellis tenuibus
 * crispis, truncus validior, rami patentiores, coma lata et rotunda;
 * autumno flava clara. Claves parametrorum eaedem, fines alii.
 */

#ifndef GENITOR_BETULA_H
#define GENITOR_BETULA_H

/* <aedilis corpus="lib/genitor_betula.c"/> */

#include "genitor.h"

constans Genitor*
genitor_betula (vacuum);

constans Genitor*
genitor_betula_lutea (vacuum);

#endif /* GENITOR_BETULA_H */
