/* heros_otia.h - otia communia: quid animal diu stans agat
 *
 * Tabula gestuum brevium (prospicit, pede pulsat, dormitat ...) quos
 * quaevis figura sumere potest: <otium genus="vulpes.prospicit"/>.
 * Figurae ludi ordinariae suos generis titulo habent. Notae ut in
 * HerosOtium (heros_mores.h).
 *
 *   otia = heros_otia_generis("vulpes", &numerus);
 */
#ifndef HEROS_OTIA_H
#define HEROS_OTIA_H

/* <aedilis corpus="lib/heros_otia.c"/> */

#include "latina.h"
#include "heros_mores.h"

/* "vulpes.prospicit"; NIHIL: ignotum */
constans HerosOtium*
heros_otium_invenire (
    constans character* titulus,
                   i32  longitudo);

/* omnia generis; NIHIL et 0: nulla */
constans HerosOtium*
heros_otia_generis (
    constans character* genus,
                   i32* numerus);

#endif /* HEROS_OTIA_H */
