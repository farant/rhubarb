/* moderamen_tactile_pictura.h - quomodo moderamen in vitro videatur
 *
 * Bullae et baculus super picturam ludi, semipellucida, in situ quem
 * moderamen_tactile.h novit. Bulla quaeque semel pingitur (lamina.h) et
 * postea rectangulum solum est: tabula aut mensura fenestrae mutata
 * eas renovat. Bulla pressa lucet.
 *
 * USUS: initiare semel; pingere quoque quadro post omnia cetera, ante
 * pictrix_praesentare; solvere ante pictricem.
 */

#ifndef MODERAMEN_TACTILE_PICTURA_H
#define MODERAMEN_TACTILE_PICTURA_H

/* <aedilis corpus="lib/moderamen_tactile_pictura.c"/> */

#include "latina.h"
#include "lamina.h"
#include "moderamen_tactile.h"
#include "pictrix.h"
#include "piscina.h"

/* ubi baculus exspectat dum nemo tangit: puncta a sinistra, ab imo */
#define TACTILE_BACULI_X  150.0f
#define TACTILE_BACULI_Y  115.0f

nomen structura {
                            Lamina  fons;       /* umbrator communis */
                            Lamina  solutae[MODERAMEN_TACTILE_BULLAE];
                            Lamina  pressae[MODERAMEN_TACTILE_BULLAE];
                            Lamina  anulus;
                            Lamina  globus;
    constans ModeramenTactileBulla* bullae;     /* quae pictae sunt */
                               i32  numerus;
                               i32  latitudo;   /* machinae pixela */
                               i32  altitudo;
                               b32  parata;
} ModeramenTactilePictura;

b32
moderamen_tactile_picturam_initiare (
    ModeramenTactilePictura* p,
                    Pictrix* pictrix);

vacuum
moderamen_tactile_picturam_solvere (
    ModeramenTactilePictura* p);

/* @latitudo, @altitudo: fenestrae puncta. @officina: notatur et
 * reficitur */
vacuum
moderamen_tactile_picturam_pingere (
     ModeramenTactilePictura* p,
    constans ModeramenTactile* m,
                         i32  latitudo,
                         i32  altitudo,
                     Piscina* officina);

#endif /* MODERAMEN_TACTILE_PICTURA_H */
