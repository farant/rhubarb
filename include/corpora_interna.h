/*
 * corpora_interna.h - ianuae PRIVATAE mundi corporum: quaestionibus
 * (corpora_iter.h, corpora_vis.h)
 *
 * Status mundi in corpora.c manet; hic solum leguntur loci et formae.
 */

#ifndef CORPORA_INTERNA_H
#define CORPORA_INTERNA_H

/* <aedilis corpus="lib/corpora.c"/> */

#include "latina.h"
#include "corpora.h"
#include "corpora_forma.h"
#include "stereometria.h"

nomen structura {
         CorporaManubrium manubrium;
     CorporaCorporisGenus genus;
       StereometriaVector centrum;      /* molis, in mundo */
       StereometriaVector velocitas;
                      f32 moles;
                      f32 radius;       /* a centro ad extremum */
                      s32 forma_prima;  /* -I: nulla */
} CorporaLocus;

/* loci umquam adhibiti: indices corporum infra hunc sunt */
i32
corpora_loci (
    constans CorporaMundus* mundus);

/* FALSUM si in loco corpus vivum non est */
b32
corpora_locum_legere (
    constans CorporaMundus* mundus,
                       i32  index,
              CorporaLocus* locus);

/* @situs: formae in mundo. Redde: forma sequens eiusdem corporis, aut
 * -I. Solidum convexum mundi est: vivit dum corpus vivit */
s32
corpora_formam_legere (
    constans CorporaMundus* mundus,
                       s32  forma,
              CorporaForma* exitus,
              CorporaSitus* situs);

/* formae corporum FIXORUM quarum capsae @capsam tangunt, indicibus
 * crescentibus. Series mundi est, usque ad quaestionem proximam */
constans i32*
corpora_fixa_quaerere (
    constans CorporaMundus* mundus,
              CorporaCapsa  capsa,
                       i32* numerus);

/* FALSUM si mundus solum non habet */
b32
corpora_solum_legere (
    constans CorporaMundus* mundus,
              CorporaSolum* solum);

/* NIHIL si mundus clivum non habet. Quaestio tesseras implet */
CorporaClivus*
corpora_clivum_legere (
    constans CorporaMundus* mundus);

#endif /* CORPORA_INTERNA_H */
