/* ambulator_viatores_sermones.h - viatores loquuntur: qui prope sunt
 * sermoni vicanorum (ambulator_sermones.h) ut hospites traduntur
 *
 * Verba in linguae/LINGUA/vicani.tsv, quis "viator...": corvi Latine,
 * meles Iaponice. Genus "viator-it" omnibus ambulantibus convenit.
 */
#ifndef AMBULATOR_VIATORES_SERMONES_H
#define AMBULATOR_VIATORES_SERMONES_H

/* <aedilis corpus="lib/ambulator_viatores_sermones.c"/> */

#include "latina.h"
#include "ambulator_sermones.h"
#include "ambulator_viatores.h"

/* nomen actionis (VIATORIS_*) in vicani.tsv */
constans character*
ambulator_viatoris_ars (
    s32 actio);

/* quoque quadro, post ambulator_viatores_gradui et ante
 * ambulator_sermones_gradui. @audiuntur FALSUM: nemo (in antro) */
vacuum
ambulator_viatores_sermoni_dare (
             AmbulatorViatores* v,
             AmbulatorSermones* sermones,
                           b32  audiuntur);

#endif /* AMBULATOR_VIATORES_SERMONES_H */
