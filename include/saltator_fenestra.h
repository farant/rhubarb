/* saltator_fenestra.h - INITUS saltatoris: index actionum eius et
 * eventus in proscaenio
 *
 * Fenestra, pictrix, moderamen: proscaenium. Claves et bullae:
 * ligamina. Hic manet quod ludi HUIUS est: quae actiones sint, quibus
 * clavibus, quid focus amissus faciat (vocator pausam ponit).
 */
#ifndef SALTATOR_FENESTRA_H
#define SALTATOR_FENESTRA_H

/* <aedilis corpus="lib/saltator_fenestra.c"/> */

#include "latina.h"
#include "ligamina.h"
#include "piscina.h"
#include "proscaenium.h"

nomen enumeratio {
    SALTATOR_ACTIO_DEXTRORSUM = ZEPHYRUM,
    SALTATOR_ACTIO_SINISTRORSUM,
    SALTATOR_ACTIO_DEORSUM,
    SALTATOR_ACTIO_SALTUS,
    SALTATOR_ACTIO_PAUSA,
    SALTATOR_ACTIO_ITERUM,
    SALTATOR_ACTIO_EXI,
    SALTATOR_ACTIO_SURSUM,       /* in indice loculorum */
    SALTATOR_ACTIO_ELIGE,
    SALTATOR_ACTIO_NEGA,         /* rogato: non */
    SALTATOR_ACTIO_LOCULUS_I,    /* tres continuae */
    SALTATOR_ACTIO_LOCULUS_II,
    SALTATOR_ACTIO_LOCULUS_III,
    SALTATOR_ACTIONES
} SaltatorActio;

nomen structura {
    Proscaenium pro;
       Ligamina ligamina;
            b32 focus_amissus;   /* ab ultima lectione */
            b32 initus;          /* FALSUM: claves negleguntur */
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

/* eventus haurire. FALSUM si fenestra clauditur */
b32
saltator_fenestra_curare (
    SaltatorFenestra* f);

/* -1 .. 1: claves et crux plene, baculus gradatim */
f32
saltator_fenestra_directio (
    constans SaltatorFenestra* f);

#endif /* SALTATOR_FENESTRA_H */
