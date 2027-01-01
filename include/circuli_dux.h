/* <aedilis corpus="lib/circuli_dux.c"/> */
/* circuli_dux.h - quis circulos undae (circuli_undae.h) PER SE petat:
 * manus ad circulum proximum vertit, et ubi aurei stant onus incipit
 * et dimittit ubi umbra fecit
 *
 * Probationibus et pelliculis: ostendit viam vere vehi posse.
 *
 * USUS, gradu quoque ANTE unda_lusor_curare:
 *   circuli_dux_agere(&d, &c, &u, &l);
 */

#ifndef CIRCULI_DUX_H
#define CIRCULI_DUX_H

#include "latina.h"
#include "circuli_undae.h"

/* memset ZEPHYRUM: initium */
nomen structura {
    b32 sine_onere;     /* aureos neglegit */
    f32 mora;           /* secundae: circulo novo petendo tam sero
                         * vertitur, interim recta pergit */
    i32 petitus;        /* ordo circuli qui petitur, + I */
    f32 petendi_locus[III];   /* unda cum peti inciperet */
    b32 onerat;
    i32 saltus;         /* CirculiUndae.saltus iam actus */
    f32 propius;        /* minimum spatium a loco emissionis */
} CirculiDux;

/* @l: manus et bullam saltus scribit */
vacuum
circuli_dux_agere (
               CirculiDux* d,
    constans CirculiUndae* c,
       constans UndaLusor* u,
              MundusLusor* l);

#endif /* CIRCULI_DUX_H */
