/* ambulator_asseclae.h - ASSECLAE IN MUNDO APERTO: comites empti in
 * hypogeo personam foris quoque sequuntur et cum limacibus pugnant
 *
 * Leges eaedem (asseclae.h) in pugna mundi (ambulator_pugna.h). Hic
 * additur solum quod mundus poscit:
 *   - Persona natante, scandente, volante comites manent ubi stare
 *     possunt; cum in solo iterum stat, arcu ad eam saliunt.
 *   - Longe relicti (tormentum, saltus iussus) iuxta eam nascuntur.
 *   - Quo celerior persona, eo celeriores comites.
 *   - Inter gradus pugnae locus eorum interpolatur.
 *
 * USUS:
 *   ambulator_asseclas_incipere(&a);
 *   post pugna_gradi: ambulator_asseclas_gradui(&a, &peculium, &pugna,
 *       &mores, celeritas, licet, PUGNA_DT);
 *   quoque quadro: ambulator_asseclas_locare(&a, &pictura, index,
 *       pars);
 */
#ifndef AMBULATOR_ASSECLAE_H
#define AMBULATOR_ASSECLAE_H

/* <aedilis corpus="lib/ambulator_asseclae.c"/> */

#include "latina.h"
#include "asseclae.h"
#include "asseclae_effectus.h"
#include "asseclae_pictura.h"
#include "peculium.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "statua_locatae.h"

nomen structura {
      AsseclaeMores  mores;
           Asseclae  asseclae;
           Asseclae  priores;     /* ante gradum ultimum */
                f32  mundi;       /* secundae: cyclis */
} AmbulatorAsseclae;

vacuum
ambulator_asseclas_incipere (
    AmbulatorAsseclae* a);

/* @celeritas: qua persona currit; @licet: in solo aut in aere est, non
 * in aqua nec in muro */
vacuum
ambulator_asseclas_gradui (
     AmbulatorAsseclae* a,
     constans Peculium* peculium,
                 Pugna* pugna,
   constans PugnaMores* pugna_mores,
                   f32  celeritas,
                   b32  licet,
                   f32  dt);

/* @pars: 0 .. 1 inter gradum priorem et ultimum */
vacuum
ambulator_asseclas_locare (
    constans AmbulatorAsseclae* a,
               AsseclaePictura* pictura,
                 StatuaLocatae* index,
                           f32  pars);

/* ictus, nubes, sanationes modo factae; @ad_oculum: ut in
 * asseclae_effectus.h */
vacuum
ambulator_asseclarum_effectus_locare (
    constans AmbulatorAsseclae* a,
     constans AsseclaeEffectus* effectus,
                 StatuaLocatae* index,
                           f32  pars,
                           f32  ad_oculum);

#endif /* AMBULATOR_ASSECLAE_H */
