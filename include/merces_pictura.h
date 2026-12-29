/* merces_pictura.h - PICTURA MERCIUM venalium: crystallus, caligae,
 * pinna, calcei, baca; tapes et mensa in quibus iacent
 *
 * Bestiolae hic non sunt: vocans simulacrum earum dat
 * (asseclae_pictura.h). Tapes in solo plano (hypogeum), mensa ubi
 * herba crescit aut solum pendet.
 *
 * USUS:
 *   (vacuum)merces_picturam_struere(&p, piscina);
 *   f = merces_pictura_forma(&p, res);         NIHIL: bestiola
 *   mercem_locare(index, f, FALSUM, electa, k, x, y, z, basis, mundi);
 */
#ifndef MERCES_PICTURA_H
#define MERCES_PICTURA_H

/* <aedilis corpus="lib/merces_pictura.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "peculium.h"
#include "piscina.h"
#include "statua_locatae.h"

#define MERCIUM_MENSA_ALTUM  0.45f

nomen structura {
    FormaLocanda formae[PECULIUM_RES];    /* bestiolae vacuae */
    FormaLocanda tapes;
    FormaLocanda mensa;                   /* sub terram descendit */
} MercesPictura;

/* FALSUM: memoria deest */
b32
merces_picturam_struere (
    MercesPictura* p,
          Piscina* piscina);

constans FormaLocanda*
merces_pictura_forma (
    constans MercesPictura* p,
               PeculiumRes  res);

/* merx super (x, y, z): pendet et lente nutat, aut stat (@stat);
 * @electa altius surgit et volvitur. @k: ordo, ne omnes pariter
 * nutent */
vacuum
mercem_locare (
            StatuaLocatae* index,
    constans FormaLocanda* forma,
                      b32  stat,
                      b32  electa,
                      i32  k,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  basis,
                      f32  mundi);

#endif /* MERCES_PICTURA_H */
