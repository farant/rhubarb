/* ludus_servatus_interna.h - caput privatum: ludus_exemplaria.c solum
 *
 * Ceteri ludus_servatus.h et ludus_exemplaria.h utantur. */
#ifndef LUDUS_SERVATUS_INTERNA_H
#define LUDUS_SERVATUS_INTERNA_H

/* <aedilis corpus="lib/ludus_servatus.c"/> */

#include "filum.h"
#include "latina.h"
#include "ludus_servatus.h"
#include "piscina.h"

#define LUDUS_SERVATUS_VIAE_CAPACITAS  (LUDUS_SERVATUS_VIA_MAXIMA \
    + LXIV)

/* seram servati capere et plagulam probare; volumen iterum clausum est,
 * sera tenetur donec vocans filum_seram_liberare vocat. NIHIL: sera
 * capta non est, notitia->status causam dicit. Nihil creatur */
FilumSera*
ludus_servatus_probare_sub_sera (
              constans character* via,
     constans LudusServatusForma* forma,
                         Piscina* piscina,
            LudusServatusNotitia* notitia);

#endif /* LUDUS_SERVATUS_INTERNA_H */
