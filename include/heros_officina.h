#ifndef HEROS_OFFICINA_H
#define HEROS_OFFICINA_H

/* <aedilis corpus="lib/heros_officina.c"/> */
#include "latina.h"
#include "chorda.h"
#include "piscina.h"


/* ==================================================
 * HEROS OFFICINA - animal dum ludus currit mutatur
 *
 * Plagula figurae (heros_descriptio.h) una cum iis ex quibus descendit
 * quater in secunda legitur. Mutata denuo struitur; fracta causam suam
 * dicit et figura prior manet: ludus numquam sine lusore est.
 *
 *   o = heros_officina_creare("heroes/salamander.stml", piscina);
 *   quoque quadro:
 *     si (heros_officina_curare(o, ms)) { figuram denuo pone; }
 *   figura: heros_officina_octeti(o)
 * ================================================== */

nomen structura HerosOfficina HerosOfficina;

/* Statim struit. @via: "heroes/NOMEN.stml".
 * Redde: NIHIL si memoria aut via deficit; plagula fracta officinam
 * non tollit (heros_officina_monitum) */
HerosOfficina*
heros_officina_creare (
    constans character* via,
               Piscina* piscina);

vacuum
heros_officina_destruere (
    HerosOfficina* o);

/* @ms: horologium quodvis crescens.
 * Redde: VERUM si figura nova parata est */
b32
heros_officina_curare (
    HerosOfficina* o,
              i64  ms);

/* plagula statuae (GLB) novissima quae structa est; vacua: nulla
 * adhuc. Valet usque ad curationem proximam quae VERUM reddit */
chorda
heros_officina_octeti (
    constans HerosOfficina* o);

/* "heroes/x.stml:12: there is no part ..."; NIHIL: plagula sana */
constans character*
heros_officina_monitum (
    constans HerosOfficina* o);

/* quod homini dicendum est, SEMEL: causa novissima aut "reloaded";
 * NIHIL: nihil novi */
constans character*
heros_officina_nuntium_sumere (
    HerosOfficina* o);

#endif /* HEROS_OFFICINA_H */
