/* heros_fungus.h - fungus viator, corpus et vestes
 *
 * USUS:
 *   Statua* s = heros_fungus(piscina);
 *   heros_motus_vestiti_addere(s, HEROIS_FUNGI_VESTIS, piscina);
 */
#ifndef HEROS_FUNGUS_H
#define HEROS_FUNGUS_H

/* <aedilis corpus="lib/heros_fungus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"

/* dimidia latitudo tunicae ad coxas, manui addita */
#define HEROIS_FUNGI_VESTIS  0.80f

/* Ut heros_vulpes. Pileus latus articulum HEROIS_PILLEUS tenet, pera
 * HEROIS_PERA. Redde: NIHIL si memoria deest */
Statua*
heros_fungus (
    Piscina* piscina);

#endif /* HEROS_FUNGUS_H */
