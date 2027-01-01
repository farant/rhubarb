/* heros_salamandra.h - salamandra fabra: pala, rutabulum, perspicilla
 *
 * Cutis nigra maculas habet quae LUCENT (incola_fabrica_lucere). Cauda
 * tribus articulis in humum descendit et sursum flectitur. Favilla,
 * bestiola ignea, in umero sinistro sedet; flamma eius articulus est,
 * quem heros_motus dilatat.
 *
 * USUS:
 *   Statua* s = heros_salamandra(piscina);
 *   heros_motus_vestiti_addere(s, HEROIS_SALAMANDRAE_VESTIS, piscina);
 */
#ifndef HEROS_SALAMANDRA_H
#define HEROS_SALAMANDRA_H

/* <aedilis corpus="lib/heros_salamandra.c"/> */

#include "latina.h"
#include "heros_partes.h"
#include "piscina.h"
#include "statua.h"

/* dimidia latitudo praecinctorii ad manus demissas */
#define HEROIS_SALAMANDRAE_VESTIS  0.58f

/* Ut heros_vulpes. Perspicilla demi possunt: oculi subsunt. Redde:
 * NIHIL si memoria deest */
Statua*
heros_salamandra (
    Piscina* piscina);

/* partes eius, ab aliis quoque figuris sumendae */
constans HerosGenus*
heros_salamandrae_genus (vacuum);

#endif /* HEROS_SALAMANDRA_H */
