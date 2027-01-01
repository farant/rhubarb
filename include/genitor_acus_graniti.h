/*
 * genitor_acus_graniti.h - genitor "acus_graniti": acus et pinnae
 * praeruptae (granitum-spec.md 7.3)
 *
 * Ubi iuncturae erectae densae sunt, gelu petram in COLUMNAS findit.
 * Columna quaeque ex partibus nidificatis constat: inferior latior et
 * humilior, summa tenuis, planis arduis acuta; ergo humeri et scalae in
 * latere manent. Altissimae in medio, minores circum eas; ad pedem
 * acervus fragmentorum.
 *
 * Mensurae in PEDIBUS. Origo: medium pedis, humus y = 0; reticulum
 * infra humum apertum est. Tempus anni neglegitur.
 */

#ifndef GENITOR_ACUS_GRANITI_H
#define GENITOR_ACUS_GRANITI_H

/* <aedilis corpus="lib/genitor_acus_graniti.c"/> */

#include "genitor.h"
#include "granitum_moles.h"

constans Genitor*
genitor_acus_graniti (vacuum);

/* idem in solo vero (granitum_moles.h), directione ZEPHYRUM: columnae
 * a solo suo metiuntur, fragmenta in clivo iacent */
Statua*
genitor_acus_in_solo (
    constans GenitorPetitio* petitio,
     constans GranitumSolum* solum,
                    Piscina* piscina);

#endif /* GENITOR_ACUS_GRANITI_H */
