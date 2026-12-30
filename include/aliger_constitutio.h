/* <aedilis corpus="lib/aliger_constitutio.c"/> */
/* aliger_constitutio.h - mores machinae volantis in tabula communi, et
 * nexus ad AligerLusorMores
 *
 * USUS:
 *   mores = aliger_lusor_mores_ordinarii();
 *   aliger_constitutio_instituere(tabula, &mores, &causa);
 *   inter passus: constitutio_ligata_scribere(tabula, FALSUM);
 */

#ifndef ALIGER_CONSTITUTIO_H
#define ALIGER_CONSTITUTIO_H

#include "latina.h"
#include "aliger_lusor.h"
#include "constitutio.h"

/* modulum "aliger" instituere et @mores ligare. @mores ordinarii sint;
 * vivant dum tabula */
b32
aliger_constitutio_instituere (
         Constitutio* tabula,
    AligerLusorMores* mores,
    ConstitutioCausa* causa);

#endif /* ALIGER_CONSTITUTIO_H */
