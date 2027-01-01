/* castella_loca.h - REGIO QUA LOCA QUAERUNTUR: castella ex semine, non
 * ex indice
 *
 * Os antri, castra, greges corvorum ex semine locum habent (antrum.h,
 * castra.h): eadem semper, undecumque persona veniat. Regio autem
 * ambulatoris formas castellorum PRAESENTIUM tantum fert, ergo exitus
 * quaestionis ab itinere penderet. Hic regio datur cuius formae sunt
 * castella omnia cellarum quas spatium quaesitum tangit, a
 * castella_situs_struere (mundus et cella sola) structa.
 *
 * Situs memoria tenentur (pretiosi: circa X ms); vetustissimus cedit.
 * In filo uno (situs ipsi in operariis struantur licet); nemo formas regionis redditae retineat.
 *
 * USUS:
 *   loca = castella_loca_creare(piscina, &regio);
 *   r = castella_loca_regio(loca, x0, z0, x1, z1);
 *   si (r) antrum_cellae(semen, pars, r, ...);     NIHIL: denuo voca
 */
#ifndef CASTELLA_LOCA_H
#define CASTELLA_LOCA_H

/* <aedilis corpus="lib/castella_loca.c"/> */

#include "latina.h"
#include "opifices.h"
#include "piscina.h"
#include "terrenum.h"

/* cellae situum in memoria */
#define CASTELLA_LOCA_CELLAE   XXXII

/* quaestio extra cellam suam tantum legit (paries, area, res) */
#define CASTELLA_LOCA_MARGO    40.0f

nomen structura CastellaLoca CastellaLoca;

/* regio transcribitur, formae eius negleguntur. NIHIL si argumentum
 * NIHIL aut memoria deficit */
CastellaLoca*
castella_loca_creare (
                   Piscina* piscina,
    constans TerrenumRegio* regio);

vacuum
castella_loca_destruere (
    CastellaLoca* loca);

/* castella ab hoc vocatu in filis operariis struuntur: castella_loca_regio
 * NIHIL reddit donec parata sunt. NIHIL: iterum in ipso vocatu. Ordo
 * ante loca destruatur */
vacuum
castella_loca_opifices_ponere (
    CastellaLoca* loca,
        Opifices* opifices);

/* ordo positus, aut NIHIL */
Opifices*
castella_loca_opifices (
    constans CastellaLoca* loca);

/* statim post castella_loca_regio: castella eius regionis e memoria non
 * cedunt donec dimittantur (opera formas legunt). Quot tenere, tot
 * dimittere. NIHIL: nihil fit */
vacuum
castella_loca_tenere (
    CastellaLoca* loca);

vacuum
castella_loca_dimittere (
    CastellaLoca* loca);

/*
 * castella_loca_regio - regio cuius formae sunt castella omnia cellarum
 * quas quadratum (margine auctum) tangit
 *
 * Situs novus ad summum UNUS per vocatum struitur aut mittitur: NIHIL dum
 * aliqui adhuc desunt (denuo voca), aut si quadratum plures quam
 * TERRENUM_FORMAE_MAXIMAE cellas tangit. Valet usque ad vocatum
 * proximum.
 */
constans TerrenumRegio*
castella_loca_regio (
    CastellaLoca* loca,
             f32  minimum_x,
             f32  minimum_z,
             f32  maximum_x,
             f32  maximum_z);

/* idem pro cella (cella_x, cella_z) lateris dati. @loca NIHIL: mundus
 * sine castellis suis, @ceterum redditur */
constans TerrenumRegio*
castella_loca_cellae (
              CastellaLoca* loca,
    constans TerrenumRegio* ceterum,
                       f32  latus,
                       s32  cella_x,
                       s32  cella_z);

#endif /* CASTELLA_LOCA_H */
