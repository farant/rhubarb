/* vorago_campi.h - CAMPI VORAGINIS programmati infixi, ordine ludi.
 * Corpus lib/vorago_campi.c GENERATUM est ex plagulis
 * campi/vorago/<titulus>.stml per tools/vorago_campos_infigere.sh
 * (ordo ibi est) - numquam manu.
 *
 * USUS:
 *   vorago_campus_legere(vorago_campi_textus(k), &campus, piscina);
 */

#ifndef VORAGO_CAMPI_H
#define VORAGO_CAMPI_H

/* <aedilis corpus="lib/vorago_campi.c"/> */

#include "latina.h"
#include "chorda.h"

i32
vorago_campi_numerus (vacuum);

/* "pratum" ...; NIHIL si extra seriem */
constans character*
vorago_campi_titulus (
    i32 k);

/* textus plagulae: legatur, numquam mutetur; vacuus si extra seriem */
chorda
vorago_campi_textus (
    i32 k);

/* vorago_campi_numerus() si titulus ignotus */
i32
vorago_campi_quaerere (
    constans character* titulus);

#endif /* VORAGO_CAMPI_H */
