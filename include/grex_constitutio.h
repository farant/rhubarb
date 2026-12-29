/* <aedilis corpus="lib/grex_constitutio.c"/> */
/* grex_constitutio.h - mores gregum in tabula communi: nomina, fines,
 * descriptiones, et nexus ad GrexMores (exemplum: aura_constitutio.h)
 *
 * NOMINA: "grex.SPECIES.mos". GrexMores mores speciei UNIUS est, ergo
 * species in nomine stat; hodie oves solae sunt ("grex.oves.metus").
 * Species nova: GrexMores suus, tabula sua, praefixum suum.
 *
 * Copia gregum mores suos transcribit: valoribus mutatis vocans
 * grex_mores_ponere vocat (ibi dicitur quid animalia viva tangat).
 *
 * USUS:
 *   mores = grex_mores_ovium();
 *   grex_constitutio_instituere(tabula, &mores, &causa);
 *   si (constitutio_ligata_scribere(tabula, FALSUM) > ZEPHYRUM)
 *       grex_mores_ponere(grex, &mores);
 */

#ifndef GREX_CONSTITUTIO_H
#define GREX_CONSTITUTIO_H

#include "latina.h"
#include "grex.h"
#include "constitutio.h"

/* modulum "grex" instituere et @oves ligare. @oves ordinarii sint
 * (grex_mores_ovium): valores praestituti inde leguntur; vivant dum
 * tabula */
b32
grex_constitutio_instituere (
         Constitutio* tabula,
           GrexMores* oves,
    ConstitutioCausa* causa);

#endif /* GREX_CONSTITUTIO_H */
