/* <aedilis corpus="lib/mundus_lusor_constitutio.c"/> */
/* mundus_lusor_constitutio.h - mores oculi personae ductae in tabula
 * communi: nomina, fines, descriptiones, et nexus ad MundusLusorMores
 *
 * NOMINA: "lusor.oculus.mos". Mores quoque gradu leguntur: valores
 * mutati statim valent. Fines inclinationis minimae et maximae se non
 * tangunt, ergo minima numquam supra maximam cadit. */

#ifndef MUNDUS_LUSOR_CONSTITUTIO_H
#define MUNDUS_LUSOR_CONSTITUTIO_H

#include "latina.h"
#include "mundus_lusor.h"
#include "constitutio.h"

/* modulum "lusor" instituere et @mores ligare. @mores ordinarii sint;
 * vivant dum tabula */
b32
mundus_lusor_constitutio_instituere (
         Constitutio* tabula,
    MundusLusorMores* mores,
    ConstitutioCausa* causa);

#endif /* MUNDUS_LUSOR_CONSTITUTIO_H */
