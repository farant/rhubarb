/* pendula.h - PENDULA: cauda, aures, saccus motum quemlibet sequuntur
 *
 * Post posituram, undecumque venit (cyclus, scansor, casus), partes
 * laxae matrices suas accipiunt: tardantur, praetereunt, resident.
 * Matrices in loco mutantur, liberi partem sequuntur. Pictura sola:
 * ludus de hoc nihil scire debet.
 *
 * Pars laxa est pondus in brachio rigido circa cardinem suum, elastro
 * ad locum quietis tractum. Tempus in gradus aequos (CCXL per
 * secundam) secatur: quadra tarda et celeria fere idem faciunt.
 *
 * USUS:
 *   pendula_ex_sceleto(&p, &sceletus, piscina);      semel
 *   quoque quadro, post posituram:
 *       pendula_agere(&p, matrices, &locatio, ventus, dt);
 *   post translationem subitam: pendula_quiescere(&p);
 */
#ifndef PENDULA_H
#define PENDULA_H

/* <aedilis corpus="lib/pendula.c"/> */

#include "latina.h"
#include "piscina.h"
#include "sceletus.h"
#include "statua.h"
#include "stereometria.h"

#define PENDULA_MAXIMA  XVI

nomen structura {
                   s32 nodus;
    StereometriaVector brachium;   /* a cardine ad pondus, in spatio
                                    * nodi, quies */
                   f32 rigor;      /* elastrum, per secundam^2 */
                   f32 mora;       /* per secundam */
                   f32 gravitas;   /* 0 corpus sequitur, 1 semper
                                    * deorsum pendet */
                   f32 ventus;     /* quantum ventus trahat */
                   f32 limes;      /* gradus a loco quietis */
} PendulumRatio;

nomen structura {
     constans Statua* statua;
       PendulumRatio  rationes[PENDULA_MAXIMA];  /* parentes ante
                                                  * liberos */
                 i32  numerus;
  StereometriaVector  frontes[PENDULA_MAXIMA];  /* +z in spatio nodi */
  StereometriaVector  pendentes[PENDULA_MAXIMA]; /* brachium quietis in
                                                  * spatio figurae */
    /* status, in mundo */
  StereometriaVector  loci[PENDULA_MAXIMA];
  StereometriaVector  velocitates[PENDULA_MAXIMA];
  StereometriaVector  metae[PENDULA_MAXIMA];    /* quadri prioris */
                 b32  incepta;
} Pendula;

/* partes laxae ex titulis: cauda, auris, sarcina, saccus, patina,
 * lacinia, focale, pilleus et nomina anglica eorum. Pondus in medio
 * retis partis est. FALSUM: memoria. Figura sine his: numerus 0 */
b32
pendula_ex_sceleto (
              Pendula* p,
    constans Sceletus* sceletus,
              Piscina* piscina);

/* rationes manu datae; ultra PENDULA_MAXIMA omittuntur */
b32
pendula_initiare (
                   Pendula* p,
           constans Statua* statua,
    constans PendulumRatio* rationes,
                       i32  numerus,
                   Piscina* piscina);

/* @matrices: statua->nodorum, mutantur. @locatio: figura -> mundus, ut
 * itus figurae ipse partes trahat; NIHIL: matrices iam in mundo. @ventus:
 * vis in mundo, unitates per secundam^2 */
vacuum
pendula_agere (
                        Pendula* p,
             StereometriaMatrix* matrices,
    constans StereometriaMatrix* locatio,
             StereometriaVector  ventus,
                            f32  dt);

/* proxima vocatio partes in loco quietis ponit */
vacuum
pendula_quiescere (
    Pendula* p);

#endif /* PENDULA_H */
