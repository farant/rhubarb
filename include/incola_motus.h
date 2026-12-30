/*
 * incola_motus.h - motus communes incolarum: stare, loqui, ambulare
 *
 * Cycli tres cuique incolae ex eisdem legibus fiunt et in Statuam
 * eius scribuntur: "idle", "talk", "walk" (tituli quos ceteri lectores
 * petunt). Quia articuli omnium generum iidem sunt, vestis nova aut
 * res in manu motum novum non petit: stola et lacerna crura sequuntur,
 * res gestae rectae pendent.
 *
 *   Statua* s = incola_struere(&p, piscina);
 *   incola_motus_addere(s, &p, piscina);
 *   ... statua_positura(s, INCOLAE_CYCLUS_GRESSUS, tempus, matrices);
 *   x += incola_motus_celeritas(&p) * dt;
 *
 * In gressu pes stans terram tenet si persona hac celeritate it.
 */

#ifndef INCOLA_MOTUS_H
#define INCOLA_MOTUS_H

/* <aedilis corpus="lib/incola_motus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"
#include "incola.h"

/* indices cyclorum in Statua */
nomen enumeratio {
    INCOLAE_CYCLUS_QUIES = ZEPHYRUM,
    INCOLAE_CYCLUS_SERMO,
    INCOLAE_CYCLUS_GRESSUS,
    INCOLAE_CYCLI,             /* communes omnibus */
    /* "horn": eis solis qui INCOLAE_ORNATUS_BUCINA ferunt. Manus
     * dextra bucinam a tergo ad os fert, bis canit, reponit */
    INCOLAE_CYCLUS_BUCINA = INCOLAE_CYCLI
} IncolaeCyclus;

/* @statua: ex incola_struere cum eodem @p, adhuc sine cyclis. FALSUM:
 * statua aliena aut memoria deest */
b32
incola_motus_addere (
                          Statua* statua,
    constans IncolaePraescriptum* p,
                         Piscina* piscina);

/* unitates Statuae per secundam */
f32
incola_motus_celeritas (
    constans IncolaePraescriptum* p);

/* caput positurae iam factae (statua_positura) gyrare, cum rebus eius:
 * @angulus radiani, + ad laevam figurae */
vacuum
incola_caput_vertere (
    StereometriaMatrix* matrices,
                   f32  angulus);

#endif /* INCOLA_MOTUS_H */
