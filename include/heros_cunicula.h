/* heros_cunicula.h - cunicula sarcinatrix, corpus et vestes
 *
 * Stola ex plagis quattuor fit, quae in suturis se tangunt: stola_ant
 * (-45..45 gradus), lacinia_sin (45..135), stola_post (135..225),
 * lacinia_dex (225..315). Ordines aequales, summus et imus pleni:
 * pannus eas consuit.
 *
 * USUS:
 *   Statua* s = heros_cunicula(piscina);
 *   heros_motus_vestiti_addere(s, HEROIS_CUNICULAE_VESTIS, piscina);
 */
#ifndef HEROS_CUNICULA_H
#define HEROS_CUNICULA_H

/* <aedilis corpus="lib/heros_cunicula.c"/> */

#include "latina.h"
#include "heros_partes.h"
#include "piscina.h"
#include "statua.h"

/* dimidia latitudo stolae ad manus demissas, manui addita */
#define HEROIS_CUNICULAE_VESTIS  0.74f

/* Ut heros_vulpes. Taenia capitis HEROIS_PILLEUM tenet, cuspides eius
 * HEROIS_PETASI_APICEM, cauda taeniae mensoriae HEROIS_FOCALE. Redde:
 * NIHIL si memoria deest */
Statua*
heros_cunicula (
    Piscina* piscina);

/* partes eius, ab aliis quoque figuris sumendae */
constans HerosGenus*
heros_cuniculae_genus (vacuum);

#endif /* HEROS_CUNICULA_H */
