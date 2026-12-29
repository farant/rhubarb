/* vehiculum_constitutio.h - mores vehiculi (vehiculum.h) in tabula
 * communi, "vehiculum.*"
 */
#ifndef VEHICULUM_CONSTITUTIO_H
#define VEHICULUM_CONSTITUTIO_H

/* <aedilis corpus="lib/vehiculum_constitutio.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "vehiculum.h"

/* @mores ordinarii sint (vehiculi_mores_ordinarii): valores
 * praestituti inde leguntur; vivant dum tabula */
b32
vehiculum_constitutio_instituere (
         Constitutio* tabula,
       VehiculiMores* mores,
    ConstitutioCausa* causa);

#endif /* VEHICULUM_CONSTITUTIO_H */
