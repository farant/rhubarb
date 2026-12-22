/*
 * genitor_scopulus.h - scopulus: genitor tertius familiae graniti
 * (granitum.h; documenti sectio 9.1)
 *
 * SCOPULUS est ACERVUS CELLULARUM campi iuncturarum
 * (granitum_iuncturae.h): latitudo x longitudo columnae, quaeque ad
 * altitudo crustas alta, et tempestas columnas ab oris deterit -
 * gradus, crepidines et columnae inde fiunt. Quaeque cellula saxum
 * est (genitor_saxum_cellulam): costae rotundatae sulcos iuncturarum
 * inter cellulas aperiunt, et textura cuiusque campum petrae in loco
 * suo refert, ergo granum per totum scopulum continuatur.
 *
 * Parametra propria:
 *
 *     latitudo    columnae secundum ordinem primum iuncturarum
 *     longitudo   et secundum alterum
 *     altitudo    crustae (cellulae sursum)
 *     erosio      0 moles plena .. 1 valde detrita: quantum columnae
 *                 deprimuntur, ab oris magis quam in medio
 *     rotunditas  cellularum (sulci iuncturarum); cellula apertior
 *                 magis rotundatur
 *     fracta      pars cellularum quae angulum fractum habent
 *     obliquitas  quantum facies cellularum flectuntur
 *     fragmenta   assulae costarum cuiusque cellulae
 *     sepultura   pars crustae imae sub humo
 *     tabula      latus texturae CUIUSQUE cellulae (0 .. 3)
 *
 * Semen locum acervi in petra eligit et columnas deterit. Cellulae
 * undique tectae non struuntur. Tempus anni neglegitur.
 */

#ifndef GENITOR_SCOPULUS_H
#define GENITOR_SCOPULUS_H

/* <aedilis corpus="lib/genitor_scopulus.c"/> */

#include "genitor.h"

#define GENITOR_SCOPULUS_LATUS_MAXIMUM  V

constans Genitor*
genitor_scopulus (vacuum);

/*
 * genitor_scopulus_columna - quot cellulas alta est columna (a, b)
 * scopuli, post tempestatem (0 = columna abest)
 *
 * @valores: series plena genitoris (familia, deinde propria)
 * @a, @b: 0 .. latitudo - 1, 0 .. longitudo - 1; extra: 0
 */
s32
genitor_scopulus_columna (
    constans f32* valores,
             i32  semen,
             s32  a,
             s32  b);

#endif /* GENITOR_SCOPULUS_H */
