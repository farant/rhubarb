/* <aedilis corpus="lib/unda_scintillae.c"/> */
/* unda_scintillae.h - ONUS UNDAE VISUM: dum unda oneratur fragmenta
 * ardentia circa personam gyrant, eo plura, maiora, propiora quo
 * plenius onus; pleno onere anulus aureus semel erumpit et fragmenta
 * aurea micant; dimissum onus retro scintillat
 *
 * Omnia lucem ipsa habent (materia emissiva): et nocte et procul
 * leguntur. Tactus brevis nihil ostendit. Onus in aere servatum
 * videtur donec terra tangitur. Ornatus: nihil obstat.
 *
 * USUS:
 *   s = unda_scintillas_creare(piscina);
 *   gradu quoque post unda_lusor_curare:
 *     unda_scintillas_gradui(s, &u, x, y, z, altitudo, dt);
 *   quadro quoque:
 *     unda_scintillas_locare(s, index);
 */

#ifndef UNDA_SCINTILLAE_H
#define UNDA_SCINTILLAE_H

#include "latina.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "unda_lusor.h"

/* fragmenta gyrantia, anuli, volantia: plurima simul picta */
#define UNDA_SCINTILLAE_GYRANTES  XII
#define UNDA_SCINTILLAE_ANULI     XVIII
#define UNDA_SCINTILLAE_VOLANTES  XCVI

nomen structura UndaScintillae UndaScintillae;

/* NIHIL si memoria deficit */
UndaScintillae*
unda_scintillas_creare (
    Piscina* piscina);

/* (@x, @y, @z): pedes personae; @altitudo eius. Redde: aliquid
 * videtur (quadrum denuo pingendum) */
b32
unda_scintillas_gradui (
        UndaScintillae* s,
    constans UndaLusor* u,
                   f32  x,
                   f32  y,
                   f32  z,
                   f32  altitudo,
                   f32  secundae);

/* onus hoc gradu plenum factum est (anulus erupit) */
b32
unda_scintillae_plenae (
    constans UndaScintillae* s);

/* Redde: numerus scriptarum */
i32
unda_scintillas_locare (
    constans UndaScintillae* s,
              StatuaLocatae* index);

vacuum
unda_scintillas_purgare (
    UndaScintillae* s);

#endif /* UNDA_SCINTILLAE_H */
