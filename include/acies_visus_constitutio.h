/* <aedilis corpus="lib/acies_visus_constitutio.c"/> */
/* acies_visus_constitutio.h - mores aciei visus in tabula communi:
 * "acies.vis" (exemplum: cadentia_constitutio.h)
 *
 * USUS:
 *   mores = acies_visus_mores_ordinarii();
 *   acies_visus_constitutio_instituere(tabula, &mores, &causa);
 *   inter passus: constitutio_ligata_scribere(tabula, FALSUM);
 */

#ifndef ACIES_VISUS_CONSTITUTIO_H
#define ACIES_VISUS_CONSTITUTIO_H

#include "latina.h"
#include "acies_visus.h"
#include "constitutio.h"

/* modulum "acies" instituere et @mores ligare. @mores ordinarii
 * sint; vivant dum tabula */
b32
acies_visus_constitutio_instituere (
         Constitutio* tabula,
     AciesVisusMores* mores,
    ConstitutioCausa* causa);

#endif /* ACIES_VISUS_CONSTITUTIO_H */
