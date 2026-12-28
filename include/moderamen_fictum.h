/*
 * moderamen_fictum.h - MODERAMEN FICTUM: notitiae moderaminis ex textu,
 * sine manu et sine machina
 *
 * Series textualis dicit quid baculi et bullae quamdiu agant; vocans
 * quoque quadro tempus ludi dat et notitiam accipit, quam per viam
 * eandem ac moderaminis veri tradit. Ludus ergo sine homine probatur,
 * et cum passu fixo (passus_fixus.h) cursus iterum idem est.
 *
 * SERIES: segmenta signo ';' divisa, quodque
 *     "sx sy dx dy bullae secundae"
 * baculus sinister (sx sy) et dexter (dx dy) in [-1, 1], dextrorsum et
 * sursum positiva; bullae in hexadecimali (bit k = ModeramenBulla k);
 * secundae: quamdiu segmentum tenet. Segmentum pravum seriem ibi finit.
 * Post finem moderamen conexum manet, baculis mediis, nulla bulla.
 *
 * Bibliotheca horologium non legit et ludum non novit.
 *
 * USUS:
 *   dextrorsum II secundas, deinde bulla 0 per dimidiam:
 *   moderamen_fictum_ponere(&f, "1 0 0 0 0 2;0 0 0 0 1 0.5");
 *   quoque quadro:
 *     si (moderamen_fictum_legere(&f, nunc, &notitia))
 *         ligamina_notitiam_accipere(&l, &notitia);
 */

#ifndef MODERAMEN_FICTUM_H
#define MODERAMEN_FICTUM_H

/* <aedilis corpus="lib/moderamen_fictum.c"/> */

#include "latina.h"
#include "moderamen.h"

/* quot quadris moderamen_fictum_orbis orbem perficit */
#define MODERAMEN_FICTUM_ORBIS   CC

/* campi interni. Structura nullata: series nulla */
nomen structura {
    constans character* series;     /* vocantis; vivat dum legitur */
                   b32  conexum;    /* notitia prima iam data */
                   s64  initium;    /* ms lectionis primae */
} ModeramenFictum;

/* seriem (aut NIHIL) ponere; tempus eius a lectione proxima currit */
vacuum
moderamen_fictum_ponere (
        ModeramenFictum* fictum,
     constans character* series);

/* Notitia ad tempus @nunc (ms): prima CONEXA est, ceterae MUTATAE,
 * omni quadro etiam si nihil mutatum est (lusor mutationes solas
 * sentit). FALSUM (et notitia intacta) si series nulla est */
b32
moderamen_fictum_legere (
     ModeramenFictum* fictum,
                 s64  nunc,
    ModeramenNotitia* notitia);

/* sine serie: baculus sinister plenus qui in orbem it, quadro @quadrum
 * (ab 0; quadro 0 notitia CONEXA est) */
vacuum
moderamen_fictum_orbis (
                 i32  quadrum,
    ModeramenNotitia* notitia);

#endif /* MODERAMEN_FICTUM_H */
