/* harena_musica.h - QUOD CARMEN locus descensus velit
 *
 * Purus: descensum legit, titulum libri (carmina.stml) dat; sonus_musicus
 * mutationem ipse lenit.
 *
 * Sola hypogei: thema soli (cella, cisterna, caverna). Dum custos aulae
 * vigilat: carmen custodis (gigas lapideus, truces). Custode victo aut
 * iterum dormiente carmen soli redit, ubi intermissum est
 * (sonus_musicus.h INTERMISSUM).
 *
 * Bellum, sola a latere, carrus suum quodque habent. Vorago donec foramen
 * clauditur; circus a signo initii usque ad metam: ante et post silent.
 *
 * USUS:
 *   quoque gradu: harena_sonum_musicae(sonus, harena_musica_carmen(d),
 *       harena_musica_transitus(d));
 */
#ifndef HARENA_MUSICA_H
#define HARENA_MUSICA_H

/* <aedilis corpus="lib/harena_musica.c"/> */

#include "latina.h"
#include "gigantes.h"
#include "harena_descensus.h"

#define HARENA_MUSICAE_TRANSITUS          DCCC   /* ms */
#define HARENA_MUSICAE_TRANSITUS_VICTIS   MMDC   /* custos cadit,
                                                 * foramen clauditur, meta */

/* litterae staticae; NIHIL: silentium */
constans character*
harena_musica_carmen (
    constans HarenaDescensus* d);

/* quamdiu carmen prius evanescat, ms */
s64
harena_musica_transitus (
    constans HarenaDescensus* d);

/* aula custodis sola, sine hypogeo (harena -gigas, -truces): carmen
 * eius donec victus est, deinde NIHIL */
constans character*
harena_musica_aulae (
    constans Gigantes* gigantes,
                  b32  truces);

#endif /* HARENA_MUSICA_H */
