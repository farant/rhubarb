/* incola_instrumenta.h - res quas incolae laborantes tenent: situla,
 * corbis, saccus, pala pistoris, panis ...
 *
 * Statuae propriae sunt, non partes incolae: una situla omnibus
 * sufficit, et res inter duo itinera poni potest. Quid cui articulo
 * adhaereat, opus dicit (incola_motus.h).
 *
 * USUS:
 *   i = incola_instrumenta_creare(piscina);
 *   incola_opera_addere(statua, &p, piscina);
 *   ... statua_positura(statua, incola_opus_cyclus(INCOLAE_OPUS_PORTAT),
 *           tempus, matrices);
 *   incola_instrumenta_locare(i, index, matrices, &locatio,
 *       INCOLAE_OPUS_PORTAT, INCOLAE_INSTRUMENTUM_SITULA, tempus);
 */
#ifndef INCOLA_INSTRUMENTA_H
#define INCOLA_INSTRUMENTA_H

/* <aedilis corpus="lib/incola_instrumenta.c"/> */

#include "latina.h"
#include "incola_motus.h"
#include "piscina.h"
#include "statua.h"
#include "statua_locatae.h"
#include "stereometria.h"

nomen structura {
                Statua* statuae[INCOLAE_INSTRUMENTORUM];
    StereometriaMatrix  matrix;     /* nodus unus, in quiete */
} IncolaInstrumenta;

/* Redde: NIHIL si memoria deficit */
IncolaInstrumenta*
incola_instrumenta_creare (
    Piscina* piscina);

/*
 * incola_instrumenta_locare - res unius incolae in scaenam
 *
 * @matrices: positura incolae (INCOLAE_ARTICULI), iam computata
 * @locatio:  incolae in mundo
 * @opus:     INCOLAE_OPUS_*; -I: nullum, nihil additur
 * @res:      INCOLAE_INSTRUMENTUM_* quod portat, tenet, gerit, haurit;
 *            opera cetera res suas ipsa habent
 * @tempus:   cycli operis
 *
 * Redde: quot additae
 */
i32
incola_instrumenta_locare (
      constans IncolaInstrumenta* i,
                   StatuaLocatae* index,
     constans StereometriaMatrix* matrices,
     constans StereometriaMatrix* locatio,
                             s32  opus,
                             s32  res,
                             f32  tempus);

#endif /* INCOLA_INSTRUMENTA_H */
