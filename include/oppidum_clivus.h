/* oppidum_clivus.h - CLIVUS PROBATIONIS: collis tofi in quo oppidum
 * stet (oppidum.h), numeris integris
 *
 * Nasus collis ad vallem spectat: tuber in summo (turris), clivus
 * dimidius (XXVI gradus) XC unitatum, deinde rupes recta ad imum
 * vallis cum rivo. Rupes ad latera in clivum evanescit: ibi via
 * carraria ascendit. Trans vallem collis lenis, unde oppidum totum
 * videtur.
 *
 * Cur mundus proprius: in ceteris locis tofi (terrenum_tofi_loca.h)
 * petra aut plana aut recta est; clivus medius SUPRA rupem deest.
 */
#ifndef OPPIDUM_CLIVUS_H
#define OPPIDUM_CLIVUS_H

/* <aedilis corpus="lib/oppidum_clivus.c"/> */

#include "latina.h"

nomen structura {
    i32 semen;
} OppidumClivus;

/* altitudo supra aquam vallis, in partibus OPPIDUM_UNITATIS; datum:
 * OppidumClivus (forma OppidumAltitudo) */
s32
oppidum_clivi_altitudo (
    constans vacuum* datum,
                s32  x,
                s32  z);

/* quam longe deorsum punctum iaceat: circa 0 ad turrim, XCIV ad oram
 * rupis, CXX ad rivum */
s32
oppidum_clivi_descensus (
    constans OppidumClivus* clivus,
                       s32  x,
                       s32  z);

#endif /* OPPIDUM_CLIVUS_H */
