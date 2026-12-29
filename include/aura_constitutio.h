/* <aedilis corpus="lib/aura_constitutio.c"/> */
/* aura_constitutio.h - mores aurae in tabula communi: nomina, fines,
 * descriptiones, et nexus ad AuraMores
 *
 * Aura ipsa tabulam nescit; hic nexus solus utrumque novit. EXEMPLUM
 * modulis ceteris: tabula una in lib/aura_constitutio.c, functio una
 * hic (vide constitutio_mores.h).
 *
 * USUS:
 *   mores = aura_mores_ordinarii();
 *   aura_constitutio_instituere(tabula, &mores, &causa);
 *   aura_initiare_morum(&aura, &mores, AURA_SERENA);
 *   inter passus: constitutio_ligata_scribere(tabula, FALSUM);
 */

#ifndef AURA_CONSTITUTIO_H
#define AURA_CONSTITUTIO_H

#include "latina.h"
#include "aura.h"
#include "constitutio.h"

/* modulum "aura" instituere et @mores ligare. @mores ordinarii sint
 * (aura_mores_ordinarii): valores praestituti inde leguntur; vivant
 * dum tabula */
b32
aura_constitutio_instituere (
         Constitutio* tabula,
           AuraMores* mores,
    ConstitutioCausa* causa);

#endif /* AURA_CONSTITUTIO_H */
