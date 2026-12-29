/* antrum_statua.h - OS ANTRI: porta lapidea in rupe, post quam tenebrae
 *
 * Postes et superliminare ex lapidibus rudibus, faces duae, saxa magna
 * a lateribus et supra quae portam cum rupe iungunt, limen humile.
 * Intus nihil est: planum nigrum post limen, ne terra per portam
 * videatur.
 *
 * Origo limen medium est, y = 0 humus, foras +z. Imum satis infra
 * humum descendit ut clivus parvus non pateat.
 *
 * USUS:
 *   AntrumStatuae s;
 *   antrum_statuas_struere(&s, piscina, varietas);
 *   locatio = antrum_locatio(&os);
 */
#ifndef ANTRUM_STATUA_H
#define ANTRUM_STATUA_H

/* <aedilis corpus="lib/antrum_statua.c"/> */

#include "latina.h"
#include "antrum.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"

nomen structura {
    Statua* pictura;
    Statua* gressus;      /* capsae simplices quae gressum sistunt */
} AntrumStatuae;

/* @varietas: semen; eadem, porta eadem. FALSUM: memoria deest */
b32
antrum_statuas_struere (
    AntrumStatuae* s,
          Piscina* piscina,
              i32  varietas);

/* statua ad os datum */
StereometriaMatrix
antrum_locatio (
    constans Antrum* os);

#endif /* ANTRUM_STATUA_H */
