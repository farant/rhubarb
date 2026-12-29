/* asseclae_effectus.h - EFFECTUS ASSECLARUM: quid comites modo
 * fecerint, oculis patens
 *
 *   ICTUS     cuique formae suus: simplici folia, SPINAE stella
 *             aculeorum, BOLETO sporae, FLORI petala.
 *   NUBES     anulus purpureus a petito ad marginem ipsum ictus
 *             currit, sporae cum eo volant: quidquid intra est, tactum
 *             est.
 *   SANATIO   lumina viridia a flore ad ducem volant; ubi veniunt,
 *             anulus circa eum surgit, cruces ascendunt, petala
 *             gyrant.
 *
 * Eventus in Asseclae ipsis servantur (asseclae.h). Hic nihil servatur
 * nisi formae: pictura ex eventu et aetate eius tota computatur, ergo
 * idem gradus eandem picturam dat.
 *
 * USUS:
 *   (vacuum)asseclae_effectus_struere(&e, piscina);
 *   quoque quadro:
 *       asseclae_effectus_locare(&e, index, &asseclae, NIHIL, 1.0f,
 *           ad_oculum);
 */
#ifndef ASSECLAE_EFFECTUS_H
#define ASSECLAE_EFFECTUS_H

/* <aedilis corpus="lib/asseclae_effectus.c"/> */

#include "latina.h"
#include "asseclae.h"
#include "forma_locanda.h"
#include "piscina.h"
#include "statua_locatae.h"

nomen enumeratio {
    ASSECLAE_FRUSTUM_FOLIUM = ZEPHYRUM,
    ASSECLAE_FRUSTUM_ACULEUS,
    ASSECLAE_FRUSTUM_NEBULA,         /* purpurea, obscurior */
    ASSECLAE_FRUSTUM_NEBULA_CLARA,
    ASSECLAE_FRUSTUM_SPORA,
    ASSECLAE_FRUSTUM_PETALUM,
    ASSECLAE_FRUSTUM_CRUX,
    ASSECLAE_FRUSTUM_LUMEN,          /* viride */
    ASSECLAE_FRUSTUM_FULGOR,         /* albus */
    ASSECLAE_FRUSTUM_LIMES,          /* pars anuli purpurei */
    ASSECLAE_FRUSTUM_LIMES_VIRIDIS,
    ASSECLAE_FRUSTA
} AsseclaeFrustum;

nomen structura {
    FormaLocanda formae[ASSECLAE_FRUSTA];     /* mensura fere I */
} AsseclaeEffectus;

/* FALSUM: memoria deest */
b32
asseclae_effectus_struere (
    AsseclaeEffectus* effectus,
             Piscina* piscina);

/* @priores: ante gradum ultimum, aut NIHIL; @pars: 0 .. 1 inter eos;
 * @ad_oculum: angulus circa y quo +z oculum spectat. Redde: quot
 * frusta addita */
i32
asseclae_effectus_locare (
    constans AsseclaeEffectus* effectus,
                StatuaLocatae* index,
            constans Asseclae* asseclae,
            constans Asseclae* priores,
                          f32  pars,
                          f32  ad_oculum);

#endif /* ASSECLAE_EFFECTUS_H */
