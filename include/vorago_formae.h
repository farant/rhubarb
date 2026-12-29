/* vorago_formae.h - FORMAE VORAGINIS: res quas foramen devorat, nomine
 *
 * Forma semel struitur, magnitudine I; res campi (vorago_campus.h)
 * nomen eius dicit et mensura sua eam auget. Statuae et solida in
 * codice fiunt: ludus plagulas imaginum aut statuarum non legit.
 *
 * NOMINA: "saxum_0" .. "saxum_9" (genitor_saxum; mensura: latitudo),
 * "truncus_medius", "truncus_altus", "truncus_humilis" (diametrus),
 * "palus" (altitudo).
 *
 * "malus" (arbor cum pomis; altitudo circa 3.2).
 *
 * Quaeque res COMPAGES est (compages.h): partes convexae et statua ex
 * eisdem punctis. Moles et frictio formae sunt; motum ludus tenet.
 */

#ifndef VORAGO_FORMAE_H
#define VORAGO_FORMAE_H

/* <aedilis corpus="lib/vorago_formae.c"/> */

#include "latina.h"
#include "compages.h"
#include "corpora_forma.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"

#define VORAGO_FORMAE_TITULUS  XXIV    /* cum fine */

nomen enumeratio {
    VORAGO_SAXUM = ZEPHYRUM,
    VORAGO_TRUNCUS,
    VORAGO_PALUS,
    VORAGO_COMPOSITA        /* cetera */
} VoragoGenus;

/* origo formae: medium imi */
nomen structura {
             character titulus[VORAGO_FORMAE_TITULUS];
           VoragoGenus genus;
          CompagesPars* partes;
                   i32  partium;
                   f32 latitudo;    /* radius circuli circa originem
                                     * qui formam desuper tegit */
                   f32 extensio;    /* punctum ab origine
                                     * remotissimum */
                   f32  densitas;    /* chiliogrammata per metrum
                                      * cubicum */
                   f32  frictio;
    StereometriaVector medium;       /* compositae: compages.h; ceterarum
                                      * origo */
                   f32  ambitus;     /* circa medium */
                Statua* statua;
                Statua* altera;      /* animalis pascentis; ceterarum
                                      * NIHIL */
    StereometriaVector  origo;       /* in statua */
                   f32  scala;       /* statua -> forma */
} VoragoForma;

/* FALSUM si nomen ignotum aut memoria deficit */
b32
vorago_formam_struere (
    constans character* titulus,
           VoragoForma* forma,
               Piscina* piscina);

/* nomina omnia, ordine certo; NIHIL post ultimum */
constans character*
vorago_formae_titulus (
    i32 k);

#endif /* VORAGO_FORMAE_H */
