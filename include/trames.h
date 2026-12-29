/* trames.h - TRAMES: via cui turba per campum insistit, linea fracta
 * cum latitudine. Numeri soli: nec pugna, nec pictura
 *
 * ITER est distantia a puncto primo secundum viam: 0 .. longitudo.
 *
 * Status in structura est; sola + - * / et radix quadrata.
 *
 * USUS:
 *   Trames t;
 *   trames_incipere(&t, 2.5f);
 *   (vacuum)trames_addere(&t, 30.0f, 0.0f);
 *   (vacuum)trames_addere(&t, -30.0f, 4.0f);
 *   iter = trames_proximum(&t, x, z, &distantia);
 *   trames_locus(&t, iter + 3.0f, 0.5f, &x, &z);
 */
#ifndef TRAMES_H
#define TRAMES_H

/* <aedilis corpus="lib/trames.c"/> */

#include "latina.h"

#define TRAMES_PUNCTA  XVI

nomen structura {
    f32 x[TRAMES_PUNCTA];
    f32 z[TRAMES_PUNCTA];
    f32 iter[TRAMES_PUNCTA];     /* puncti a primo */
    i32 punctorum;
    f32 latitudo;                /* dimidia */
} Trames;

vacuum
trames_incipere (
    Trames* trames,
       f32  latitudo);

/* FALSUM: plena, aut punctum idem ac prius */
b32
trames_addere (
    Trames* trames,
       f32  x,
       f32  z);

f32
trames_longitudo (
    constans Trames* trames);

/* locus in @iter, ad fines coercito; @latus -1 .. 1 pars latitudinis,
 * + ad dextram euntis (x ad -z versus: +z) */
vacuum
trames_locus (
    constans Trames* trames,
                f32  iter,
                f32  latus,
                f32* x,
                f32* z);

/* iter puncti viae quod (@x, @z) proximum est. @distantia: a linea
 * media; NIHIL licet */
f32
trames_proximum (
    constans Trames* trames,
                f32  x,
                f32  z,
                f32* distantia);

/* index viae proximae ex @numerus; ZEPHYRUM si nulla */
i32
trames_eligere (
    constans Trames* tramites,
                i32  numerus,
                f32  x,
                f32  z);

#endif /* TRAMES_H */
