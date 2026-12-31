/* oppidum_specula.h - SPECULA oppidi: hiatus unus in serie domorum extima,
 * unde via infima ad vallem (et flumen) patet. Pavimentum, murus humilis
 * cui quis innitatur, scamnum quod prospectum spectat. Ultra frontes
 * domorum in fulcro suo eminet: flumen imum aliter muro celatur.
 *
 * Domus una in speculam vertitur: index eius manet, ceterae non mutantur.
 * Oppidum sine praecepta.specula idem manet.
 *
 * USUS (oppidum_struere ipsa vocat, post arcus, ante solum):
 *   oppidum_speculam_ponere(o);
 *   oppidum_speculam_incidere(o);
 */
#ifndef OPPIDUM_SPECULA_H
#define OPPIDUM_SPECULA_H

/* <aedilis corpus="lib/oppidum_specula.c"/> */

#include "latina.h"
#include "oppidum.h"

#define OPPIDUM_SPECULAE_PLUTEUS    LXX      /* altitudo: 1.1 */
#define OPPIDUM_SPECULAE_CRASSITUDO XXXII
#define OPPIDUM_SPECULAE_PROIECTURA CCLVI    /* ultra frontes: 4 */
#define OPPIDUM_SCAMNI_ALTITUDO     XXX
#define OPPIDUM_SCAMNI_SEMI         XVI      /* dimidia latitudo */

/*
 * oppidum_speculam_ponere
 *
 * Locus: ubi plurimum fluminis et terrae longinquae videtur; nec iuxta
 * portam, nec sub arcu, nec in fine seriei, nec via prae ea nimis clivosa.
 *
 * Redde: VERUM si locus inventus est
 */
b32
oppidum_speculam_ponere (
    Oppidum* o);

/* solum infra pavimentum speculae deprimitur */
vacuum
oppidum_speculam_incidere (
    Oppidum* o);

/* quantum ex (x, y, z) versus (d_x, d_z) videatur: visus radiorum, aqua
 * quater numerata */
s32
oppidum_prospectus (
    constans Oppidum* o,
                 s32  x,
                 s32  y,
                 s32  z,
                 s32  d_x,
                 s32  d_z);

#endif /* OPPIDUM_SPECULA_H */
