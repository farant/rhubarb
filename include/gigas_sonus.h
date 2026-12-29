/* gigas_sonus.h - SONI GIGANTIS (gigas.h): omnia gravia et longa
 *
 * Per exitum quem sonus ambiens vocantis iam tenet (sonus_brevis.h);
 * clausus exitus: silentium.
 */
#ifndef GIGAS_SONUS_H
#define GIGAS_SONUS_H

/* <aedilis corpus="lib/gigas_sonus.c"/> */

#include "latina.h"
#include "gigas.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"

nomen structura {
    SonusBrevis breves[GIGAS_EVENTUS_CADIT + I];
} GigasSonus;

/* @ambiens iam initiatus */
vacuum
gigas_sonum_parare (
      GigasSonus* s,
    SonusAmbiens* ambiens);

/* post gradum quemque; genus quodque semel per gradum. @auditus: ab
 * auditore in (x, z) hinc nihil auditur, propius clarius; 0: ubique
 * aeque clare */
vacuum
gigas_sonum_gradui (
    constans GigasSonus* s,
           SonusAmbiens* ambiens,
         constans Gigas* gigas,
                    f32  x,
                    f32  z,
                    f32  auditus);

#endif /* GIGAS_SONUS_H */
