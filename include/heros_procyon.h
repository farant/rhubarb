/* heros_procyon.h - procyon magus, corpus et vestes
 *
 * USUS:
 *   Statua* s = heros_procyon(piscina);
 *   heros_motus_vestiti_addere(s, HEROIS_PROCYONIS_VESTIS, piscina);
 */
#ifndef HEROS_PROCYON_H
#define HEROS_PROCYON_H

/* <aedilis corpus="lib/heros_procyon.c"/> */

#include "latina.h"
#include "heros_partes.h"
#include "piscina.h"
#include "statua.h"

/* dimidia latitudo laenae ad coxas, manui addita */
#define HEROIS_PROCYONIS_VESTIS  0.70f

/* Ut heros_vulpes. Virga magica articulum HEROIS_BACULUM tenet, stella
 * eius HEROIS_SCINTILLA, perspicilla HEROIS_PERSPICILLA. Redde: NIHIL si
 * memoria deest */
Statua*
heros_procyon (
    Piscina* piscina);

/* partes eius, ab aliis quoque figuris sumendae */
constans HerosGenus*
heros_procyonis_genus (vacuum);

#endif /* HEROS_PROCYON_H */
