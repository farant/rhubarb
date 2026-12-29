/* saltator_sonus.h - SONI SALTATORIS: effectus ludi et fundus quietus
 *
 * Effectus GENERATI sunt (sonitus.h); plagula "saltator_<titulus>.wav"
 * in bibliotheca, si aderit, anteponetur. Fundus: strata bibliothecae
 * (aves, folia) si adsunt; sine eis ventus generatus. Sine exitu soni
 * ludus tacet et pergit; status ludi hinc numquam mutatur.
 */
#ifndef SALTATOR_SONUS_H
#define SALTATOR_SONUS_H

/* <aedilis corpus="lib/saltator_sonus.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "piscina.h"
#include "saltator_ludus.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"

nomen enumeratio {
    SALTATOR_SONUS_SALTUS = ZEPHYRUM,
    SALTATOR_SONUS_DESCENSUS,
    SALTATOR_SONUS_NUMMUS,
    SALTATOR_SONUS_STATIO,
    SALTATOR_SONUS_DAMNUM,
    SALTATOR_SONUS_VICTORIA,
    SALTATOR_SONI
} SaltatorSonusGenus;

nomen structura {
        SonusAmbiens ambiens;
         SonusBrevis breves[SALTATOR_SONI];
    BibliothecaRerum bibliotheca;
                 b32 in_solo;         /* gradu priore */
                 f32 lapsus;          /* celeritas ante descensum */
                 i32 sonati[SALTATOR_SONI];
} SaltatorSonus;

/* @res: radix bibliothecae aut NIHIL. @sine_rebus: nulla plagula
 * legitur. @volumen 0 .. 1. Structura suo loco maneat. FALSUM: tacet */
b32
saltator_sonum_aperire (
         SaltatorSonus* s,
               Piscina* piscina,
    constans character* res,
                   b32  sine_rebus,
                   f32  volumen);

/* PURA: qui soni hoc gradu orti sint, bitis (I << genus). @lapsus:
 * celeritas cadendi gradus prioris */
i32
saltator_soni_gradus (
    i32 vexilla,
    b32 in_solo_prius,
    b32 in_solo,
    f32 lapsus);

/* post gradum quemque; vexilla ex saltator_ludus_gradi */
vacuum
saltator_sonum_gradui (
             SaltatorSonus* s,
    constans SaltatorLudus* ludus,
                       i32  vexilla);

/* quoque quadro */
vacuum
saltator_sonum_curare (
    SaltatorSonus* s,
              s64  ms);

vacuum
saltator_sonum_claudere (
    SaltatorSonus* s);

#endif /* SALTATOR_SONUS_H */
