/* <aedilis corpus="lib/pugna_constitutio.c"/> */
/* pugna_constitutio.h - mores pugnae in tabula communi: nomina
 * "pugna.*", fines, descriptiones, nexus ad PugnaMores (exemplum:
 * saltator_constitutio.h) */
#ifndef PUGNA_CONSTITUTIO_H
#define PUGNA_CONSTITUTIO_H

#include "latina.h"
#include "constitutio.h"
#include "pugna_mores.h"

/* modulum "pugna" instituere et @mores ligare: ordinarii sint
 * (pugna_mores_ordinarii) et vivant dum tabula */
b32
pugna_constitutio_instituere (
         Constitutio* tabula,
          PugnaMores* mores,
    ConstitutioCausa* causa);

#endif /* PUGNA_CONSTITUTIO_H */
