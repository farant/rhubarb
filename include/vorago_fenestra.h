/* vorago_fenestra.h - INITUS VORAGINIS: index actionum et fenestra
 * cum pictrice (proscaenium.h, ligamina.h) */

#ifndef VORAGO_FENESTRA_H
#define VORAGO_FENESTRA_H

/* <aedilis corpus="lib/vorago_fenestra.c"/> */

#include "latina.h"
#include "baculus_digiti.h"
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
    VORAGO_ACTIO_UMBRA,          /* videatur aut non */
    VORAGO_ACTIO_SONUS,          /* tacet aut sonat */
    VORAGO_ACTIO_ELIGE,          /* iacit; in tabella: bulla */
    /* baculus in tabellis: cruce et clavibus additur */
    VORAGO_ACTIO_BACULUS_DEXTRORSUM,
    VORAGO_ACTIO_BACULUS_SINISTRORSUM,
    VORAGO_ACTIO_BACULUS_SURSUM,
    VORAGO_ACTIO_BACULUS_DEORSUM,
    VORAGO_ACTIO_EXI,
    VORAGO_ACTIONES
} VoragoActio;

nomen structura {
    Proscaenium pro;
       Ligamina ligamina;
            b32 focus_amissus;   /* ab ultima lectione */
            b32 initus;          /* FALSUM: claves negleguntur */
            b32 pressum;         /* mus sinister aut digitus */
            b32 solutum;
            f32 pressum_x;       /* partes fenestrae, 0 .. 1 */
            f32 pressum_y;
            f32 solutum_x;
            f32 solutum_y;
  BaculusDigiti digiti[II];      /* prior regit, alter pulsat */
            b32 pulsus;          /* digitus breviter tetigit */
            b32 digito_regitur;  /* ultimus initus digitus fuit */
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

/* cursor tabellae: -1, 0, 1 ex ictibus novis (semper hauriuntur) */
vacuum
vorago_fenestra_passus (
    VoragoFenestra* f,
               s32* dextrorsum,
               s32* deorsum);

/* claves et crux plene, baculus et digitus gradatim */
VoragoVoluntas
vorago_fenestra_voluntas (
    constans VoragoFenestra* f);

#endif /* VORAGO_FENESTRA_H */
