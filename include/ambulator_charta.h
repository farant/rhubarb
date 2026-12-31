/* ambulator_charta.h - charta insulae in ludo: post ludum pingitur dum
 * persona ambulat (charta_viva.h), et tempus fili ludi mensuratur
 *
 * USUS:
 *   ambulator_chartam_parare(&a, gradus, semen, latus);    gradus 0: nulla
 *   quoque quadro in terra infinita:
 *     ambulator_chartam_curare(&a, piscina, opifices, &regio, orbis,
 *         x, z);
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
           s32  gradus;        /* 0: nulla charta */
           s32  semen;         /* mundi */
           s32  latus;         /* insulae, cellae */
           b32  defecit;
    /* tempus FILI LUDI in charta curanda */
           i32  quadra;
           f64  ms_summa;
           f64  ms_maximum;
           i32  tarda;         /* quadra supra ms dimidium */
} AmbulatorCharta;

vacuum
ambulator_chartam_parare (
    AmbulatorCharta* a,
                s32  gradus,
                s32  semen,
                s32  latus);

/* charta primo vocatu nascitur. @regio: transcribitur (tunc solum);
 * sine opificibus aut insula nihil fit. Redde: tessera nova */
b32
ambulator_chartam_curare (
           AmbulatorCharta* a,
                   Piscina* piscina,
                  Opifices* opifices,
    constans TerrenumRegio* regio,
    constans OrbisTerrenum* orbis,
                       f32  x,
                       f32  z);

/* numeros imprimit et omnia solvit; bis vocari licet */
vacuum
ambulator_chartam_claudere (
    AmbulatorCharta* a);

#endif /* AMBULATOR_CHARTA_H */
