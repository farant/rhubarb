/* commilito_sermones.h - quid commilito quisque adveniens dicat: suo
 * quisque more salutat, arma sua monstrat, quid agendum sit dicit
 */
#ifndef COMMILITO_SERMONES_H
#define COMMILITO_SERMONES_H

/* <aedilis corpus="lib/commilito_sermones.c"/> */

#include "latina.h"
#include "commilito.h"
#include "scaena_sermonis.h"

/* tres partes in @s addit: 'quis' persona est. @semen: utra salutatio */
vacuum
commilito_sermones_addere (
        ScaenaSermonis* s,
    constans Commilito* c,
                   i64  semen);

/* artes eius: "Bow: Pierce, Volley. Acorn: Frost" */
vacuum
commilito_artes_describere (
    constans Commilito* c,
             character* exitus,
                   i32  capacitas);

/* color fundi post imaginem, 0x00RRGGBB */
i32
commilito_color (
    i32 persona);

#endif /* COMMILITO_SERMONES_H */
