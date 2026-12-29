/* <aedilis corpus="lib/tormentum_lusor_constitutio.c"/> */
/* tormentum_lusor_constitutio.h - mores tormenti dirigendi in tabula
 * communi, et nexus ad TormentumLusorMores
 *
 * Arcus ipse (celeritas oris, gravitas, distantiae) in tormentum.h
 * stat: hic solum manus et oculus.
 *
 * USUS:
 *   tormentum_lusor_initiare(&i, NIHIL);
 *   tormentum_lusor_constitutio_instituere(tabula, &i.mores,
 *       &causa);
 *   inter passus: constitutio_ligata_scribere(tabula, FALSUM);
 */

#ifndef TORMENTUM_LUSOR_CONSTITUTIO_H
#define TORMENTUM_LUSOR_CONSTITUTIO_H

#include "latina.h"
#include "tormentum_lusor.h"
#include "constitutio.h"

/* modulum "tormentum" instituere et @mores ligare. @mores ordinarii
 * sint; vivant dum tabula */
b32
tormentum_lusor_constitutio_instituere (
            Constitutio* tabula,
    TormentumLusorMores* mores,
       ConstitutioCausa* causa);

#endif /* TORMENTUM_LUSOR_CONSTITUTIO_H */
