/* artus.h - ARTUS: manum ad rem, pedem ad solum, oculos ad metam
 *
 * Positura undecumque data corrigitur, matrices in loco: membrum ad
 * punctum tenditur, ossa longitudinem suam EXACTE servant, cubitus et
 * genu in eandem partem spectant ac ante, flexio et cervix fines
 * sceleti (sceletus_fines) non excedunt. Sola pictura.
 *
 * @pondus: 0 positura manet, 1 meta tota; paulatim augendum, ne manus
 * saliat.
 *
 * ORDO in quadro: positura, artus_solo_aptare, artus_spectare,
 * artus_bracchium_tendere, postremo pendula_agere (pendula.h).
 *
 * USUS:
 *   artus_bracchium_tendere(&s, matrices, 0, ansa, 1.0f);
 *   artus_spectare(&s, matrices, vultus, 0.8f);
 */
#ifndef ARTUS_H
#define ARTUS_H

/* <aedilis corpus="lib/artus.c"/> */

#include "latina.h"
#include "sceletus.h"
#include "stereometria.h"

/* articulum manus (carpum) lateris @latus ad @metam. VERUM: attingit;
 * FALSUM: manus in via ad eam est, aut bracchium deest */
b32
artus_bracchium_tendere (
       constans Sceletus* s,
      StereometriaMatrix* matrices,
                     i32  latus,
      StereometriaVector  meta,
                     f32  pondus);

/* talum ad @metam; planta directionem suam servat. Crus sine genu
 * solum vertitur, non attingit nisi forte */
b32
artus_crus_ponere (
       constans Sceletus* s,
      StereometriaMatrix* matrices,
                     i32  latus,
      StereometriaVector  meta,
                     f32  pondus);

/* figura in solo inaequali: @altitudines soli sub pede quoque (supra
 * y 0 positurae), @normales eius aut NIHIL. Corpus ad pedem humiliorem
 * descendit, alterum genu flectitur, plantae solo se aptant */
vacuum
artus_solo_aptare (
               constans Sceletus* s,
              StereometriaMatrix* matrices,
                    constans f32* altitudines,
     constans StereometriaVector* normales,
                             f32  pondus);

/* idem, sed vocans dicit quantum corpus descendat (@descensus, sursum
 * positivum): ita corpus lenius quam pedes moveri potest */
vacuum
artus_pedes_ponere (
               constans Sceletus* s,
              StereometriaMatrix* matrices,
                    constans f32* altitudines,
                             f32  descensus,
     constans StereometriaVector* normales,
                             f32  pondus);

/* os cum omnibus quae ab eo pendent circa articulum suum vertit; @q in
 * spatio matricum */
vacuum
artus_os_vertere (
         constans Sceletus* s,
        StereometriaMatrix* matrices,
                       i32  os,
     StereometriaQuaternio  q);

/* caput ad @metam vertitur, quantum cervix sinit. VERUM: recta in eam
 * spectat */
b32
artus_spectare (
       constans Sceletus* s,
      StereometriaMatrix* matrices,
      StereometriaVector  meta,
                     f32  pondus);

/* STARE: pelvis eo movetur ubi medium ponderis supra pedes stantes est,
 * pedes loco manent, corpus si opus est descendit. Pes stat qui imus
 * est aut paene; crus elatum onus addit, sustinet nihil. Post ceteras
 * mutationes vocandum, ante pendula. VERUM: pondus pedes premit */
b32
artus_libram_tenere (
     constans Sceletus* s,
    StereometriaMatrix* matrices,
                   f32  pondus);

#endif /* ARTUS_H */
