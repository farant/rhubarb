/* heros_motus.h - motus heroum: cycli omnes quos ludi petunt
 *
 * Habitus ex PAUCIS scribuntur: pelvis, truncus, caput, manus et pedes
 * ut METAE. Cubitus et genua ex metis computantur (membrum_flexum.h).
 * Cauda, sarcina, saccus, laciniae, focale, aures non scribuntur: ut
 * pendula post corpus trahuntur.
 *
 * USUS:
 *   heros_motus_addere(statua, piscina);
 *   ... statua_positura(statua, heros_cyclus(...), tempus, matrices);
 */
#ifndef HEROS_MOTUS_H
#define HEROS_MOTUS_H

/* <aedilis corpus="lib/heros_motus.c"/> */

#include "latina.h"
#include "heros_mores.h"
#include "piscina.h"
#include "statua.h"

/* cyclos in statuam (heros.h) scribit, cum titulis quos mundus_forma,
 * harena_pictura, ambulator_pugna_pictura quaerunt. FALSUM: memoria
 * deest */
b32
heros_motus_addere (
     Statua* statua,
    Piscina* piscina);

/* idem veste ampla: manus demissae extra vestem manent, cuius dimidia
 * latitudo ad coxas latus_vestis est (unitates fabricae; 0 = nulla) */
b32
heros_motus_vestiti_addere (
     Statua* statua,
        f32  latus_vestis,
    Piscina* piscina);

/* idem ingenio et gestibus propriis (heros_mores.h); NIHIL: communes */
b32
heros_motus_morati_addere (
                  Statua* statua,
                     f32  latus_vestis,
     constans HerosMores* mores,
    constans HerosGestus* gestus,
                     i32  gestuum,
                 Piscina* piscina);

/* idem; otia post cyclos communes adduntur */
b32
heros_motus_otiosi_addere (
                  Statua* statua,
                     f32  latus_vestis,
     constans HerosMores* mores,
    constans HerosGestus* gestus,
                     i32  gestuum,
     constans HerosOtium* otia,
                     i32  otiorum,
                 Piscina* piscina);

/* secundae cycli communis; -1: nullus ita vocatur */
f32
heros_motus_duratio (
    constans character* titulus);

/* unde pars cycli communis habitum suum sumat: notae eius, tempore
 * crescentes. Cyclus ex lege (walk, run) per partes octavas legitur.
 * @statua: rutabulum gerit? suos ictus habet. Redde numerum; 0: cyclus
 * ignotus. @capacitas ad minimum XII */
i32
heros_motus_notas_legere (
       constans Statua* statua,
    constans character* titulus,
                   i32  pars,
             HerosNota* exitus,
                   i32  capacitas);

/* latera permutantur, postquam notae lectae sunt (wall_shuffle_right ...) */
b32
heros_motus_speculum (
    constans character* titulus);

/* momentum ictus cycli, secundae; -1 = nullum */
f32
heros_motus_ictus (
    constans Statua* statua,
                s32  cyclus);

#endif /* HEROS_MOTUS_H */
