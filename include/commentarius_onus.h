/* commentarius_onus.h - ONUS MACHINAE in commentarium: quantum ludus
 * ipse et quantum programmata aliena machinam teneant
 *
 * Systema interrogatum plerumque brevi respondet, interdum autem (in
 * Windows, machina onerata) XVII ms tenet: ergo operarius interrogat
 * (opifices.h), non filum principale. Opus nihil commune tenet; exitum
 * dominus metit et commentario dat.
 *
 * USUS:
 *   CommentariusOnus onus;  (nihilo purgatum)
 *   quadro quoque: commentarius_onus_curare(&onus, c, opifices);
 */

/* <aedilis corpus="lib/commentarius_onus.c"/> */

#ifndef COMMENTARIUS_ONUS_H
#define COMMENTARIUS_ONUS_H

#include "latina.h"
#include "commentarius.h"
#include "opifices.h"

nomen structura {
    OpificisTessera tessera;
                i64 pulsus;         /* cum novissime petitum est */
                b32 nominatum;
} CommentariusOnus;

/* Quater per secundam petitur, numquam bina simul. @opifices NIHIL:
 * nihil petitur (onus ignotum manet) */
vacuum
commentarius_onus_curare (
    CommentariusOnus* onus,
        Commentarius* commentarius,
            Opifices* opifices);

#endif /* COMMENTARIUS_ONUS_H */
