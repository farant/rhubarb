/* oppidum_caminus.h - UBI CAMINUS DOMUS STET: functio PURA consilii,
 * quam et statua (oppidum_statua.h) et fumus legunt
 *
 * USUS:
 *   si (oppidum_caminum_locare(&o->aedificia[k], &situs)) ...
 */
#ifndef OPPIDUM_CAMINUS_H
#define OPPIDUM_CAMINUS_H

/* <aedilis corpus="lib/oppidum_caminus.c"/> */

#include "latina.h"
#include "oppidum.h"

/* unitates mundi, ab origine oppidi (non OPPIDUM_UNITATIS partes) */
nomen structura {
    f32 x;                /* medium */
    f32 z;
    f32 pes;              /* cornix domus: infra tectum */
    f32 caput;            /* sub lamina summa */
    f32 os;               /* supra laminam: hinc fumus */
} OppidumCaminus;

/* FALSUM: domus caminum non habet */
b32
oppidum_caminum_locare (
    constans OppidumAedificium* a,
                OppidumCaminus* situs);

#endif /* OPPIDUM_CAMINUS_H */
