/* heros_vulpes.h - vulpes circumforanea, corpus et vestes
 *
 * USUS:
 *   Statua* s = heros_vulpes(piscina);
 *   heros_motus_addere(s, piscina);
 */
#ifndef HEROS_VULPES_H
#define HEROS_VULPES_H

/* <aedilis corpus="lib/heros_vulpes.c"/> */

#include "latina.h"
#include "heros_partes.h"
#include "piscina.h"
#include "statua.h"

/* Statua finita sine cyclis, frons +z, pedes in y 0, II alta cum
 * auribus; nodi ordine HeroisArticulus (heros.h). Redde: NIHIL si
 * memoria deest */
Statua*
heros_vulpes (
    Piscina* piscina);

/* partes eius, ab aliis quoque figuris sumendae */
constans HerosGenus*
heros_vulpis_genus (vacuum);

#endif /* HEROS_VULPES_H */
