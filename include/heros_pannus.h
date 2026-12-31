/* heros_pannus.h - vestis laxa heroum: tunica infra cingulum
 *
 * Laciniae (lacinia_sin, lacinia_dex) figurae in pannum vertuntur;
 * femora, tibiae, coxae, cauda eum pellunt. Membra metita
 * sunt ad PROCYONEM (et vulpi serviunt), ad FUNGUM, qui pera
 * agnoscitur (pera eius in panno iacet: PannusStatuaInnixum), et ad
 * CUNICULAM, cuius stola clausa quattuor nodis constat.
 * Sola pictura. Usus quadri: pannus_statua.h.
 */
#ifndef HEROS_PANNUS_H
#define HEROS_PANNUS_H

/* <aedilis corpus="lib/heros_pannus.c"/> */

#include "latina.h"
#include "chorda.h"
#include "pannus_statua.h"
#include "piscina.h"
#include "statua.h"

/* @tituli: nodorum (StatuaFructus.tituli); NIHIL: ordo HeroisArticulus,
 * ut heros_procyon eum dat. NIHIL redditur si figura veste laxa caret */
PannusStatua*
heros_pannus_creare (
            Piscina* piscina,
    constans Statua* statua,
    constans chorda* tituli);

#endif /* HEROS_PANNUS_H */
