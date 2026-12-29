/* <aedilis corpus="lib/saltator_constitutio.c"/> */
/* saltator_constitutio.h - mores saltatoris in tabula communi: nomina
 * "saltator.*", fines, descriptiones, nexus ad SaltatorMores
 * (exemplum: grex_constitutio.h) */
#ifndef SALTATOR_CONSTITUTIO_H
#define SALTATOR_CONSTITUTIO_H

#include "latina.h"
#include "constitutio.h"
#include "saltator_mores.h"

/* modulum "saltator" instituere et @mores ligare: ordinarii sint
 * (saltator_mores_ordinarii) et vivant dum tabula */
b32
saltator_constitutio_instituere (
         Constitutio* tabula,
       SaltatorMores* mores,
    ConstitutioCausa* causa);

#endif /* SALTATOR_CONSTITUTIO_H */
