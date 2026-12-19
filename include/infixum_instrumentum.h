/* infixum_instrumentum.h - quae bin/ferramenta infigere AGIT: octetos
 * ut corpus seriei C scribit, ut plagula in binarium infigatur.
 *
 *   bin/ferramenta infigere < norma.canon
 *
 * CUR: decem generatores (tools/..._infigere.sh) eandem lineam 'od |
 * awk' quisque suam ferebant, et od BSD aliter finit ac od GNU.
 *
 * FORMA (commissa in plagulis generatis - octetus unus mutatus omnes
 * mutat): XVI octeti per lineam, quisque " 0xHH," parvis litteris, post
 * tria spatia; deinde linea finalis trium spatiorum solorum, etiam si
 * introitus vacuus est. Declaratio et unci a vocatore scribuntur. */
#ifndef INFIXUM_INSTRUMENTUM_H
#define INFIXUM_INSTRUMENTUM_H

/* <aedilis corpus="lib/infixum_instrumentum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"

/* introitus maximus: exitus (circa VII octeti pro octeto) in mensuram
 * chordae caperetur oportet */
#define INFIXUM_INTROITUS_MAXIMUS  ((i32)(DXII * MXXIV * MXXIV))

/* FALSUM si introitus nimis magnus est aut memoria deest */
b32
infixum_instrumentum_octeti (
     chorda  introitus,
     chorda* exitus,
    Piscina* piscina);

#endif /* INFIXUM_INSTRUMENTUM_H */
