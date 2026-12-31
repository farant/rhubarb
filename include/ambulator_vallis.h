/* ambulator_vallis.h - MOLES vallis graniti (terrenum_graniti_locus.h)
 * gignere et opera tesserarum ex eis facere
 *
 * Formae magnae sunt (secundae cuique), ergo quaeque opus operarii
 * est (opifices.h). Statuae in piscinis propriis iacent quas vallis
 * tenet.
 *
 * USUS:
 *   vallis = ambulator_vallem_gignere(&locus, -I, piscina, NIHIL,
 *       NIHIL);
 *   terrenum_tesserae_opera_ponere(t, vallis->opera, vallis->posita);
 *   ... tesserae destruantur, tum:
 *   ambulator_vallem_destruere(vallis);
 */
#ifndef AMBULATOR_VALLIS_H
#define AMBULATOR_VALLIS_H

/* <aedilis corpus="lib/ambulator_vallis.c"/> */

#include "latina.h"
#include "piscina.h"
#include "terrenum_graniti_locus.h"
#include "terrenum_tesserae.h"

nomen structura {
    TerrenumTesseraeOpus  opera[TERRENUM_GRANITI_MOLES];
                     i32  posita;
                 Piscina* piscinae[TERRENUM_GRANITI_FORMAE];
} AmbulatorVallis;

/* saepe vocatur dum formae gignuntur (fenestra spiret) */
nomen vacuum (*AmbulatorVallisSpiritus) (
    vacuum* datum);

/*
 * ambulator_vallem_gignere - formas gignere et ponere
 *
 * @locus:    lacus eius hic scribitur (libra et radius ex circo)
 * @operarii: ut opifices_creare; exitus idem quotcumque sunt
 * @spiritus: NIHIL licet
 *
 * Forma quae defecit omittitur. Redde: NIHIL si argumentum NIHIL aut
 * memoria deficit
 */
AmbulatorVallis*
ambulator_vallem_gignere (
       TerrenumGranitiLocus* locus,
                        s32  operarii,
                    Piscina* piscina,
    AmbulatorVallisSpiritus  spiritus,
                     vacuum* datum);

/* statuas delere; NIHIL: nihil fit */
vacuum
ambulator_vallem_destruere (
    AmbulatorVallis* vallis);

#endif /* AMBULATOR_VALLIS_H */
