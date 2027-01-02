/* incola_faber.h - FABER FERRARIUS vici: cognatus salamandrae
 *
 * Ceteri incolae corpus suum habent (incola.h); faber ut heroes ludi
 * factus est (heros.h), ex heroes/smith.stml. Vita eius eadem est
 * (incola_vita.h): hic cycli vitae in cyclos eius vertuntur.
 *
 * USUS:
 *   statua = incola_fabrum_struere(piscina);    in opifice licet
 *   incola_fabrum_parare(&f, statua);
 *   quoque quadro: incola_fabrum_ponere(&f, &vita->incolae[k], m);
 */
#ifndef INCOLA_FABER_H
#define INCOLA_FABER_H

/* <aedilis corpus="lib/incola_faber.c"/> */

#include "latina.h"
#include "heros.h"
#include "incola_vita.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"

nomen enumeratio {
    INCOLAE_FABER_STAT = ZEPHYRUM,
    INCOLAE_FABER_AMBULAT,
    INCOLAE_FABER_LOQUITUR,
    INCOLAE_FABER_CALEFACIT,
    INCOLAE_FABER_TUNDIT,
    INCOLAE_FABRI_CYCLI
} IncolaeFabriCyclus;

nomen structura {
    constans Statua* statua;       /* cycli INCOLAE_FABRI_CYCLI */
                f32  celeritas;    /* in mundo, qua pes stans haeret */
} IncolaFaber;

/* Statua compacta, cyclis quinque solis. NIHIL: memoria deficit */
Statua*
incola_fabrum_struere (
    Piscina* piscina);

vacuum
incola_fabrum_parare (
        IncolaFaber* f,
    constans Statua* statua);

/* cyclus statuae pro cyclo vitae (INCOLAE_CYCLUS_*, VITA_CYCLUS_*) */
s32
incola_fabri_cyclus (
    s32 cyclus);

/* @matrices: HEROIS_ARTICULI. Positura eius, capite verso, sine
 * locatione */
vacuum
incola_fabrum_ponere (
      constans IncolaFaber* f,
       constans VitaIncola* a,
        StereometriaMatrix* matrices);

#endif /* INCOLA_FABER_H */
