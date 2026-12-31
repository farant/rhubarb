/* <aedilis corpus="lib/circuli_undae_constitutio.c"/> */
/* circuli_undae_constitutio.h - mores circulorum undae in tabula
 * communi ("circuli.*"). "circuli.activi" omnes exstinguit,
 * "circuli.catenae" tempus et multiplicatorem solum: tum puncta
 * simplicia per vecturam totam numerantur */

#ifndef CIRCULI_UNDAE_CONSTITUTIO_H
#define CIRCULI_UNDAE_CONSTITUTIO_H

#include "latina.h"
#include "circuli_undae.h"
#include "constitutio.h"

/* @mores ordinarii sint; vivant dum tabula */
b32
circuli_undae_constitutio_instituere (
          Constitutio* tabula,
    CirculiUndaeMores* mores,
     ConstitutioCausa* causa);

#endif /* CIRCULI_UNDAE_CONSTITUTIO_H */
