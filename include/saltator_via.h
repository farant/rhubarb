/* saltator_via.h - VIA AD METAM: probat campum perfici posse
 *
 * Ludum ipsum gradatim agit (nullum exemplar motus alterum) et per
 * voluntates paucas viam ad metam proximam quaerit, optimam spem
 * primum. Via inventa acta sunt quae iterari possunt.
 *
 * Non inventa: aut campus perfici nequit, aut quaesitio finem suum
 * tetigit. Nummos non curat.
 */
#ifndef SALTATOR_VIA_H
#define SALTATOR_VIA_H

/* <aedilis corpus="lib/saltator_via.c"/> */

#include "latina.h"
#include "piscina.h"
#include "saltator_acta.h"
#include "saltator_campus.h"
#include "saltator_mores.h"

/* @acta: creata; vacantur et implentur. @status_visi: NIHIL licet */
b32
saltator_via_quaerere (
    constans SaltatorCampus* campus,
     constans SaltatorMores* mores,
                    Piscina* piscina,
               SaltatorActa* acta,
                        i32* status_visi);

#endif /* SALTATOR_VIA_H */
