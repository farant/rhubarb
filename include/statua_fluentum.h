/*
 * statua_fluentum.h - AQUA FLUENS statuarum ut flumen
 *
 * Statua (lapsus genitus) aquam suam ut materiam fluentem fert
 * (StatuaMateria.fluens). Pictor lucis aquam ex TAENIIS pingit
 * (StatuaPictrixLux.fluminum_*), et nebulam ex FONTIBUS
 * (aspergo.h). Hic ex statuis locatis utrumque legitur: numeri puri,
 * copias vocans facit.
 *
 * LAPSUS ex reticulo ipso inveniuntur: triangula praerupta vicina
 * unum lapsum faciunt; versus fluxus ex normalibus eorum.
 */

#ifndef STATUA_FLUENTUM_H
#define STATUA_FLUENTUM_H

/* <aedilis corpus="lib/statua_fluentum.c"/> */

#include "latina.h"
#include "aspergo.h"
#include "piscina.h"
#include "statua_pictura.h"

/* f32 per verticem: forma STATUA_PICTRIX_FLUMINUM_GRESSUS */
#define STATUA_FLUENTI_VERTEX  VII
#define STATUA_FLUENTI_FONTES  XXXII

nomen structura {
            f32* vertices;   /* mundi */
            i32  verticum;
            i32* indices;
            i32  indicum;    /* 0: nulla aqua */
    AspergoFons  fontes[STATUA_FLUENTI_FONTES];
            i32  fontium;
} StatuaFluentum;

/* aquam omnium locatarum legere. NIHIL si argumentum aut memoria
 * deest; sine aqua: indicum ZEPHYRUM */
StatuaFluentum*
statua_fluentum_legere (
                  Piscina* piscina,
    constans StatuaLocata* locatae,
                      i32  numerus);

#endif /* STATUA_FLUENTUM_H */
