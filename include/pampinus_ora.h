/* pampinus_ora.h - pampinus limbi: vites inter quadrum exterius et
 * interius chartae quadratae
 *
 * Coordinatae chartae TOTIUS sunt: ora semel fit, deinde in quamque
 * tesseram chartae ducitur (pampinus_charta.h; charta_fenestram_ponere)
 * sine sutura.
 */
#ifndef PAMPINUS_ORA_H
#define PAMPINUS_ORA_H

/* <aedilis corpus="lib/pampinus_ora.c"/> */

#include "latina.h"
#include "areolae.h"
#include "pampinus.h"
#include "piscina.h"

nomen structura {
    i64 semen;
    f64 latus;               /* chartae */
    f64 extra;               /* a margine chartae ad vites ... */
    f64 intra;               /* ... et ad finem earum */
    f64 areola;              /* latus medium areolae: densitas */
    f64 graves;              /* 0 .. 1: pars areolarum cum flore */
} PampinusOraMores;

/* densitas et flores quos charta insulae habet, ad latitudinem limbi */
PampinusOraMores
pampinus_orae_mores (
    i64 semen,
    f64 latus,
    f64 extra,
    f64 intra);

/* Mensurae limbi chartae insulae ad gradum I: charta 3584, quadrum
 * chartae ipsius a 322. Gradus maiores: ora EADEM, scala maior */
#define PAMPINUS_ORA_LATUS   3584.0
#define PAMPINUS_ORA_EXTRA     48.0
#define PAMPINUS_ORA_INTRA    298.0

/* NIHIL: limbus nullus (extra >= intra, intra ultra medium) aut memoria
 * deest. @rete NIHIL licet */
Pampinus*
pampinus_oram_facere (
                      Piscina*  piscina,
    constans PampinusOraMores*  mores,
                      Areolae** rete);

#endif /* PAMPINUS_ORA_H */
