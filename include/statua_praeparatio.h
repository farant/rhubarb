/* <aedilis corpus="lib/statua_praeparatio.c"/> */
/* statua_praeparatio.h - STATUAS NOVAS PAULATIM machinae tradere
 *
 * Statua nova quadrum tardat quo primum in machinam traditur, et ubi
 * multae simul adveniunt (terra nova, castellum, vicus) quadrum unum
 * omnes fert. Hic ordo eas per quadra distribuit: PROXIMAE PRIMUM,
 * cum modo octetorum per quadrum.
 *
 * NIHIL SERIUS APPARET. Quae in visu est, aut cuius umbra in tabulam
 * umbrarum cadere potest, statim traditur, modo non numerato. Sola
 * differtur quae in quadro nihil mutaret; oculus eo conversus eam
 * eodem quadro accipit.
 *
 * Statua quae non parata est a pictrice praeteritur et numeratur
 * (StatuaPictrixNumeri.imparatae): dilatas inde subtrahat qui defectus
 * quaerit.
 *
 * Quod parari potest antequam huc venit, ab operario paretur
 * (statua_textus.h): hic sola copiatio in machinam numeratur.
 *
 * USUS (loco statua_locatae_parare, quoque quadro):
 *   p.modus               = STATUA_PRAEPARATIO_MODUS;
 *   p.umbrarum_distantia  = lux.umbrarum_distantia;
 *   statua_locatas_paulatim_parare(l, sp, &oculus, latitudo,
 *       altitudo, &p, &numeri);
 */

#ifndef STATUA_PRAEPARATIO_H
#define STATUA_PRAEPARATIO_H

#include "latina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"

/* octeti per quadrum: ordinarius */
#define STATUA_PRAEPARATIO_MODUS  ((i32)MXXIV * MXXIV)

nomen structura {
    i32 modus;                 /* octeti dilatarum per quadrum; statua una
                               * maior sola transit. ZEPHYRUM: sine
                               * modo, omnes statim */
    f32 umbrarum_distantia;   /* StatuaPictrixLux.umbrarum_distantia:
                               * quae umbram iacere potest statim
                               * traditur. ZEPHYRUM: umbrae nullae */
} StatuaPraeparatioMores;

nomen structura {
    i32 statim;      /* traditae quia videri possunt */
    i32 paratae;     /* extra visum traditae, intra modum */
    i32 dilatae;     /* locatae quarum statua ad quadra sequentia manet
                      * */
    i32 fractae;     /* pictrix negavit (locus aut memoria deest) */
    i32 octeti;      /* omnium traditarum */
} StatuaPraeparatioNumeri;

/* octeti quos statua in machina petit: vertices et indices (texturae
 * non numerantur: fere communes sunt) */
i32
statua_praeparatio_octeti (
    constans Statua* statua);

/* @oculus NIHIL aut @mores NIHIL: omnes statim. @numeri NIHIL licet.
 *
 * Redde: fractae */
i32
statua_locatas_paulatim_parare (
             constans StatuaLocatae* l,
                      StatuaPictrix* sp,
              constans StatuaOculus* oculus,
                                i32  latitudo,
                                i32  altitudo,
    constans StatuaPraeparatioMores* mores,
            StatuaPraeparatioNumeri* numeri);

#endif /* STATUA_PRAEPARATIO_H */
