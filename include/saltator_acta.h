/* saltator_acta.h - voluntas saltatoris in actis ludi (acta_ludi.h):
 * axis unus, actiones "saltus" et "deorsum", iussa editiones campi
 * (saltator_editio.h)
 *
 *   90 100
 *   14 100 saltus
 *   ! move tabula_a 42 3
 * Voluntas inscripta eadem ad bitum redit, ergo ludus quoque.
 */
#ifndef SALTATOR_ACTA_H
#define SALTATOR_ACTA_H

/* <aedilis corpus="lib/saltator_acta.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "piscina.h"
#include "saltator_lusor.h"

b32
saltator_acta_creare (
    ActaLudi* acta,
     Piscina* piscina);

/* ut acta_ludi_addere */
b32
saltator_acta_addere (
                     ActaLudi* acta,
    constans SaltatorVoluntas* voluntas);

/* ut acta_ludi_proxima */
b32
saltator_acta_proxima (
            ActaLudi* acta,
    SaltatorVoluntas* voluntas);

/* directio ad centesimas, qualis in actis servatur */
f32
saltator_acta_directio (
    f32 x);

#endif /* SALTATOR_ACTA_H */
