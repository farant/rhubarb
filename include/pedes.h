/* pedes.h - PEDES IN SOLO: figura currens clivo et scalis se aptat
 *
 * Cyclus ambulandi in plano factus est. Hic pes quisque altitudinem
 * soli sub se sumit: in clivo planta inclinatur, in scalis tota in
 * gradu stat, genu flectitur, pelvis inter pedes lente fertur. Sola
 * pictura: locus figurae, celeritas, tactus nihil sentiunt.
 *
 * SOLUM vocans dat (PedesSolum): clivus leniter interpolatus, gradus
 * scalarum abrupti. Pes in scalis summum sub calce, medio, digitis
 * sumit (numquam gradum secat); ubi solum sub eo salit, pes ipse non
 * salit: differentia brevi tempore evanescit. Pes elatus gradum
 * proximum prospicit.
 *
 * ORDO: post posturam et bracchia, ante pendula et pannum.
 *
 * USUS, quoque quadro:
 *   pedes_initiare(&p);                          semel per figuram
 *   pedes_aptare(&p, &sceletus, matrices, &locatio, solum, ctx,
 *       in_solo, dt);
 */
#ifndef PEDES_H
#define PEDES_H

/* <aedilis corpus="lib/pedes.c"/> */

#include "latina.h"
#include "sceletus.h"
#include "stereometria.h"

/* altitudo soli in (x, z) mundi. @gradatim: VERUM: superficies ipsa,
 * abrupta; FALSUM: lenis. FALSUM redditur ubi solum nullum est */
nomen b32 (*PedesSolum) (
    vacuum* ctx,
       f32  x,
       f32  z,
       b32  gradatim,
       f32* y);

nomen structura {
                   f32 y;            /* soli sub pede, mundi */
                   f32 x;
                   f32 z;
                   f32 error;        /* saltus nondum absumptus */
                   f32 scalae;       /* 0 clivus .. 1 gradus */
    StereometriaVector normalis;     /* mundi */
} PedesPes;

nomen structura {
         b32 notum;                  /* status prior valet */
         f32 pondus;                 /* 0 positura ipsa .. 1 aptata */
         f32 x;                      /* figurae, quadro priore */
         f32 y;
         f32 z;
         f32 pelvis;                 /* planities corporis, mundi */
    PedesPes pes[SCELETUS_LATERA];
} Pedes;

vacuum
pedes_initiare (
    Pedes* p);

/* @matrices in loco mutantur. @locatio: figura in mundum, erecta;
 * planities eius y 0 figurae. @in_solo: FALSUM (saltus, natatio,
 * scansio) positura paulatim ut data est redit. @dt secundae; 0:
 * status idem. Redde: VERUM si aliquid mutatum est */
b32
pedes_aptare (
                       Pedes* p,
           constans Sceletus* s,
          StereometriaMatrix* matrices,
 constans StereometriaMatrix* locatio,
                  PedesSolum  solum,
                      vacuum* ctx,
                         b32  in_solo,
                         f32  dt);

#endif /* PEDES_H */
