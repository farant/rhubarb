/* heros_draco.h - draco magus: collum longum, petasus latus, vitra
 * colorata, toga stellata, iaccus bracis caeruleis ex umeris pendens,
 * baculum nodosum cum lanterna, cauda anulata
 *
 * Partes solae (heros_partes.h); figura ipsa ex
 * Partes solae (heros_partes.h); figura ipsa ex
 * heroes/dragon_wizard.stml fit. "vestis" (iaccus) et
 * "manicae_latae" demi possunt: toga sub eis sine manicis est, bracchia
 * nuda et squamosa.
 * USUS:
 *   heros_partem_invenire("draco.vestis", XII, &genus);
 */
#ifndef HEROS_DRACO_H
#define HEROS_DRACO_H

/* <aedilis corpus="lib/heros_draco.c"/> */

#include "latina.h"
#include "heros_partes.h"

/* dimidia latitudo iacci ad manus demissas */
#define HEROIS_DRACONIS_VESTIS  0.36f

constans HerosGenus*
heros_draconis_genus (vacuum);

#endif /* HEROS_DRACO_H */
