/* <aedilis corpus="lib/statua_mensura.c"/> */
/* statua_mensura.h - statuam ludo aptare: quantum in positura data
 * occupet, qua scala ad altitudinem veniat, et qui cyclus titulum
 * quaesitum ferat ("run", "idle")
 *
 * USUS:
 *   statua_positura(statua, -1, 0.0f, matrices);
 *   statua_mensuram_capere(statua, matrices, &mensura);
 *   scala  = statua_scala_ad_altitudinem(&mensura, 2.0f);
 *   cyclus = statua_cyclum_invenire(statua, "run", NIHIL);
 */

#ifndef STATUA_MENSURA_H
#define STATUA_MENSURA_H

#include "latina.h"
#include "statua.h"
#include "stereometria.h"

/* capsa verticum pictorum, in spatio statuae */
nomen structura {
    StereometriaVector minimum;
    StereometriaVector maximum;
} StatuaMensura;

/* @matrices: ex statua_positura (quies: cyclus -1). FALSUM (mensura
 * nulla) si nihil pictum est */
b32
statua_mensuram_capere (
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
                  StatuaMensura* mensura);

/* idem, sed solum nodi @radix et qui ab eo pendent (caput cum auribus);
 * @radix < 0: statua tota */
b32
statua_mensuram_rami_capere (
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
                            s32  radix,
                  StatuaMensura* mensura);

/* scala qua capsa @altitudo alta fit; 1 si plana est */
f32
statua_scala_ad_altitudinem (
    constans StatuaMensura* mensura,
                       f32  altitudo);

/* cyclus primus cuius titulus @fragmentum continet, litteris ut
 * scriptis, et @sine non continet (NIHIL: quivis). -1: nullus */
s32
statua_cyclum_invenire (
       constans Statua* statua,
    constans character* fragmentum,
    constans character* sine);

#endif /* STATUA_MENSURA_H */
