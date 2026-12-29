/* vorago_fenestra.h - INITUS VORAGINIS: index actionum et fenestra
 * cum pictrice (proscaenium.h, ligamina.h) */

#ifndef VORAGO_FENESTRA_H
#define VORAGO_FENESTRA_H

/* <aedilis corpus="lib/vorago_fenestra.c"/> */

#include "latina.h"
#include "ligamina.h"
#include "piscina.h"
#include "proscaenium.h"
#include "vorago_ludus.h"

nomen enumeratio {
    VORAGO_ACTIO_DEXTRORSUM = ZEPHYRUM,
    VORAGO_ACTIO_SINISTRORSUM,
    VORAGO_ACTIO_SURSUM,
    VORAGO_ACTIO_DEORSUM,
    VORAGO_ACTIO_PAUSA,
    VORAGO_ACTIO_ITERUM,
    VORAGO_ACTIO_ELIGE,          /* post finem: iterum */
    VORAGO_ACTIO_EXI,
    VORAGO_ACTIONES
} VoragoActio;

nomen structura {
    Proscaenium pro;
       Ligamina ligamina;
            b32 focus_amissus;   /* ab ultima lectione */
            b32 initus;          /* FALSUM: claves negleguntur */
} VoragoFenestra;

/* @occulta: fenestra non monstratur et imago mensuram datam exacte
 * habet. FALSUM si fenestra aut pictrix non aperitur */
b32
vorago_fenestra_aperire (
        VoragoFenestra* f,
               Piscina* piscina,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   b32  occulta,
                   b32  initus);

/* eventus haurire. FALSUM si fenestra clauditur */
b32
vorago_fenestra_curare (
    VoragoFenestra* f);

/* claves et crux plene, baculus gradatim */
VoragoVoluntas
vorago_fenestra_voluntas (
    constans VoragoFenestra* f);

#endif /* VORAGO_FENESTRA_H */
