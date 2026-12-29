/* mercatura.h - MERCATURA: emere apud mercatorem quolibet loco
 *
 * Peculium (peculium.h) quid liceat et quanti constet dicit; hic
 * additur quod taberna in loco poscit: apud quam mercem lusor stet,
 * emptio, remedium statim adhibitum, nuntius qui aliquamdiu manet et
 * verba eius (Anglice, lusori). Neque pictura neque bullae: vocans
 * loca mercium et lusoris dat.
 *
 * USUS:
 *   mercatura_aperire(&m, &taberna);
 *   quoque quadro: mutatum = mercatura_gradui(&m, loca, x, z, dt);
 *   bulla nova, si m.ad_mercem != MERCATURA_NULLA:
 *       emptum = mercatura_emere(&m, &peculium, &mores, &vita, plena);
 *   lineae = mercatura_textus(&m, &peculium, &mores, &textus);
 */
#ifndef MERCATURA_H
#define MERCATURA_H

/* <aedilis corpus="lib/mercatura.c"/> */

#include "latina.h"
#include "peculium.h"

#define MERCATURA_NULLA      (-1)
#define MERCATURAE_LINEAE    2
#define MERCATURAE_LITTERAE  128

nomen structura {
           Taberna taberna;
               s32 ad_mercem;      /* apud quam lusor stat, aut NULLA */
    /* nuntius ultimus, dum tempus restat */
               f32 nuntii_tempus;
    PeculiumExitus exitus;
       PeculiumRes res;
               b32 sanus;          /* remedium integro negatum */
               s32 desunt;         /* nummi, si pauper */
} Mercatura;

nomen enumeratio {
    MERCATURA_COLOR_TEXTUS = ZEPHYRUM,
    MERCATURA_COLOR_PRETIUM,
    MERCATURA_COLOR_BONUS,
    MERCATURA_COLOR_MALUS
} MercaturaColor;

nomen structura {
         character lineae[MERCATURAE_LINEAE][MERCATURAE_LITTERAE];
    MercaturaColor colores[MERCATURAE_LINEAE];
} MercaturaTextus;

/* lusor nondum adest */
vacuum
mercatura_aperire (
           Mercatura* m,
    constans Taberna* taberna);

/* @loca: (x, z) mercium in mundo. VERUM: quod scribitur mutatum est */
b32
mercatura_gradui (
     Mercatura* m,
  constans f32  loca[PECULIUM_MERCES][II],
           f32  x,
           f32  z,
           f32  dt);

/* mercem apud quam stat. @vita: lusoris, a remedio aucta, usque ad
 * @plenam; NIHIL: remedium non venit. VERUM: empta est */
b32
mercatura_emere (
                 Mercatura* m,
                  Peculium* peculium,
    constans PeculiumMores* mores,
                       s32* vita,
                       s32  plena);

i32
mercatura_venditae (
    constans Mercatura* m);

/* Redde: quot lineae (0 .. MERCATURAE_LINEAE) scribendae sint */
i32
mercatura_textus (
        constans Mercatura* m,
         constans Peculium* peculium,
    constans PeculiumMores* mores,
           MercaturaTextus* textus);

#endif /* MERCATURA_H */
