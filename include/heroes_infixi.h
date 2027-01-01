/* heroes_infixi.h - plagulae heroes/NAME.stml in binario infixae
 *
 * Ludus plagulas in disco non habet. Corpus lib/heroes_infixi.c
 * GENERATUM est per tools/heroes_infigere.sh - numquam manu.
 * heros_plagula.h ex eis figuras facit.
 */
#ifndef HEROES_INFIXI_H
#define HEROES_INFIXI_H

/* <aedilis corpus="lib/heroes_infixi.c"/> */

#include "latina.h"

nomen structura {
    constans character* titulus;             /* "meerkat" */
    constans character* constans* versus;    /* NIHIL ultimus */
} HerosInfixus;

/* ultimus titulum NIHIL habet */
constans HerosInfixus*
heroes_infixi (vacuum);

#endif /* HEROES_INFIXI_H */
