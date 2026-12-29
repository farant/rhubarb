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
 * Geometria sola: de motu nihil scit.
 */

#ifndef VORAGO_FORMAE_H
#define VORAGO_FORMAE_H

/* <aedilis corpus="lib/vorago_formae.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"

#define VORAGO_FORMAE_TITULUS  XXIV    /* cum fine */

nomen enumeratio {
    VORAGO_SAXUM = ZEPHYRUM,
    VORAGO_TRUNCUS,
    VORAGO_PALUS
} VoragoGenus;

/* origo formae: medium imi */
nomen structura {
             character titulus[VORAGO_FORMAE_TITULUS];
           VoragoGenus genus;
    StereometriaVector puncta[CORPORA_ANGULI_MAXIMI];
                   i32 numerus;
                   f32 latitudo;    /* radius circuli circa originem
                                     * qui formam desuper tegit */
                   f32 extensio;    /* punctum ab origine
                                     * remotissimum */
                Statua* statua;      /* saxi; ceterarum NIHIL */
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
