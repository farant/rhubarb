/* praeda_pictura.h - glandes sparsae pictae: volvuntur, volant
 *
 * USUS:
 *   (vacuum)praedae_picturam_struere(&p, piscina);
 *   praedam_locare(&p, index, NIHIL, &praeda, 0.0f, mundi);
 */
#ifndef PRAEDA_PICTURA_H
#define PRAEDA_PICTURA_H

/* <aedilis corpus="lib/praeda_pictura.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "piscina.h"
#include "praeda.h"
#include "statua_locatae.h"

nomen structura {
    FormaLocanda nummus;
} PraedaPictura;

/* FALSUM: memoria deest */
b32
praedae_picturam_struere (
    PraedaPictura* p,
          Piscina* piscina);

/* @prior: praeda ante gradum ultimum, @pars (0 .. 1) inter eos; NIHIL:
 * sola @praeda. @mundi: secundae ludi */
vacuum
praedam_locare (
    constans PraedaPictura* p,
             StatuaLocatae* index,
           constans Praeda* prior,
           constans Praeda* praeda,
                       f32  pars,
                       f32  mundi);

#endif /* PRAEDA_PICTURA_H */
