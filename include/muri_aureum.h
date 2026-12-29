/*
 * muri_aureum.h - murum aureum officinae castellorum legere
 *
 * MURUS AUREUS est filum textus ab officina JavaScript scriptum
 * (exemplaria/castella/aurea/, forma in exemplaria/castella/README.md):
 * murus paratus (loci, genera, status primus, robur) et quod post
 * quamque ex sedecim aetatibus exspectatur. Probationes et instrumenta
 * eo utuntur ut regulas bibliothecae cum officina conferant.
 */

#ifndef MURI_AUREUM_H
#define MURI_AUREUM_H

/* <aedilis corpus="lib/muri_aureum.c"/> */

#include "latina.h"
#include "muri.h"
#include "piscina.h"

/* quod filum de una aetate dicit */
nomen structura {
    i32 stantes;
    i32 lapsae;
    i32 ablatae;
    i32 digestum;       /* muri_digestum */
} MuriAureumAetas;

nomen structura {
              Murus* murus;     /* paratus, aetas -I */
    MuriAureumAetas  aetates[MURI_AETATES + I];
                s32  aetates_numerus;
                 i8* imago[II]; /* status toti ad aetates VIII, XVI */
                s32  roboris_numerus;
} MuriAureum;

/*
 * muri_aureum_legere - filum legere et murum parare
 *
 * Redde: FALSUM si argumentum NIHIL, filum deest aut mancum est, aut
 *        memoria deficit
 */
b32
muri_aureum_legere (
               Piscina* piscina,
    constans character* via,
            MuriAureum* aureum);

#endif /* MURI_AUREUM_H */
