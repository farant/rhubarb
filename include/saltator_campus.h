/* saltator_campus.h - CAMPUS: tabula saltatoris ut data ex plagula STML
 *
 *   <campus titulus="Hortus primus" sinister="-8" dexter="180"
 *           imum="-10">
 *     <res id="solum_a" genus="solidum" x="10" y="-2" latitudo="40"
 *          altitudo="2" color="herba"/>
 *     <res id="vector_a" genus="solidum" x="40" y="1" latitudo="3"
 *          altitudo="0.5" color="lignum" iter_x="8" periodus="5"/>
 *     <res id="nummus_a" genus="nummus" x="12" y="1"/>
 *   </campus>
 *
 * LOCUS rei: x medium, y PES (imum): solum altitudinis 2 in y -2
 * summum in 0 habet. z semper 0: ludus in plano est.
 *
 * GENERA: solidum, pervium (ab infra transitur), nummus, meta,
 * periculum, statio (ab ea resurgitur), initium (unum).
 *
 * ID nomen stabile est quod homo scribit: litterae parvae, numeri,
 * '_'; in campo unicum.
 *
 * ITER: res solida aut pervia inter locum suum et (x + iter_x,
 * y + iter_y) it et redit, 'periodus' secundis pro circulo toto,
 * 'phasis' 0 .. 1 initio.
 *
 * Forma: saltator.canon. Lector strictus est et praeterea iudicat quod
 * canon dicere non potest: fines numerorum, id unica, initium unum,
 * metam. Causa Anglice, cum linea.
 */
#ifndef SALTATOR_CAMPUS_H
#define SALTATOR_CAMPUS_H

/* <aedilis corpus="lib/saltator_campus.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"

#define SALTATOR_RES_MAXIMAE    512u
#define SALTATOR_ID_MAXIMUM     XXXII    /* cum fine */
#define SALTATOR_CAUSA_MAXIMA   CC     /* STML_STRICTE_CAUSA */
#define SALTATOR_LOCUS_MAXIMUS  4000.0f

nomen enumeratio {
    SALTATOR_SOLIDUM = ZEPHYRUM,
    SALTATOR_PERVIUM,
    SALTATOR_NUMMUS,
    SALTATOR_META,
    SALTATOR_PERICULUM,
    SALTATOR_STATIO,
    SALTATOR_INITIUM,
    SALTATOR_GENERA
} SaltatorGenus;

nomen enumeratio {
    SALTATOR_HERBA = ZEPHYRUM,
    SALTATOR_SAXUM,
    SALTATOR_LIGNUM,
    SALTATOR_AURUM,
    SALTATOR_RUBER,
    SALTATOR_CAERULEUS,
    SALTATOR_COLORES
} SaltatorColor;

nomen structura {
        character id[SALTATOR_ID_MAXIMUM];
    SaltatorGenus genus;
    SaltatorColor color;
              f32 x;
              f32 y;
              f32 latitudo;
              f32 altitudo;
              f32 profunditas;
              f32 iter_x;
              f32 iter_y;
              f32 periodus;         /* secundae; 0: stat */
              f32 phasis;
} SaltatorRes;

nomen structura {
      character titulus[LXIV];
            f32 sinister;           /* fines oculi et lusoris */
            f32 dexter;
            f32 imum;               /* infra hoc lusor perit */
    SaltatorRes res[SALTATOR_RES_MAXIMAE];
            i32 numerus;
            i32 initium;            /* index rei generis INITIUM */
      character causa[SALTATOR_CAUSA_MAXIMA];
} SaltatorCampus;

/* FALSUM si plagula recusatur: tunc causa plena, cetera non
 * adhibenda */
b32
saltator_campus_legere (
            chorda  textus,
           Piscina* piscina,
    SaltatorCampus* campus);

/* index rei, aut campus->numerus si id ignotum */
i32
saltator_campus_quaerere (
    constans SaltatorCampus* campus,
         constans character* id);

/* "solidum" ...; "" si extra fines */
constans character*
saltator_generis_titulus (
    SaltatorGenus genus);

#endif /* SALTATOR_CAMPUS_H */
