/* rota_iussuum_pictura.h - PICTURA ROTAE IUSSUUM: orbis sectus, icones,
 * tituli, causa recusationis
 *
 * Pingit in tabulam CCCXX x CLXXX (aut maiorem: in medio), quae ante
 * vacua sit. Iussum quod nunc non licet pallet; electum lucet et causa
 * eius sub orbe legitur. Rota clausa solum monitum monstrat, si quod
 * est.
 *
 * USUS:
 *   tabula_pixelorum_vacare(t, ZEPHYRUM);
 *   si (rota_iussuum_pingere(&r, t, piscina, "[A] choose  [B] back"))
 *       (vacuum)pictrix_tabulam_pingere(pictrix, t, VERUM);
 */
#ifndef ROTA_IUSSUUM_PICTURA_H
#define ROTA_IUSSUUM_PICTURA_H

/* <aedilis corpus="lib/rota_iussuum_pictura.c"/> */

#include "latina.h"
#include "piscina.h"
#include "rota_iussuum.h"
#include "tabula_pixelorum.h"

/* @auxilium: linea quae in rota fixa claves dicit; NIHIL: nulla.
 * Redde: VERUM si quid pictum est */
b32
rota_iussuum_pingere (
    constans RotaIussuum* r,
         TabulaPixelorum* tabula,
                 Piscina* piscina,
      constans character* auxilium);

/* quid in hoc pixelo tabulae sit: index iussi, aut ROTA_NULLA (medium,
 * et extra orbem: claudere). Digitus paulum extra marginem sectionem
 * quoque invenit */
s32
rota_iussuum_locus (
    constans RotaIussuum* r,
                     i32  latitudo,
                     i32  altitudo,
                     s32  x,
                     s32  y);

#endif /* ROTA_IUSSUUM_PICTURA_H */
