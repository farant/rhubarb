/* <aedilis corpus="lib/circuli_nota.c"/> */
/* circuli_nota.h - quid persona in circulis undae optimum fecerit:
 * puncta seriei unius et catena longissima. Linea in servatis:
 * "1 PUNCTA CATENA" */

#ifndef CIRCULI_NOTA_H
#define CIRCULI_NOTA_H

#include "latina.h"
#include "chorda.h"

#define CIRCULI_NOTAE_LITTERAE  XLVIII  /* cum fine */

/* memset ZEPHYRUM: nihil adhuc */
nomen structura {
    s32 puncta;
    s32 catena;
} CirculiNota;

/* linea vacua aut laesa: nota nulla et FALSUM */
b32
circuli_notam_legere (
    CirculiNota* nota,
         chorda  linea);

/* nota nulla: linea vacua */
vacuum
circuli_notam_scribere (
    constans CirculiNota* nota,
               character  linea[CIRCULI_NOTAE_LITTERAE]);

#endif /* CIRCULI_NOTA_H */
