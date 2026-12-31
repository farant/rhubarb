/*
 * genitor_tholus_graniti.h - genitor "tholus_graniti": tholus nudus
 * graniti (granitum-spec.md 7.1)
 *
 * Ubi iuncturae rarae sunt, petra tota una manet et in CRUSTAS secundum
 * superficiem finditur (3.2). Crustae partes cadunt: CICATRICES sunt,
 * arcubus terminatae, quarum margo gradus est, et sub crusta manente
 * tectum. Crusta quaeque interior crassior est (3.2.3).
 *
 * ABSCISSA (7.1.9): latus unum ad planum erectum sectum, tholus
 * dimidius. GLACIES (7.1.8): latus unum clivus levis, alterum gradibus
 * evulsum.
 *
 * IN SOLO: genitor planum pedem facit; genitor_tholum_in_solo solum
 * verum accipit. Petra ex eo SURGIT (transitus lenis, non pila in clivo
 * iacens), et tabulae lapsae in clivo ipso iacent.
 *
 * Mensurae in PEDIBUS. Origo: medium pedis, humus y = 0; reticulum
 * infra humum apertum est. Tempus anni neglegitur.
 */

#ifndef GENITOR_THOLUS_GRANITI_H
#define GENITOR_THOLUS_GRANITI_H

/* <aedilis corpus="lib/genitor_tholus_graniti.c"/> */

#include "genitor.h"

/* altitudines soli supra pedem, UNITATES, in axibus genitoris ante
 * directionem: quadratum medio pedis, ordines secundum x, linea per z */
nomen structura {
    constans f32* altitudines;   /* latus * latus */
             s32  latus;
             f32  dimidium;      /* a medio ad marginem */
} TholiSolum;

constans Genitor*
genitor_tholus_graniti (vacuum);

/* idem in solo dato;  NIHIL: ut genitor ipse */
Statua*
genitor_tholum_in_solo (
    constans GenitorPetitio* petitio,
        constans TholiSolum* solum,
                    Piscina* piscina);

/* probationi: an omnis fractura tholi in solo ad pedem pateat (rima
 * clausa ut oculus appareret); @numerus: quot fracturae */
b32
genitor_tholi_fracturae_apertae (
    constans GenitorPetitio* petitio,
                       i32* numerus);

#endif /* GENITOR_THOLUS_GRANITI_H */
