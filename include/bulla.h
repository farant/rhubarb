/* bulla.h - bulla sermonis: capsa angulis rotundis cum cauda
 *
 * In imaginem RGBA, ut dictum.h, ab eodem atramento picta: orae molles,
 * eadem pixela in omni machina.
 */

#ifndef BULLA_H
#define BULLA_H

/* <aedilis corpus="lib/bulla.c"/> */

#include "latina.h"
#include "piscina.h"

nomen structura {
    s32 x;               /* angulus sinister summus capsae, pixela */
    s32 y;
    i32 latitudo;
    i32 altitudo;
    i32 radius;          /* angulorum */
    i32 crassitudo;      /* orae; ZEPHYRUM: sine ora */
    s32 cauda_x;         /* mucro caudae; cauda ab ora proxima (ima aut
                          * summa) exit, si mucro extra capsam est */
    s32 cauda_y;
    i32 color;           /* 0x00RRGGBB */
    i32 color_orae;
    i32 opacitas;        /* capsae, 0-255; ora semper opaca */
} Bulla;

/* FALSUM: capsa vacua aut nimis magna. piscina: temporaria */
b32
bulla_pingere (
    constans Bulla* b,
                i8* pixela,
               i32  latitudo,
               i32  altitudo,
           Piscina* piscina);

#endif /* BULLA_H */
