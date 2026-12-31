/* membrum_flexum.h - membrum duorum ossium ad metam flectere
 *
 * Umerus, cubitus, manus aut coxa, genu, talus: ossa longitudines
 * suas EXACTE servant, medium (cubitus, genu) versus @polum flectitur.
 * Nihil de statuis aut mundo scit.
 *
 * USUS:
 *   m = membrum_flectere(umerus, ansa, 0.4f, 0.4f, polus);
 *   bracchium ab m.radix ad m.medium, antebracchium ad m.finis
 */
#ifndef MEMBRUM_FLEXUM_H
#define MEMBRUM_FLEXUM_H

/* <aedilis corpus="lib/membrum_flexum.c"/> */

#include "latina.h"
#include "stereometria.h"

nomen structura {
    StereometriaVector radix;
    StereometriaVector medium;
    StereometriaVector finis;
                   b32 attingit;   /* FALSUM: meta extra spatium est;
                                    * finis in via ad eam iacet */
} MembrumFlexum;

/* @a, @b: longitudines ossium, > 0. @polus: directio quo medium
 * tendat (non ad perpendiculum redacta) */
MembrumFlexum
membrum_flectere (
    StereometriaVector radix,
    StereometriaVector meta,
                   f32 a,
                   f32 b,
    StereometriaVector polus);

/* locatio partis cuius axis -y est, ab origine: ab @ab ad @ad
 * spectat, latus eius +z versus @frontem. Scala nulla */
StereometriaMatrix
membrum_os_locare (
    StereometriaVector ab,
    StereometriaVector ad,
    StereometriaVector frons);

#endif /* MEMBRUM_FLEXUM_H */
