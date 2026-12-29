/* <aedilis corpus="lib/unda_pictura.c"/> */
/* unda_pictura.h - UNDA TERRAE PICTA: glebae quae ante personam e solo
 * erumpunt, post eam recidunt; sub pedibus saxum longum semisepultum, quod cum
 * persona it; ubi unda finitur crista brevis stat
 *
 * Quaeque gleba suo loco manet et clivum sui loci tenet, ergo unda per
 * rupem et dorsum collis sequitur sine rete deformando. Genus soli
 * vocans dicit. Solum ornatus: nihil obstat.
 *
 * USUS:
 *   p = unda_pictura_creare(piscina);
 *   gradu quoque post unda_lusor_curare:
 *     unda_picturam_gradui(p, &u, genus, dt);
 *   quadro quoque:
 *     unda_picturam_locare(p, index);
 */

#ifndef UNDA_PICTURA_H
#define UNDA_PICTURA_H

#include "latina.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictura.h"
#include "unda_lusor.h"

nomen enumeratio {
    UNDA_SOLUM_TERRA = ZEPHYRUM,
    UNDA_SOLUM_HARENA,
    UNDA_SOLUM_SAXUM,
    UNDA_SOLUM_NIX,
    UNDA_SOLUM_AQUA,
    UNDA_SOLUM_HERBA,       /* terra, summo viridi */
    UNDA_SOLUM_GENERA
} UndaSolum;

/* glebae simul vivae */
#define UNDA_GLEBAE_MAXIMAE  LXXX
/* locatae quadri: glebae et saxum */
#define UNDA_PICTURAE_LOCATAE (UNDA_GLEBAE_MAXIMAE + I)

nomen structura UndaPictura UndaPictura;

/* NIHIL si memoria deficit */
UndaPictura*
unda_pictura_creare (
    Piscina* piscina);

/* Redde: glebae vivunt (quadrum denuo pingendum) */
b32
unda_picturam_gradui (
           UndaPictura* p,
    constans UndaLusor* u,
             UndaSolum  genus,
                   f32  secundae);

/* ante unda_picturam_locare: glebae cristae, quae circa oculum aut
 * inter oculum et personam stant, minuuntur aut absunt. Numquam
 * vocata: omnes exstant */
vacuum
unda_picturam_spectare (
           UndaPictura* p,
    StereometriaVector  oculus,
    StereometriaVector  persona);

/* Redde: numerus scriptarum */
i32
unda_picturam_locare (
    constans UndaPictura* p,
           StatuaLocatae* index);

vacuum
unda_picturam_purgare (
    UndaPictura* p);

#endif /* UNDA_PICTURA_H */
