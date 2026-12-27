/* <aedilis corpus="lib/aura_lux.c"/> */
/* aura_lux.h - AURA IN LUCEM: effectus aurae (aura_effectus) in lucem
 * quadri, et motus nubium pictarum
 *
 * Aura ipsa pictricem nescit; hic nexus solus utrumque novit.
 *
 * USUS, quoque quadro:
 *   aura_gradi(&aura, secundae);
 *   ventus = basis * aura_effectus(&aura).ventus;
 *   aura_nubes_gradi(&nubes, ventus, ms);
 *   lux = diurnum_status(hora).lux;
 *   aura_in_lucem(&aura, &nubes, &lux);
 */

#ifndef AURA_LUX_H
#define AURA_LUX_H

#include "latina.h"
#include "aura.h"
#include "statua_pictrix.h"

/* structura nullata: initium valens */
nomen structura {
    f32 locus[II];   /* motus strati nubium (x, z) */
    f32 phasis;      /* phasis formae */
} AuraNubes;

/* nubes @ventus vocantis (flexio herbae, ut in cadentia et pulvere)
 * per @ms feruntur et formam lente mutant */
vacuum
aura_nubes_gradi (
    AuraNubes* nubes,
          f32  ventus,
          s64  ms);

/* sol et lux caeli obscurantur, caelum pictum et nebula griseantur et
 * aequantur, nebula densatur, discus et stellae teguntur, solum
 * madescit, nubes ponuntur. @aura aut @nubes NIHIL: lux manet */
vacuum
aura_in_lucem (
         constans Aura* aura,
    constans AuraNubes* nubes,
      StatuaPictrixLux* lux);

#endif /* AURA_LUX_H */
