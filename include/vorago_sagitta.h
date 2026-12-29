/* vorago_sagitta.h - SAGITTA: ubi res ultimae lateant
 *
 * Cum paucae res restant (VoragoMores.sagittae_reliquae) et nulla
 * earum in pictura videtur, sagitta in margine picturae proximam
 * monstrat.
 *
 * Sagitta in linea iacet quae in solo a foramine ad rem recta ducit,
 * ut oculus eam videt: qui sagittam sequitur, ad rem venit. Res quoque
 * post oculum recte monstrantur.
 *
 * Statum ludi legit, numquam mutat. Pictura vocantis est.
 */

#ifndef VORAGO_SAGITTA_H
#define VORAGO_SAGITTA_H

/* <aedilis corpus="lib/vorago_sagitta.c"/> */

#include "latina.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include "vorago_ludus.h"

/* area picturae intra quam cuspis manet, pixela picturae */
nomen structura {
    f32 sinister;
    f32 summus;
    f32 dexter;
    f32 imus;
} VoragoSagittaeArea;

nomen structura {
    f32 x;             /* cuspis, in margine areae; y deorsum */
    f32 y;
    f32 directio_x;    /* longitudo I */
    f32 directio_y;
    i32 res;           /* quam monstrat */
} VoragoSagitta;

/*
 * vorago_sagittam_ponere - sagitta a puncto uno ad alterum
 *
 * @a, @ad: puncta mundi (foramen, res); a extra aream: ad eam cogitur
 *
 * Redde: FALSUM (nihil scribitur) si oculus, pictura aut area prava,
 * aut a ad ad nulla directio est
 */
b32
vorago_sagittam_ponere (
          constans StatuaOculus* oculus,
                            i32  latitudo,
                            i32  altitudo,
    constans VoragoSagittaeArea* area,
             StereometriaVector  a,
             StereometriaVector  ad,
                  VoragoSagitta* sagitta);

/*
 * vorago_sagittam_quaerere - num sagitta nunc pingenda sit, et ubi
 *
 * @oculus: quo pictura fit (vorago_pictura_oculus)
 *
 * Redde: FALSUM si plures res restant quam mores volunt, nulla restat,
 * aut aliqua earum videtur
 */
b32
vorago_sagittam_quaerere (
           constans VoragoLudus* ludus,
          constans StatuaOculus* oculus,
                            i32  latitudo,
                            i32  altitudo,
    constans VoragoSagittaeArea* area,
                  VoragoSagitta* sagitta);

#endif /* VORAGO_SAGITTA_H */
