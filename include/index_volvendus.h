/* index_volvendus.h - INDEX QUI VOLVITUR: index longior quam locus eius
 *
 * Linearum @omnes solum @visae simul videntur, a linea @prima. Quae
 * electa est semper videri debet: fenestra eam sequitur, nec plus quam
 * opus est movetur, nec infra finem quicquam vacat.
 *
 * PURUM: nihil pingit, nihil tenet. Linea schirmi k (summa: 0)
 * linea indicis prima + k est.
 *
 * USUS:
 *   prima = index_volvendus_sequi(prima, electa, visae, omnes);
 *   digito: prima = index_volvendus_trahere(ante, deorsum, spatium,
 *               visae, omnes);      (ante: prima cum digitus tetigit)
 *   si (index_volvendus_virgula(prima, visae, omnes, alta, &y, &h))
 *       virgula ad marginem pingatur
 */

#ifndef INDEX_VOLVENDUS_H
#define INDEX_VOLVENDUS_H

/* <aedilis corpus="lib/index_volvendus.c"/> */

#include "latina.h"

/* linea prima ita ut @electa videatur */
i32
index_volvendus_sequi (
    i32 prima,
    i32 electa,
    i32 visae,
    i32 omnes);

/* digitus a tactu @deorsum motus est (negativum: sursum), linea quaeque
 * @spatium alta: linea prima, si initio @ante erat. Index digitum
 * sequitur: qui sursum trahit, inferiora videt */
i32
index_volvendus_trahere (
    i32 ante,
    s32 deorsum,
    i32 spatium,
    i32 visae,
    i32 omnes);

/* ubi virgula in altitudine @alta sit. FALSUM: omnes lineae videntur,
 * virgula abest */
b32
index_volvendus_virgula (
     i32  prima,
     i32  visae,
     i32  omnes,
     i32  alta,
     i32* y,
     i32* altitudo);

#endif /* INDEX_VOLVENDUS_H */
