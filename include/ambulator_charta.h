/* ambulator_charta.h - charta insulae in ludo: post ludum pingitur dum
 * persona ambulat (charta_viva.h), et tempus fili ludi mensuratur
 *
 * USUS:
 *   ambulator_chartam_parare(&a, gradus, semen, latus, clavis);
 *                                            gradus 0: nulla
 *   quoque quadro in terra infinita:
 *     ambulator_chartam_curare(&a, piscina, opifices, &regio, orbis,
 *         x, z, adest);
 *   ambulator_chartam_claudere(&a);               ANTE opifices
 */
#ifndef AMBULATOR_CHARTA_H
#define AMBULATOR_CHARTA_H

/* <aedilis corpus="lib/ambulator_charta.c"/> */

#include "latina.h"
#include "charta_viva.h"
#include "opifices.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "terrenum.h"

nomen structura {
    ChartaViva* viva;          /* aut NIHIL */
 ChartaNotitia  prima;         /* e servato donec viva nascitur, et postquam clausa est */
           s32  gradus;        /* 0: nulla charta */
           s32  semen;         /* mundi */
           s32  latus;         /* insulae, cellae */
           s32  clavis;        /* stelae_orbis_clavis: in servato */
           b32  parata;        /* mundus eius notus est */
           b32  locus_notus;   /* x, z: ubi persona sub caelo fuit */
           f32  x;
           f32  z;
           b32  defecit;
    /* tempus FILI LUDI in charta curanda */
           i32 quadra;
           f64 ms_summa;
           f64 ms_maximum;
           i32 tarda;         /* quadra supra ms dimidium */
} AmbulatorCharta;

vacuum
ambulator_chartam_parare (
    AmbulatorCharta* a,
                s32  gradus,
                s32  semen,
                s32  latus,
                s32  clavis);

/* charta primo vocatu nascitur. @regio: transcribitur (tunc solum);
 * sine opificibus aut insula nihil fit. @adest FALSUM: persona sub caelo
 * huius insulae nunc non stat; opera promoventur, nihil noscitur. Redde: tessera nova */
b32
ambulator_chartam_curare (
           AmbulatorCharta* a,
                   Piscina* piscina,
                  Opifices* opifices,
    constans TerrenumRegio* regio,
    constans OrbisTerrenum* orbis,
                       f32  x,
                       f32  z,
                       b32  adest);

/* charta huic mundo est (etsi nondum parata) */
b32
ambulator_charta_potest (
    constans AmbulatorCharta* a);

/* quid persona noverit: e servato (vacuum aut alterius mundi: nihil) */
vacuum
ambulator_chartam_reddere (
           AmbulatorCharta* a,
    constans ChartaMemoria* m);

/* et in servatum. Ante
 * ambulator_chartam_parare @m intactum manet */
vacuum
ambulator_chartam_condere (
    constans AmbulatorCharta* a,
               ChartaMemoria* m);

/* numeros imprimit et omnia solvit; bis vocari licet */
vacuum
ambulator_chartam_claudere (
    AmbulatorCharta* a);

#endif /* AMBULATOR_CHARTA_H */
