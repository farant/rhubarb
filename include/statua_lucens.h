/* statua_lucens.h - quid in statua IPSUM LUCEAT, ut lucem vere det
 *
 * Materiae emissivae (flamma, crystallus, gemma) in acervos paucos
 * colliguntur: medium, area, color. Ergo quidquid iam lucere videtur
 * focus fieri potest, neque vocans lucernas suas iterum describit.
 *
 * Plana tenuia (anuli in solo, micae aquae) praetereuntur: signa sunt,
 * non lucernae.
 *
 * Purum: nihil servat. Statua semel legatur, fontes serventur.
 *
 * USUS:
 *   n = statua_lucens_legere(statua, fontes);
 *   statua_lucens_focus(&fontes[k], &locata, &focus);
 */
#ifndef STATUA_LUCENS_H
#define STATUA_LUCENS_H

/* <aedilis corpus="lib/statua_lucens.c"/> */

#include "latina.h"
#include "statua.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"

#define STATUA_LUCENS_FONTES  IV      /* plurimi unius statuae */

nomen structura {
    i32 nodus;
    f32 medium[III];     /* in spatio nodi */
    f32 area;            /* item, unitates quadratae */
    f32 color[III];      /* linearis, maximus canalis I */
} StatuaFons;

/* Redde: quot fontes. Triangula remota ultra quartum acervum proximo
 * adduntur */
i32
statua_lucens_legere (
    constans Statua* statua,
         StatuaFons* fontes);

/* fons in mundo: locus, color, radius ex magnitudine. Semidiametrum
 * vocans dat. Redde: FALSUM si nimis parvus est */
b32
statua_lucens_focus (
         constans StatuaFons* fons,
       constans StatuaLocata* locata,
          StatuaPictrixFocus* focus);

#endif /* STATUA_LUCENS_H */
