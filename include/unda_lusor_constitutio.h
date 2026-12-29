/* <aedilis corpus="lib/unda_lusor_constitutio.c"/> */
/* unda_lusor_constitutio.h - mores undae terrae in tabula communi, et
 * nexus ad UndaLusorMores
 *
 * "unda.activa" artem dat aut negat: ludus qui eam praemium facit hunc
 * valorem mutat.
 *
 * USUS:
 *   mores = unda_lusor_mores_ordinarii();
 *   unda_lusor_constitutio_instituere(tabula, &mores, &causa);
 *   inter passus: constitutio_ligata_scribere(tabula, FALSUM);
 */

#ifndef UNDA_LUSOR_CONSTITUTIO_H
#define UNDA_LUSOR_CONSTITUTIO_H

#include "latina.h"
#include "unda_lusor.h"
#include "constitutio.h"

/* modulum "unda" instituere et @mores ligare. @mores ordinarii sint;
 * vivant dum tabula */
b32
unda_lusor_constitutio_instituere (
         Constitutio* tabula,
      UndaLusorMores* mores,
    ConstitutioCausa* causa);

#endif /* UNDA_LUSOR_CONSTITUTIO_H */
