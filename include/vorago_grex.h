/* vorago_grex.h - GREX: animalia campi quae suo motore ambulant
 *
 * Ovis corpus mundi est (corpora.h) ab initio: tangit et tangitur. Dum
 * stat, grex ei velocitatem dat et rectam tenet: pascitur, ambulat, a
 * foramine fugit, lentius quam foramen it. Solo sub ea sublato, aut si
 * eversa est, dimittitur et ut cetera corpora volvitur. Quae sine casu
 * iacet, saltu surgit.
 *
 * CERTITUDO: eadem voluntates, idem grex, in omni machina; sors una,
 * sine <math.h>, in statu servatur.
 *
 * Res ambulat si forma eius 'altera' statuam habet (caput demissum):
 * vorago_formae.h.
 */

#ifndef VORAGO_GREX_H
#define VORAGO_GREX_H

/* <aedilis corpus="lib/vorago_grex.c"/> */

#include "latina.h"
#include "corpora.h"
#include "fauces.h"
#include "sors.h"
#include "vorago_campus.h"

#define VORAGO_OVES_MAXIMAE  XLVIII

nomen enumeratio {
    VORAGO_OVIS_PASCITUR = ZEPHYRUM,
    VORAGO_OVIS_AMBULAT,
    VORAGO_OVIS_FUGIT,
    VORAGO_OVIS_VOLVITUR,        /* corpus solum: cadit, iacet */
    VORAGO_OVIS_SURGIT
} VoragoOvisModus;

nomen structura {
    i32 res;
    i32 modus;        /* VoragoOvisModus */
    i32 morae;        /* gradus usque ad consilium novum */
    i32 haeret;       /* gradus quibus frustra ambulavit */
    f32 x;            /* quo eat, longitudo I */
    f32 z;
    f32 via;          /* metra ambulata: passus in pictura */
} VoragoOvis;

nomen structura {
    VoragoOvis oves[VORAGO_OVES_MAXIMAE];
           i32 numerus;
          Sors sors;
} VoragoGrex;

/* ab initio; @campus oves suas dat (plures quam capit immobiles
 * manent) */
vacuum
vorago_grex_incipere (
               VoragoGrex* grex,
    constans VoragoCampus* campus);

/* ante gradum mundi. @corpora, @cibi: tabulae ludi, ordine rerum */
vacuum
vorago_grex_gradi (
                     VoragoGrex* grex,
          constans VoragoCampus* campus,
                  CorporaMundus* mundus,
      constans CorporaManubrium* corpora,
           constans FaucesCibus* cibi,
                constans Fauces* fauces,
                            f32  dt);

/* NIHIL si res non ambulat */
constans VoragoOvis*
vorago_grex_ovis (
    constans VoragoGrex* grex,
                    i32  res);

#endif /* VORAGO_GREX_H */
