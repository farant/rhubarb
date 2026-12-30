/* oppidum_locus.h - MUNDUS PROBATIONIS oppidi: regio cuius terra
 * clivus probationis est (oppidum_clivus.h) et in qua oppidum stat
 *
 * Clivus FUNDAMENTUM regionis est (terrenum.h); oppidum FORMA posita,
 * quae solum incisum et spatium ad opus dat. Turris in mundo ad
 * OPPIDUM_LOCUS_X, OPPIDUM_LOCUS_Z; oppidum ad +z descendit, et ab
 * origine mundi trans vallem videtur.
 */
#ifndef OPPIDUM_LOCUS_H
#define OPPIDUM_LOCUS_H

/* <aedilis corpus="lib/oppidum_locus.c"/> */

#include "latina.h"
#include "oppidum.h"
#include "oppidum_clivus.h"
#include "piscina.h"
#include "terrenum.h"

#define OPPIDUM_LOCUS_X     0.0f
#define OPPIDUM_LOCUS_Z     (-190.0f)

nomen structura {
    OppidumClivus  clivus;
          Oppidum* oppidum;
              f32  libra;      /* aqua regionis: 0 consilii */
} OppidumLocus;

/*
 * oppidum_locum_ponere - oppidum struere et regioni dare
 *
 * @locus: vivat nec moveatur quamdiu regio
 *
 * Redde: FALSUM si argumentum NIHIL, praecepta extra fines, forma nulla
 *        vacat aut memoria deficit
 */
b32
oppidum_locum_ponere (
                      Piscina* piscina,
    constans OppidumPraecepta* praecepta,
                          i32  semen_collis,
                TerrenumRegio* regio,
                 OppidumLocus* locus);

/* altitudo soli incisi in mundo */
f32
oppidum_loci_solum (
    constans OppidumLocus* locus,
                      f32  x,
                      f32  z);

/* punctum oppidi (oppidum.h, oppidum_rete.h) in mundo: x, y, z */
vacuum
oppidum_retis_locus (
    constans OppidumLocus* locus,
                      s32  x,
                      s32  y,
                      s32  z,
                      f32* mundi);

#endif /* OPPIDUM_LOCUS_H */
