/* caterva.h - CATERVA: flumen hostium per tramites, sine fine
 *
 * Creaturae pugnae (pugna.h) in capite viae cuiusque nascuntur, viae
 * insistunt, in fine evanescunt. Qui viam sequitur neminem petit;
 * athletam propinquum videns viam relinquit et pugnat, longe relictus
 * ad viam proximam redit.
 *
 * ESCA. Vocans locum dare potest quem turba oppugnet: qui prope
 * transit ad eum flectit, et tangens perit (eventus IMPINGIT).
 *
 * Creaturae omnes pugnae catervae sunt (et filiae limacis partitae);
 * dormientes et alienae praetereuntur.
 *
 * NUMERUS. Emissio cessat dum vivae sunt mores.summa: limaces partiri
 * possunt et sedes pugnae PUGNA_CREATURAE sunt.
 *
 * USUS:
 *   caterva_incipere(&c, semen);
 *   caterva_implere(&c, &mores, tramites, III, &pugna, &pugnae, XX,
 *       0.7f);
 *   ante pugna_gradi:
 *     caterva_gradi(&c, &mores, tramites, III, &pugna, &pugnae, dt);
 *     per (k = ZEPHYRUM; k < c.eventuum; k++) { c.eventus[k] ... }
 */
#ifndef CATERVA_H
#define CATERVA_H

/* <aedilis corpus="lib/caterva.c"/> */

#include "latina.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "sors.h"
#include "trames.h"

#define CATERVA_EVENTUS  XXXII

nomen structura {
    f32 mora;                    /* secundae inter globos */
    i32 globus;                  /* quot simul in una via */
    i32 summa;                   /* vivae: ultra nemo emittitur */
    f32 sporarum;                /* pars 0 .. 1; ceterae limaces */
    f32 parvarum;                /* pars limacum quae parvae sunt */
    f32 visus;                   /* athletam intra hanc petit */
    f32 visus_finis;             /* ultra hanc obliviscitur */
    f32 limacis_mora;            /* summa inter saltus in via */
} CatervaMores;

nomen structura {
    i32 id;                      /* creaturae; 0: nulla */
    i32 trames;
    f32 latus;                   /* locus suus in via, -1 .. 1 */
} CatervaSocius;

nomen enumeratio {
    CATERVA_EVENTUS_NASCITUR = ZEPHYRUM,
    CATERVA_EVENTUS_TRANSIIT,    /* finem viae attigit */
    CATERVA_EVENTUS_IMPINGIT     /* escam tetigit */
} CatervaEventusGenus;

nomen structura {
    CatervaEventusGenus genus;
                    f32 x;
                    f32 y;
                    f32 z;
} CatervaEventus;

nomen structura {
     CatervaSocius socii[PUGNA_CREATURAE];
              Sors sors;
               f32 mora;
               i32 proxima;      /* trames globi proximi */
               i32 emissae;
               i32 transierunt;
               i32 impegerunt;
               b32 esca;         /* vocans ponit, et tria sequentia */
               f32 escae_x;
               f32 escae_z;
               f32 escae_radius; /* corporis: tangitur */
               f32 escae_visus;  /* intra hanc allicit */
    CatervaEventus eventus[CATERVA_EVENTUS];     /* gradus huius */
               i32 eventuum;
} Caterva;

CatervaMores
caterva_mores_ordinarii (vacuum);

vacuum
caterva_incipere (
    Caterva* caterva,
        i64  semen);

/* turba iam in via: @numerus creaturae per partem primam @pars
 * tramitum sparguntur */
vacuum
caterva_implere (
                 Caterva* caterva,
   constans CatervaMores* mores,
         constans Trames* tramites,
                     i32  tramitum,
                   Pugna* pugna,
     constans PugnaMores* pugnae,
                     i32  numerus,
                     f32  pars);

vacuum
caterva_gradi (
                 Caterva* caterva,
   constans CatervaMores* mores,
         constans Trames* tramites,
                     i32  tramitum,
                   Pugna* pugna,
     constans PugnaMores* pugnae,
                     f32  dt);

#endif /* CATERVA_H */
