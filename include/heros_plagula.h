/* heros_plagula.h - figurae domi factae ut plagulae GLB quas ludi legunt
 *
 * Ludi personas ex plagulis GLB legunt. Figura domi facta plagulam in
 * disco non habet: octeti hic ex codice fiunt, cum titulis
 * articulorum, cyclis et momentis ictuum. Lector ergo nihil novi discit.
 *
 * USUS:
 *   octeti = heros_plagula("statuae/fox-remade.glb", piscina);
 *   si (octeti.mensura == ZEPHYRUM) { ... ex disco ... }
 */
#ifndef HEROS_PLAGULA_H
#define HEROS_PLAGULA_H

/* <aedilis corpus="lib/heros_plagula.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "statua.h"

/* titulus statuae figurae domi factae; NIHIL ultra ultimam */
constans character*
heros_plagulae_titulus (
    i32 index);

/* titulus figurae emptae cui figura domi facta successit; NIHIL ultra
 * ultimam. Plagula emptae in bibliotheca manet */
constans character*
heros_plagulae_vetus (
    i32 index);

/* Octeti figurae cuius via "statuae/<titulus>.glb" est. Vacua: figura
 * domi facta non est (aut memoria deest) */
chorda
heros_plagula (
    constans character* via,
               Piscina* piscina);

/* Figura ex heroes/<titulus>.stml in binario infixa, cum cyclis, etiam
 * quae in tabula figurarum ludi non est. NIHIL: nulla talis, aut memoria
 * deest */
Statua*
heros_infixam_struere (
    constans character* titulus,
               Piscina* piscina);

/* Statua cum nodis ordine HeroisArticulus in octetos GLB */
chorda
heros_plagulam_scribere (
    constans Statua* statua,
            Piscina* piscina);

#endif /* HEROS_PLAGULA_H */
