/* saltator_oculus.h - OCULUS LATERALIS: lusorem in plano sequitur
 *
 * HORIZONTALITER: lusor in ZONA sine motu oculi it; extra eam ancora
 * trahitur, et oculus ante ancoram spectat quo lusor it (PRAEVISIO).
 * VERTICALITER: altitudinem soli sequitur, non saltus; lusorem qui
 * longe abit etiam volantem sequitur. CADENTEM celerius sequitur et
 * ante eum deorsum spectat; stans qui deorsum tenet infra spectat.
 * Fines campi numquam excedit.
 *
 * Purum: gradu fixo cum ludo procedit, ergo cum eo iterari potest.
 */
#ifndef SALTATOR_OCULUS_H
#define SALTATOR_OCULUS_H

/* <aedilis corpus="lib/saltator_oculus.c"/> */

#include "latina.h"
#include "saltator_lusor.h"
#include "saltator_mores.h"

nomen structura {
    f32 x;              /* medium picturae */
    f32 y;
    f32 ancora;
    f32 praevisio;      /* nunc */
    f32 altitudo_petita;
} SaltatorOculus;

/* statim ad lusorem (initium, resurrectio) */
vacuum
saltator_oculus_ponere (
            SaltatorOculus* oculus,
    constans SaltatorMores* mores,
    constans SaltatorLusor* lusor);

/* gradus unus. @dimidium: dimidia latitudo mundi visa; @sinister,
 * @dexter: fines campi (angustior quam visus: medium eius) */
vacuum
saltator_oculus_gradi (
            SaltatorOculus* oculus,
    constans SaltatorMores* mores,
    constans SaltatorLusor* lusor,
                       f32  sinister,
                       f32  dexter,
                       f32  dimidium,
                       f32  dt);

#endif /* SALTATOR_OCULUS_H */
