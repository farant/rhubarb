/* aves_voces.h - VOCES turdi et garruli, ex numeris factae
 *
 * TURDI CANTUS: syllabae liquidae sursum deorsum flexae, cum moris
 * brevibus. METUS: "tut" acutum, ter. GARRULI CLAMOR: "jay" asper,
 * harmonicis plenus, deorsum labens, bis. CAMPANA: duae notae clarae.
 *
 * Exempla f32 ad SONUS_FREQUENTIA, unius canalis, intra [-1, 1]. Eadem
 * varietas semper eadem.
 */
#ifndef AVES_VOCES_H
#define AVES_VOCES_H

/* <aedilis corpus="lib/aves_voces.c"/> */

#include "latina.h"
#include "aves.h"

#define AVIUM_VARIETATES  IV

/* quot exempla vox teneat */
i32
aves_vocis_longitudo (
    AvisVoxGenus genus,
             i32 varietas);

/* Redde: exempla scripta (@capacitas non exceditur) */
i32
aves_vocem_reddere (
    AvisVoxGenus  genus,
             i32  varietas,
             f32* exempla,
             i32  capacitas);

#endif /* AVES_VOCES_H */
