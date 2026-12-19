/*
 * windows_imago.h - imago ex DIB (CF_DIB), forma clipboard Windows
 *
 * Pars PURA corporis lib/clipboard_platform_windows.c: octeti intrant,
 * imago RGBA exit, nullum caput Windows - in omni systemate probatur.
 *
 * DIB = caput (XL octeti aut plus), larvae colorum si capiti XL
 * octetorum BI_BITFIELDS adest, tabula colorum, pixela. Versus ab imo
 * sursum, nisi altitudo negativa est; quisque ad IV octetos impletus.
 * Admittuntur I, IV, VIII, XVI, XXIV, XXXII biti per pixelum sine
 * compressione; RLE, JPEG, PNG intus recusantur.
 *
 * OPACA SEMPER: octetus quartus in CF_DIB indefinitus est (saepe
 * ZEPHYRUM, unde imago invisibilis fieret). Translucens per formam
 * "PNG" venit, quam corpus prius quaerit.
 */

#ifndef WINDOWS_IMAGO_H
#define WINDOWS_IMAGO_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */

#include "latina.h"
#include "piscina.h"
#include "imago.h"

/* Datis non fiditur: mensurae ante lectionem probantur.
 *
 * Redde: successus FALSUM cum errore nominato si DIB pravum aut non
 *        admissum est */
ImagoFructus
windows_imaginem_legere (
    constans i8* datum,
            i32  mensura,
        Piscina* piscina);

#endif /* WINDOWS_IMAGO_H */
