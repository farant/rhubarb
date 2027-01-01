/* heros_gestus.h - gestum unum in plagulam figurae scribere
 *
 * Plagula (heros_descriptio.h) ab homine scribitur: tantum elementum
 * <gestus titulus="..."> ponitur, mutatur aut tollitur, cetera (notae
 * hominis, spatia, fines linearum) octetum pro octeto manent.
 *
 *   textus = heros_gestum_scribere(textus, "attack_1", notae, n,
 *       piscina);
 */
#ifndef HEROS_GESTUS_H
#define HEROS_GESTUS_H

/* <aedilis corpus="lib/heros_gestus.c"/> */

#include "latina.h"
#include "chorda.h"
#include "heros_mores.h"
#include "piscina.h"

/* @notae: partis eiusdem contiguae, tempore crescentes; @numerus 0:
 * gestus tollitur. Vacua: textus figura non est aut memoria deest */
chorda
heros_gestum_scribere (
                chorda  textus,
    constans character* titulus,
    constans HerosNota* notae,
                   i32  numerus,
               Piscina* piscina);

#endif /* HEROS_GESTUS_H */
