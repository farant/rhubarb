/* heros_suricata.h - suricata: tunica virgata, collare nauticum cum
 * cucullo, sibilus, bracae latissimae
 *
 * Partes solae (heros_partes.h); figura ipsa ex heroes/meerkat.stml
 * fit. Cauda tenuis per bracas a tergo exit et ad solum pendet.
 *
 * USUS:
 *   heros_partem_invenire("suricata.bracae", XV, &genus);
 */
#ifndef HEROS_SURICATA_H
#define HEROS_SURICATA_H

/* <aedilis corpus="lib/heros_suricata.c"/> */

#include "latina.h"
#include "heros_partes.h"

/* dimidia latitudo bracarum ad manus demissas */
#define HEROIS_SURICATAE_VESTIS  0.62f

constans HerosGenus*
heros_suricatae_genus (vacuum);

#endif /* HEROS_SURICATA_H */
