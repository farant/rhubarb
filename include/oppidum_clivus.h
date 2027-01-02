/* oppidum_clivus.h - CLIVUS PROBATIONIS: collis tofi in quo oppidum
 * stet (oppidum.h), numeris integris
 *
 * Collis inaequalis ad vallem spectat: tuber in summo (turris), post
 * id sella et mons; clivus circa XXVI gradus XC unitatum, deinde
 * rupes ora flexuosa ad imum vallis cum rivo. Lateri uni (ex semine)
 * HUMERUS adest, quo semita ducit, et inter eum et oppidum fossa; ex
 * altero latere rupes in clivum evanescit: ibi via carraria ascendit.
 * Trans vallem collis lenis, unde oppidum totum videtur.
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
