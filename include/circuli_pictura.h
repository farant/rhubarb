/* <aedilis corpus="lib/circuli_pictura.c"/> */
/* circuli_pictura.h - circuli undae (circuli_undae.h) VISI: anuli
 * lucentes, caerulei et aurei; nascentes crescunt, proximus pulsat,
 * capti in scintillas dissiliunt, omissi evanescunt
 *
 * USUS:
 *   p = circuli_picturam_creare(piscina);
 *   gradu quoque post circuli_undae_curare:
 *     circuli_picturam_gradui(p, &c, dt);
 *   quadro quoque:
 *     circuli_picturam_locare(p, &c, index);
 */

#ifndef CIRCULI_PICTURA_H
#define CIRCULI_PICTURA_H

#include "latina.h"
#include "circuli_undae.h"
#include "piscina.h"
#include "statua_locatae.h"

#define CIRCULI_PICTURAE_SCINTILLAE  CXX

nomen structura CirculiPictura CirculiPictura;

/* NIHIL si memoria deficit */
CirculiPictura*
circuli_picturam_creare (
    Piscina* piscina);

/* Redde: scintillae adhuc volant */
b32
circuli_picturam_gradui (
           CirculiPictura* p,
    constans CirculiUndae* c,
                      f32  secundae);

/* Redde: numerus scriptarum */
i32
circuli_picturam_locare (
    constans CirculiPictura* p,
      constans CirculiUndae* c,
              StatuaLocatae* index);

vacuum
circuli_picturam_purgare (
    CirculiPictura* p);

#endif /* CIRCULI_PICTURA_H */
