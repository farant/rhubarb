/* <aedilis corpus="lib/aliger_vocatio.c"/> */
/* aliger_vocatio.h - MACHINA VOCATA (aliger.h) sine sessore ad personam
 * venit: per solum volvitur, aut, ubi volvi non potest, alis allabitur
 *
 * Meta iuxta personam est, primum post tergum, deinde ad latera: siccum
 * et fere planum; si nihil siccum est, etiam aqua. Machina a tergo
 * venit (@unde: gradus, quo e persona eatur ad locum unde veniat; post
 * oculum, ne nascens videatur). Quae iam prope stat, inde ipsa venit.
 *
 * Persona interim ambulat: meta eam sequitur. Volvens quae haeret
 * (murus, aqua, praeceps) surgit et allabitur; adventus ergo semper
 * finem habet.
 *
 * USUS:
 *   si (aliger_vocationem_incipere(&v, &a, stat, &campus, x, y, z,
 *           facies, unde)) ...
 *   quoque gradu: aliger_vocationem_gradi(&v, &a, &campus, x, y, z,
 *       dt);     (v.modus QUIETA: advenit)
 */

#ifndef ALIGER_VOCATIO_H
#define ALIGER_VOCATIO_H

#include "latina.h"
#include "aliger.h"

nomen enumeratio {
    ALIGER_VOCATIO_QUIETA = ZEPHYRUM,
    ALIGER_VOCATIO_VOLVITUR,
    ALIGER_VOCATIO_LABITUR
} AligerVocatioModus;

nomen structura {
    AligerVocatioModus modus;
                   f32 meta_x;
                   f32 meta_y;
                   f32 meta_z;
                   f32 meta_facies;
                   f32 ancora_x;     /* ubi persona erat cum meta
                                      * electa est */
                   f32 ancora_z;
                   f32 tempus;       /* secundae modi */
                   b32 advenit;      /* signum gradus ultimi */
} AligerVocatio;

/* @a machina; @stat: iam in mundo est. FALSUM: circa personam locus
 * nullus; tunc @a intacta manet */
b32
aliger_vocationem_incipere (
            AligerVocatio* v,
                   Aliger* a,
                      b32  stat,
    constans AligerCampus* campus,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  facies,
                      f32  unde);

/* Redde: adhuc venit */
b32
aliger_vocationem_gradi (
            AligerVocatio* v,
                   Aliger* a,
    constans AligerCampus* campus,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  secundae);

/* machina ubi est manet; in aere: FALSUM, venire pergit */
b32
aliger_vocationem_finire (
    AligerVocatio* v,
           Aliger* a);

#endif /* ALIGER_VOCATIO_H */
