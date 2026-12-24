/*
 * castella_herbae.h - herbae in summis muris fractis castelli
 * (castella-spec C24: "turf, ferns - broken tops, after dust has
 * gathered"; officina growth.js `beds`, view.js)
 *
 * LECTUS est locus ubi solum colligitur: summa cellula stans columnae
 * muri (stratum medium), si murus ibi saltem tres ordines sub summo
 * suo pristino fractus est et supra humum stat. In quoque lecto ad
 * sex caespites aut filices nascuntur, sorte et aetate ruinae (ante
 * aetatem III nihil, ab aetate VIII plene). Filices in muris quorum
 * facies exterior a sole aversa est (septentrio est -z).
 *
 * Statua in spatio castelli est, ut statuae murorum
 * (castella_statua.h): y = Murus.basis + ordo. Eadem locatio eam in
 * mundum ponit. Duae materiae (caespes, filix), bilaterales, tremulae
 * (vento leviter moventur), nivem accipiunt.
 *
 * Eadem argumenta, statua eadem octetim.
 */

#ifndef CASTELLA_HERBAE_H
#define CASTELLA_HERBAE_H

/* <aedilis corpus="lib/castella_herbae.c"/> */

#include "latina.h"
#include "castella.h"
#include "piscina.h"
#include "statua.h"

/* laminae per caespitem et frondes per filicem */
#define CASTELLA_HERBAE_LAMINAE  V
/* sortes per lectum: ad tot herbas in lecto uno */
#define CASTELLA_HERBAE_SORTES  VI
/* ante hanc aetatem nihil crescit */
#define CASTELLA_HERBAE_AETAS_PRIMA  III

nomen structura {
    i32 lecti;       /* loci ubi solum colligitur */
    i32 caespites;
    i32 filices;
    i32 triangula;
} CastellaHerbaeNumeri;

/*
 * castella_herbae_struere - herbas summorum fractorum ut statuam
 *
 * @castellum: muri iam ad aetatem ruti (muri_aetatem_agere)
 * @aetas:     aetas ruinae, 0 .. MURI_AETATES
 * @semen:     semen situs
 * @numeri:    NIHIL licet; etiam cum redditur NIHIL impletur
 *
 * Redde: NIHIL si argumentum NIHIL, nihil crescit, aut memoria
 *        deficit
 */
Statua*
castella_herbae_struere (
               Piscina* piscina,
    constans Castellum* castellum,
                   s32  aetas,
                   i32  semen,
  CastellaHerbaeNumeri* numeri);

#endif /* CASTELLA_HERBAE_H */
