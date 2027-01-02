/*
 * genitor_strues_graniti.h - genitor "strues_graniti": strues molium
 * rotundarum, ut in Dartmoor (granitum-spec.md 7.2)
 *
 * Iuncturae petram in moles secant; aqua in iuncturis eas rodit, deinde
 * terra mollis abluta est: PILAE manent, fissuris apertis separatae,
 * quaeque ex crustis iacentibus, supra tenuioribus. ROTUNDITAS et
 * EROSIO formam eligunt (7.2.7): parva et magna castellum
 * angulatum; magna acervum saxorum rotundorum.
 *
 * Mensurae in PEDIBUS. Origo: medium pedis, humus y = 0; reticulum
 * infra humum apertum est. Tempus anni neglegitur.
 */

#ifndef GENITOR_STRUES_GRANITI_H
#define GENITOR_STRUES_GRANITI_H

/* <aedilis corpus="lib/genitor_strues_graniti.c"/> */

#include "genitor.h"
#include "granitum_moles.h"

constans Genitor*
genitor_strues_graniti (vacuum);

/* eadem in solo dato (granitum_moles.h; NIHIL: planum): saxa iacentia
 * in eo stant, pilae ex pede sepulto surgunt */
Statua*
genitor_struem_in_solo (
    constans GenitorPetitio* petitio,
     constans GranitumSolum* solum,
                    Piscina* piscina);

#endif /* GENITOR_STRUES_GRANITI_H */
