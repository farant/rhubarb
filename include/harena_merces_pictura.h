/* harena_merces_pictura.h - PICTURA MERCIUM: nummi, castra, comites
 *
 * Formae omnes ex codice semel struuntur; quoque quadro locantur.
 * Vocans post solum ipsum locat (harena_hypogeum_locare).
 *
 * USUS:
 *   mp = harena_merces_pictura_creare(piscina);
 *   in locatore: harena_merces_locare(mp, &m, &h, index, mundi);
 */
#ifndef HARENA_MERCES_PICTURA_H
#define HARENA_MERCES_PICTURA_H

/* <aedilis corpus="lib/harena_merces_pictura.c"/> */

#include "latina.h"
#include "harena_hypogeum.h"
#include "harena_merces.h"
#include "piscina.h"
#include "statua_locatae.h"

nomen structura HarenaMercesPictura HarenaMercesPictura;

/* NIHIL si memoria deest */
HarenaMercesPictura*
harena_merces_pictura_creare (
    Piscina* piscina);

vacuum
harena_merces_locare (
     HarenaMercesPictura* pictura,
   constans HarenaMerces* merces,
 constans HarenaHypogeum* h,
           StatuaLocatae* index,
                     f32  mundi);

#endif /* HARENA_MERCES_PICTURA_H */
