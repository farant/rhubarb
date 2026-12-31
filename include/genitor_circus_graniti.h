/*
 * genitor_circus_graniti.h - genitor "circus_graniti": sinus montis a
 * glacie excavatus, cum lacu parvo (granitum-spec.md 7.4.2)
 *
 * Glacies caput vallis excavat: MURUS arduus in arcum, crista ACUTA
 * supra eum, fundus infra labrum depressus. Ubi glacies liquefacta est,
 * aqua fundum ad LIMEN implet et per rimam liminis exit. Apertura ad +z
 * spectat.
 *
 * Mensurae in PEDIBUS; res haec exemplum parvum est, circi veri pluries
 * maiores sunt. Origo: medium sinus, humus y = 0; reticulum infra humum
 * apertum est. Tempus anni neglegitur.
 */

#ifndef GENITOR_CIRCUS_GRANITI_H
#define GENITOR_CIRCUS_GRANITI_H

/* <aedilis corpus="lib/genitor_circus_graniti.c"/> */

#include "genitor.h"

constans Genitor*
genitor_circus_graniti (vacuum);

/* ubi lacus stet: libra supra humum, et radius extra quem aqua nulla
 * est (0: siccus) */
vacuum
genitor_circus_graniti_lacum (
    constans GenitorPetitio* petitio,
                        f32* libra,
                        f32* radius);

#endif /* GENITOR_CIRCUS_GRANITI_H */
