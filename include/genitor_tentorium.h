/*
 * genitor_tentorium.h - genitor "tentorium": tabernacula ex panno
 *
 * Tentorium UNUM ex parametris et semine: figura (cantherius, conus,
 * papilio, taberna mercatoris, arcus), pannus duorum colorum cum
 * fasciis, limbus pinnatus, plicae, panniculi assuti, funes et
 * paxilli, vexillum, lucerna. Os tentorii ad +z spectat; medium in
 * origine, humus y = 0.
 *
 * Pannus superficies est quae inter pertica SEDET (flexus): nihil ex
 * capsis. Intus color obscurior.
 *
 * Bita eadem in omni machina: sola + - * / et sqrt, et mathematica.h
 * pro sinu. Tempus anni nihil mutat (nivem pictor addit).
 *
 * USUS:
 *   GenitorPetitio p;
 *   genitor_tentorium_variare(semen, -I, &p);       quodlibet
 *   genitor_tentorium_variare(semen, GENITOR_TENTORIUM_PAPILIO, &p);
 *   statua = genitor_gignere(genitor_tentorium(), &p, piscina);
 */

#ifndef GENITOR_TENTORIUM_H
#define GENITOR_TENTORIUM_H

/* <aedilis corpus="lib/genitor_tentorium.c"/> */

#include "genitor.h"

/* valores parametri "forma" */
nomen enumeratio {
    GENITOR_TENTORIUM_CANTHERIUS = ZEPHYRUM,  /* tectum bipartitum */
    GENITOR_TENTORIUM_CONUS,       /* perticae in apice iunctae */
    GENITOR_TENTORIUM_PAPILIO,     /* parietes et tectum acutum */
    GENITOR_TENTORIUM_TABERNA,     /* velum super mensam, frons aperta */
    GENITOR_TENTORIUM_ARCUS,       /* pannus super arcus, ut in plaustro */
    GENITOR_TENTORIUM_FORMAE
} GenitorTentoriumForma;

constans Genitor*
genitor_tentorium (vacuum);

/*
 * genitor_tentorium_variare - petitionem variam sed decoram implere:
 * mensurae, colores, ornamenta ex semine, intra fines qui figurae
 * conveniunt (non omnis valor parametri cum omni alio pulcher est)
 *
 * @forma: GenitorTentoriumForma, aut -I: semen eligit
 *
 * Vocans postea parametra singula mutare potest (funes in solo
 * lapideo tollere). Redde: FALSUM si petitio NIHIL aut forma ignota
 */
b32
genitor_tentorium_variare (
               i32  semen,
               s32  forma,
    GenitorPetitio* petitio);

#endif /* GENITOR_TENTORIUM_H */
