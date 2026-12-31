/* motus_acta.h - ACTA MOTUS: motus quilibet per quadra aequa scriptus,
 * et quid pedes interim agant
 *
 * Motus undecumque venit: cyclus statuae, scansor, positura quam ludus
 * ex pluribus miscuit. Actis scriptis idem iudex (motus_iudex.h) et
 * eadem charta (motus_charta.h) omnes legunt.
 *
 * PEDES: planta solum tangit cum fere in y 0 est. In cyclo qui in loco
 * manet (gressus) solum ipsum retro currit: velocitas eius ex pedibus
 * stantibus aestimatur (medium eorum), LAPSUS est quod pes ab ea
 * discedit. Sic nemo dicere debet quam cito figura ambulet.
 *
 * USUS:
 *   motus_acta_ex_cyclo(&a, &sceletus, cyclus, titulus, natura, piscina)
 * aut quadratim:
 *   motus_acta_parare(&a, &sceletus, "climb", natura, 1/60, CCC, piscina);
 *   motus_acta_addere(&a, matrices);    quoque quadro
 *   motus_acta_finire(&a, piscina);
 */
#ifndef MOTUS_ACTA_H
#define MOTUS_ACTA_H

/* <aedilis corpus="lib/motus_acta.c"/> */

#include "latina.h"
#include "piscina.h"
#include "sceletus.h"
#include "statua.h"
#include "stereometria.h"

#define MOTUS_FREQUENTIA   60.0f

/* natura motus */
#define MOTUS_CIRCULUS     I     /* finis initium tangit */
#define MOTUS_SOLUM        II    /* in terra (y 0) geritur: pedes ibi
                                  * iudicantur. Non: natat, scandit,
                                  * cadit, volat */
#define MOTUS_ITER         IV    /* solum sub pedibus currit (gressus);
                                  * aliter stat */

nomen structura {
                        b32 tangit[SCELETUS_LATERA];
         StereometriaVector soleae[SCELETUS_LATERA];  /* locus tactus */
         StereometriaVector velocitas[SCELETUS_LATERA]; /* plantae
                             * tangentis, contra figuram */
                        f32 lapsus[SCELETUS_LATERA];  /* via ab initio
                             * tactus contra solum currens */
} MotusTactus;

nomen structura {
             constans Sceletus* sceletus;
            constans character* titulus;
                           i32  natura;
                           f32  intervallum;    /* secundae */
                           i32  quadra;
                           i32  capacitas;
            StereometriaMatrix* matrices;       /* quadra * nodorum */
               SceletusHabitus* habitus;        /* quadra */
                   MotusTactus* tactus;         /* quadra */
            StereometriaVector  solum;          /* velocitas soli; y 0 */
} MotusActa;

/* natura ex titulo: "walk" circulus in terra, "climb" circulus sine
 * terra, "attack_1" in terra semel. Titulus ignotus: in terra, semel */
i32
motus_naturam_coniicere (
    chorda titulus);

/* FALSUM: memoria deest */
b32
motus_acta_parare (
              MotusActa* a,
      constans Sceletus* sceletus,
     constans character* titulus,
                    i32  natura,
                    f32  intervallum,
                    i32  capacitas,
                Piscina* piscina);

/* FALSUM: acta plena */
b32
motus_acta_addere (
                      MotusActa* a,
    constans StereometriaMatrix* matrices);

/* habitus, tactus, solum computat; post hoc nihil addendum */
b32
motus_acta_finire (
    MotusActa* a,
      Piscina* piscina);

/* omnia supra, ex cyclo statuae sceleti */
b32
motus_acta_ex_cyclo (
              MotusActa* a,
      constans Sceletus* sceletus,
                    s32  cyclus,
     constans character* titulus,
                    i32  natura,
                Piscina* piscina);

constans StereometriaMatrix*
motus_acta_quadrum (
    constans MotusActa* a,
                   i32  quadrum);

#endif /* MOTUS_ACTA_H */
