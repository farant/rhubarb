/* ambulator_praeda.h - GLANDES EX HOSTIBUS in mundo aperto
 *
 * Eadem praeda ac in hypogeo (praeda.h), numeris suis: limaces interdum
 * paucas spargunt, gigas rarus multas ante cadaver suum. Quae longe
 * relictae sunt pereunt.
 *
 * USUS:
 *   ambulator_praedam_incipere(&a, semen);
 *   post gradum pugnae:
 *       ambulator_praedam_gradui(&a, &mores, &gigas, &pugna, dt);
 *       a.capti: hoc gradu (sono)
 *   quoque quadro:
 *       peculium_nummos_addere(&p, ambulator_praedam_tradere(&a));
 */
#ifndef AMBULATOR_PRAEDA_H
#define AMBULATOR_PRAEDA_H

/* <aedilis corpus="lib/ambulator_praeda.c"/> */

#include "latina.h"
#include "ambulator_gigas.h"
#include "constitutio.h"
#include "praeda.h"
#include "pugna.h"

nomen structura {
    PraedaMores praeda;
            s32 gigantis;    /* nummi ex gigante victo */
} AmbulatorPraedaMores;

nomen structura {
    Praeda praeda;
    Praeda prior;            /* ante gradum ultimum */
       b32 gigas;            /* praemium eius iam datum */
       s32 capti;            /* hoc gradu */
       s32 tradendi;         /* capti nondum in peculio */
} AmbulatorPraeda;

AmbulatorPraedaMores
ambulator_praedae_mores_ordinarii (vacuum);

/* modulum "praeda" instituere et @mores (ordinarios) ligare */
b32
ambulator_praedae_constitutio_instituere (
             Constitutio* tabula,
    AmbulatorPraedaMores* mores,
        ConstitutioCausa* causa);

vacuum
ambulator_praedam_incipere (
    AmbulatorPraeda* a,
                i64  semen);

/* nummi iacentes tolluntur; capti nondum traditi manent */
vacuum
ambulator_praedam_purgare (
    AmbulatorPraeda* a);

/* post gradus pugnae, gigantis, comitum. @gigas NIHIL licet */
vacuum
ambulator_praedam_gradui (
                  AmbulatorPraeda* a,
    constans AmbulatorPraedaMores* mores,
          constans AmbulatorGigas* gigas,
                   constans Pugna* pugna,
                              f32  dt);

/* Redde: quot capti sint ex quo ultimum rogatum est */
s32
ambulator_praedam_tradere (
    AmbulatorPraeda* a);

#endif /* AMBULATOR_PRAEDA_H */
