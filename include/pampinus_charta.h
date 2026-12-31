/* pampinus_charta.h - pampinus atramento in chartam manu ductam
 *
 * Lineas pampini (pampinus.h) stilo et atramentis chartae
 * (charta_stilus.h) ducit: caules cavi inter duas lineas, folia lavata,
 * flores rubri, acini caerulei. Res quaeque locum suum prius vacuat,
 * ergo super fundum tinctum quoque alba manet.
 *
 * USUS:
 *   mores = pampinus_chartae_mores();
 *   pampinum_in_charta_ducere(charta, pampinus, &mores, x, y);
 */
#ifndef PAMPINUS_CHARTA_H
#define PAMPINUS_CHARTA_H

/* <aedilis corpus="lib/pampinus_charta.c"/> */

#include "latina.h"
#include "charta_stilus.h"
#include "pampinus.h"
#include "pampinus_ora.h"

nomen structura {
    f32 scala;               /* pixela per unitatem pampini: planta
                              * eadem, quantacumque charta */
    f32 stilus;              /* pixela, linea media; scala non mutat */
    f32 lavatio;             /* 0 .. 1: folia et caules tincti */
    f32 color;               /* 0 .. 1: flores rubri, acini caerulei */
} PampinusChartaMores;

PampinusChartaMores
pampinus_chartae_mores (vacuum);

/* (x, y): ubi origo pampini in charta iaceat, pixela. Fenestra quaevis
 * chartae eadem pixela dat ac charta tota; pampinus solum legitur,
 * nihil statici: ex pluribus filis simul licet */
vacuum
pampinum_in_charta_ducere (
                          Charta* c,
               constans Pampinus* p,
    constans PampinusChartaMores* mores,
                             f32  x,
                             f32  y);

/* limbus chartae totus (pampinus_oram_facere cum eisdem moribus):
 * vites et extra eas regulae duae */
vacuum
pampinus_oram_ducere (
                          Charta* c,
               constans Pampinus* p,
       constans PampinusOraMores* ora,
    constans PampinusChartaMores* mores);

#endif /* PAMPINUS_CHARTA_H */
