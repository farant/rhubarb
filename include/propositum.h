/* propositum.h - PROPOSITUM: locus qui per tempus certum defenditur
 *
 * Res in medio stat et vitam habet. Defensor qui spatium intrat
 * certamen INCIPIT; tempus currit dum quis in spatio est, haeret dum
 * nemo est. Tempore pleno PERACTUM est, et manet. Vita consumpta locus
 * CADIT: post moram res integra iterum exspectat, tempus ab initio.
 *
 * Quis defensor sit, quid rem laedat, vocans dicit: hic nec pugna nec
 * pictura nota est.
 *
 * USUS:
 *   propositum_incipere(&p, x, z, 7.0f, 30.0f, XX);
 *   quoque gradu:
 *     si (hostis rem tangit) propositum_ferire(&p, I);
 *     propositum_gradi(&p, propositum_intra(&p, lusor_x, lusor_z), dt);
 *     si (p.eventus == PROPOSITUM_EVENTUS_PERACTUM) { via patet }
 */
#ifndef PROPOSITUM_H
#define PROPOSITUM_H

/* <aedilis corpus="lib/propositum.c"/> */

#include "latina.h"

#define PROPOSITUM_MORA_CASUS  2.5f    /* secundae: iacet */

nomen enumeratio {
    PROPOSITUM_EXSPECTAT = ZEPHYRUM,
    PROPOSITUM_DEFENDITUR,
    PROPOSITUM_CECIDIT,
    PROPOSITUM_PERACTUM
} PropositumPhasis;

nomen enumeratio {
    PROPOSITUM_EVENTUS_NULLUS = ZEPHYRUM,
    PROPOSITUM_EVENTUS_INCIPIT,
    PROPOSITUM_EVENTUS_CADIT,
    PROPOSITUM_EVENTUS_RESURGIT,
    PROPOSITUM_EVENTUS_PERACTUM
} PropositumEventus;

nomen structura {
                  f32 x;
                  f32 z;
                  f32 radius;         /* spatii */
                  f32 summa;          /* secundae defendendae */
                  s32 vita_plena;
     PropositumPhasis phasis;
                  f32 tempus;         /* defensum, aut in casu */
                  s32 vita;
                  f32 laesum;         /* secundae ex vulnere ultimo */
                  b32 desertum;       /* nemo in spatio: haeret */
                  i32 casuum;
    PropositumEventus eventus;        /* gradus huius */
} Propositum;

vacuum
propositum_incipere (
    Propositum* p,
           f32  x,
           f32  z,
           f32  radius,
           f32  summa,
           s32  vita);

b32
propositum_intra (
    constans Propositum* p,
                    f32  x,
                    f32  z);

/* nihil nisi dum defenditur */
vacuum
propositum_ferire (
    Propositum* p,
           s32  damnum);

vacuum
propositum_gradi (
    Propositum* p,
           b32  adest,
           f32  dt);

/* secundae quae restant */
f32
propositum_restat (
    constans Propositum* p);

#endif /* PROPOSITUM_H */
