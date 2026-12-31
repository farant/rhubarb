/* aves_voces.h - VOCES turdi et garruli, ex musica/voces_avium.stml
 *
 * TURDI CANTUS: syllabae liquidae sursum deorsum flexae, cum moris
 * brevibus. METUS: "tut" acutum, ter. GARRULI CLAMOR: "jay" asper,
 * harmonicis plenus, deorsum labens, bis. CAMPANA: duae notae clarae.
 *
 * Liber plures aves tenet (cardinalis, parus, larus ...): eas per
 * titulum e @liber quaere (sonus_phrasis_liber.h).
 *
 * Exempla f32 ad SONUS_FREQUENTIA, unius canalis, intra [-1, 1]. Eadem
 * varietas semper eadem.
 */
#ifndef AVES_VOCES_H
#define AVES_VOCES_H

/* <aedilis corpus="lib/aves_voces.c"/> */

#include "latina.h"
#include "aves.h"
#include "piscina.h"
#include "sonus_phrasis_liber.h"

#define AVIUM_VARIETATES  IV

nomen structura {
    SonusPhrasisLiber* liber;
                  i32  indices[VOCUM_AVIUM];
} AviumVoces;

/* FALSUM si liber infixus vitium habet aut vox deest */
b32
aves_voces_aperire (
    AviumVoces* v,
       Piscina* piscina);

/* quam fortiter vox inter alias sonet */
f32
aves_vocis_amplitudo (
    constans AviumVoces* v,
           AvisVoxGenus  genus);

/* quot exempla vox teneat */
i32
aves_vocis_longitudo (
    constans AviumVoces* v,
           AvisVoxGenus  genus,
                    i32  varietas);

/* Redde: exempla scripta (@capacitas non exceditur) */
i32
aves_vocem_reddere (
    constans AviumVoces* v,
           AvisVoxGenus  genus,
                    i32  varietas,
                    f32* exempla,
                    i32  capacitas);

#endif /* AVES_VOCES_H */
