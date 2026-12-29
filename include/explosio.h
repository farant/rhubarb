/* explosio.h - quem explosio tangat, et quam graviter
 *
 * explosio_tangere nihil mutat: ex loco, radio, vi seriem tactorum
 * reddit. Vocans seriem minuere potest (muri interpositi), deinde
 * explosio_ferre damna per leges communes pugnae dat.
 *
 * VIS in medio tota est, et ad marginem usque ad partem
 * EXPLOSIO_MARGO aequaliter decrescit; ultra radium nulla.
 *
 * USUS:
 *   ExplosioTactus tacti[EXPLOSIO_TACTI];
 *   i32 n = explosio_tangere(&pugna, x, y, z, 3.5f, 1.0f, tacti);
 *   per (k = ZEPHYRUM; k < n; k++)
 *       (vacuum)explosio_ferre(&pugna, &mores, &tacti[k], d, 12.0f);
 */
#ifndef EXPLOSIO_H
#define EXPLOSIO_H

/* <aedilis corpus="lib/explosio.c"/> */

#include "latina.h"
#include "pugna.h"

#define EXPLOSIO_TACTI   (PUGNA_ATHLETAE + PUGNA_CREATURAE)
#define EXPLOSIO_MARGO   0.4f
#define EXPLOSIO_ALTITUDO 2.0f       /* altius aut inferius: tutus */

nomen structura {
    b32 athleta;                     /* alioquin creatura */
    i32 index;
    f32 vis;                         /* in loco tacti */
    f32 ad_x; /* directio ab explosione */
    f32 ad_z;
} ExplosioTactus;

/* pars vis in distantia; 0 ultra radium */
f32
explosio_pars (
    f32 distantia,
    f32 radius);

/* Athletae primum, deinde creaturae vivae, ordine indicum. @tacti
 * EXPLOSIO_TACTI capit. Redde: quot */
i32
explosio_tangere (
    constans Pugna* pugna,
               f32  x,
               f32  y,
               f32  z,
               f32  radius,
               f32  vis,
    ExplosioTactus* tacti);

/* FALSUM: tutus erat aut iam non vivit */
b32
explosio_ferre (
                   Pugna* pugna,
     constans PugnaMores* mores,
 constans ExplosioTactus* tactus,
                     s32  damnum,
                     f32  impulsus);

#endif /* EXPLOSIO_H */
