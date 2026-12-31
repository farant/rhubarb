/* <aedilis corpus="lib/statua_textus.c"/> */
/* statua_textus.h - GEOMETRIA PICTRICI PARATA, extra filum picturae
 *
 * Pictrix ex statua nova vertices aequales iungit et contentum friat:
 * id in quadro fit quo statua primum pingitur, et statua magna quadrum
 * tardat. Operarius qui statuam struit idem ante facit
 * (statua_texere); pictrici tunc sola copiatio in machinam restat.
 * Pictura eadem est ad octetum: pictrix ipsa per has functiones parat
 * quod textum non est.
 *
 * Functiones PURAE sunt: in quolibet filo licet, dum statuam alius
 * non mutat. Ultimum opus sit: statua_finire et statua_copiare textum
 * tollunt.
 *
 * MEMORIA: textus cum statua vivit (XX octeti per verticem iunctum,
 * VIII per indicem).
 *
 * USUS (in opere operarii):
 *   statua = statua_copiare(..., piscina);
 *   (vacuum)statua_texere(statua, piscina);
 */

#ifndef STATUA_TEXTUS_H
#define STATUA_TEXTUS_H

#include "latina.h"
#include "piscina.h"
#include "statua.h"

nomen structura StatuaTextus {
     i32  friatio_a;    /* contenti: statua_geometriam_friare */
     i32  friatio_b;
     i32  verticum;     /* iunctorum */
     f32* vertices;     /* V per verticem: locus III, s, t */
     i32* indices;      /* II * indicum statuae: iidem, deinde per loca
                        * sola (tabulae umbrarum) */
} StatuaTextus;

/* Textum statuae finitae in @piscina facere et statuae dare. Iam
 * texta: nihil fit.
 *
 * Redde: FALSUM si statua triangula non habet aut memoria deficit;
 * statua tunc integra manet et pictrix eam ipsa parat */
b32
statua_texere (
     Statua* statua,
    Piscina* piscina);

/* idem, statua non mutata; friationes NON computantur. Memoria
 * temporaria quoque in @piscina manet */
b32
statua_textum_struere (
    constans Statua* s,
            Piscina* piscina,
       StatuaTextus* textus);

/* friationes positionum, coordinatarum, indicum */
vacuum
statua_geometriam_friare (
    constans Statua* s,
                i32* friatio_a,
                i32* friatio_b);

/* @verborum verba (IV octeti) in friationes miscere; @datum ad IV
 * octetos ordinatum */
vacuum
statua_verba_miscere (
    constans vacuum* datum,
                i32  verborum,
                i32* friatio_a,
                i32* friatio_b);

#endif /* STATUA_TEXTUS_H */
