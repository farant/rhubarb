/* pedisequi.h - PEDISEQUI: bestiolae quae ducem laxe sequuntur
 *
 * Modulus purus: terram, muros, hostes nescit. Quovis gradu dicit quo
 * et quam celeriter quisque ire VELIT; vocans corpora sua lege movet
 * (altitudo soli, clivi, muri) et locum verum renuntiat. Sic idem
 * pedisequi in hypogeo et in mundo aperto ambulat.
 *
 * MOTUS. Agmen post ducem meta laxa est: post VESTIGIUM ducis (locus
 * qui ducem ut canis loro sequitur), non post tergum: dux se vertens
 * agmen non rotat. Quisque gradum, moram et locum paulo suum habet,
 * a vicinis distat, cum vicinis congruit, relictus festinat. Duce
 * stante spatiantur, consistunt, circumspiciunt.
 *
 * LAXITAS. 0: agmen strictum, duce stante immotum; 1: laxissimum.
 *
 * DETERMINATUS. Quisque sortem suam ex semine habet: idem semen,
 * eadem itinera.
 *
 * USUS (quovis gradu, unicuique k):
 *   pedisequi_sentire(&c[k], &dux, laxitas, dt);
 *   pedisequi_velle(c, numerus, k, &dux, locus, &mores, dt,
 *       &vx, &vz);
 *   ... vocans movet ...
 *   pedisequi_renuntiare(&c[k], x, z, dt);
 * Dum vocans aliter movet (pugna, saltus): velle omittitur, sentire
 * et renuntiare manent.
 */
#ifndef PEDISEQUI_H
#define PEDISEQUI_H

/* <aedilis corpus="lib/pedisequi.c"/> */

#include "latina.h"
#include "sors.h"

nomen structura {
    f32 x;
    f32 z;
    f32 ante_x;                  /* directio, longitudinis unius */
    f32 ante_z;
} PedisequiDux;

nomen structura {
    f32 laxitas;                 /* 0 .. 1 */
    f32 celeritas;               /* per secundam; relictus duplo */
} PedisequiMores;

nomen structura {
    Sors sors;
     f32 x;
     f32 z;
     f32 vx;                     /* celeritas vera */
     f32 vz;
     f32 ante_x;                 /* quo spectat, leniter versus */
     f32 ante_z;
     b32 humi;                   /* in aere: a vicinis neglegitur */
     f32 iter;                   /* ambulata; pictori pro pedibus */

    /* indoles, semel ex sorte */
     f32 gradus;                 /* pars celeritatis */
     f32 tarditas;               /* secundae antequam sentit */
     f32 latus;                  /* a loco suo in agmine */
     f32 retro;
     f32 phasis;
     f32 aetas;                  /* secundae: locus lente errat */

    /* dux ut huic videtur */
     f32 dux_x;
     f32 dux_z;
     f32 dux_vx;
     f32 dux_vz;
     f32 vestigium_x;
     f32 vestigium_z;
     f32 tempus;                 /* secundae ducis moti aut stantis */
     b32 otiosus;                /* dux stat: spatiatur */

    /* otium */
     f32 mora;                   /* usque ad consilium proximum */
     f32 meta_x;
     f32 meta_z;
     f32 specta_x;
     f32 specta_z;
     f32 haeret;                 /* secundae sine progressu */
} Pedisequus;

vacuum
pedisequi_incipere (
                    Pedisequus* c,
                      i64  semen,
                      i32  index,
    constans PedisequiDux* dux,
                      f32  x,
                      f32  z);

vacuum
pedisequi_sentire (
                    Pedisequus* c,
    constans PedisequiDux* dux,
                      f32  laxitas,
                      f32  dt);

/* @comites: omnes, etiam ducum aliorum; @locus: ordo eius inter ducis
 * sui comites, a 0. Scribit celeritatem quam vult */
vacuum
pedisequi_velle (
                      Pedisequus* comites,
                        i32  numerus,
                        i32  index,
      constans PedisequiDux* dux,
                        i32  locus,
    constans PedisequiMores* mores,
                        f32  dt,
                        f32* vx,
                        f32* vz);

/* ubi vocans eum vere posuit */
vacuum
pedisequi_renuntiare (
    Pedisequus* c,
      f32  x,
      f32  z,
      f32  dt);

/* secundae ex quo ire vult nec potest; otiosus metam ipse mutat */
f32
pedisequi_haeret (
    constans Pedisequus* c);

#endif /* PEDISEQUI_H */
