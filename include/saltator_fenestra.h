/* saltator_fenestra.h - FENESTRA et INITUS ludi sine compage: fenestra,
 * pictrix, claves, moderamen, praesentatio
 *
 * EXEMPLAR GRADUS V consilii Ginger Ale: nihil hic de saltu scit
 * praeter indicem actionum; quod ludis duobus commune invenietur in
 * nucleum ibit. Impedimenta: project-specs/saltator-impedimenta.md.
 *
 * ACTIONES: tabula una claves et bullas ad actiones ligat. Actio
 * TENETUR dum ligamen ullum eius tenetur; ICTUS manet donec legitur,
 * ergo ictus brevior quadro non perit. Baculus sinister ut directio.
 * Focus amissus omnia liberat, et moderamen sine foco tacet.
 */
#ifndef SALTATOR_FENESTRA_H
#define SALTATOR_FENESTRA_H

/* <aedilis corpus="lib/saltator_fenestra.c"/> */

#include "latina.h"
#include "fenestra.h"
#include "moderamen_fons.h"
#include "moderamen_introitus.h"
#include "moderamen_lusor.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen enumeratio {
    SALTATOR_ACTIO_DEXTRORSUM = ZEPHYRUM,
    SALTATOR_ACTIO_SINISTRORSUM,
    SALTATOR_ACTIO_DEORSUM,
    SALTATOR_ACTIO_SALTUS,
    SALTATOR_ACTIO_PAUSA,
    SALTATOR_ACTIO_ITERUM,
    SALTATOR_ACTIO_EXI,
    SALTATOR_ACTIONES
} SaltatorActio;

#define SALTATOR_LIGAMINA_MAXIMA  XXXII

nomen structura {
          Fenestra* fenestra;
           Pictrix* pictrix;
     StatuaPictrix* sp;
     StatuaLocatae* index;
         Moderamen  moderamen;
     ModeramenFons* fons;            /* NIHIL: sine moderamine */
    ModeramenLusor  lusor;
               b32  tentae[SALTATOR_LIGAMINA_MAXIMA];
               b32  ictus[SALTATOR_ACTIONES];
               b32  focus_amissus;   /* ab ultima lectione */
               b32  in_fronte;       /* focum habet: systema
                                      * moderamen etiam post alias
                                      * fenestras legit */
               b32  initus;          /* FALSUM: claves negleguntur */
} SaltatorFenestra;

/* @occulta: fenestra non monstratur et imago mensuram datam exacte
 * habet. @initus FALSUM: claves et moderamen negleguntur (cursus
 * certus). FALSUM si fenestra aut pictrix deest */
b32
saltator_fenestra_aperire (
      SaltatorFenestra* f,
               Piscina* piscina,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   b32  occulta,
                   b32  initus);

vacuum
saltator_fenestra_claudere (
    SaltatorFenestra* f);

/* eventus haurire. FALSUM si fenestra clauditur */
b32
saltator_fenestra_curare (
    SaltatorFenestra* f);

b32
saltator_fenestra_tenet (
    constans SaltatorFenestra* f,
                SaltatorActio  actio);

/* ictus ab ultima lectione? Lectio eum tollit */
b32
saltator_fenestra_ictum (
    SaltatorFenestra* f,
       SaltatorActio  actio);

/* -1 .. 1: claves et crux plene, baculus gradatim */
f32
saltator_fenestra_directio (
    constans SaltatorFenestra* f);

#endif /* SALTATOR_FENESTRA_H */
