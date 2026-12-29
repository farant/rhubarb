/* harena_merces_pictura.h - PICTURA MERCIUM: nummi, castra, comites
 *
 * Formae omnes ex codice semel struuntur; quoque quadro locantur.
 * Comites plagulam GLB pro forma ex codice accipere possunt
 * (harena_merces_comitem_vestire): facies mutatur, leges non. Item
 * mercator: circumspicit, accedentem salutat, vendito pilleum levat.
 *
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
#include "statua.h"
#include "statua_locatae.h"

nomen structura HarenaMercesPictura HarenaMercesPictura;

/* NIHIL si memoria deest */
HarenaMercesPictura*
harena_merces_pictura_creare (
    Piscina* piscina);

/* via plagulae formae, quae abesse potest: statuae/pet-....glb */
constans character*
harena_merces_comitis_via (
    AsseclaForma forma);

/* statua (frons +z) ad altitudinem comitis redacta et in imo posita;
 * et in tapete mercatoris. FALSUM, nihil mutato: statua sine corpore
 * aut memoria deest */
b32
harena_merces_comitem_vestire (
     HarenaMercesPictura* pictura,
                 Piscina* piscina,
            AsseclaForma  forma,
                  Statua* statua);

constans character*
harena_merces_mercatoris_via (vacuum);

/* idem mercatori; cyclis ("idle", "greet", "sale") deficientibus stat.
 * FALSUM: pristinus manet */
b32
harena_merces_mercatorem_vestire (
     HarenaMercesPictura* pictura,
                 Piscina* piscina,
                  Statua* statua);

vacuum
harena_merces_locare (
     HarenaMercesPictura* pictura,
   constans HarenaMerces* merces,
 constans HarenaHypogeum* h,
           StatuaLocatae* index,
                     f32  mundi);

#endif /* HARENA_MERCES_PICTURA_H */
