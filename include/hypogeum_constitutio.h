/* <aedilis corpus="lib/hypogeum_constitutio.c"/> */
/* hypogeum_constitutio.h - mores hypogei in tabula communi: nomina
 * "hypogeum.*", fines, descriptiones, nexus ad HypogeumMores (exemplum:
 * aura_constitutio.h). Hypogeum ipsum tabulam nescit */
#ifndef HYPOGEUM_CONSTITUTIO_H
#define HYPOGEUM_CONSTITUTIO_H

#include "latina.h"
#include "constitutio.h"
#include "hypogeum.h"

/* modulum "hypogeum" instituere et @mores ligare: ordinarii sint
 * (hypogeum_mores_ordinarii) et vivant dum tabula. Mos mutatus
 * descensum PROXIMUM regit: incolae iam distributi manent */
b32
hypogeum_constitutio_instituere (
         Constitutio* tabula,
       HypogeumMores* mores,
    ConstitutioCausa* causa);

#endif /* HYPOGEUM_CONSTITUTIO_H */
