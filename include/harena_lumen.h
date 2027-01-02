/* harena_lumen.h - LUX HYPOGEI VERA (experimentum): quidquid in solo
 * lucere videtur focus fit, umbras molles iacit, et lux a muris redit
 * (cascadae radiantiae, lux_resultans.h)
 *
 * Sine hoc hypogeum sole aequabili pingitur et lucernae ornatus sunt.
 *
 * CELLAE cubiculum lusoris cum margine tegunt (aulam totam si muri
 * absunt); in filo operario ex muris et partibus struuntur, denuo cum
 * lusor cubiculum mutat aut porta aperitur. Super muros, qui humiles
 * pinguntur, muri alti et tectum in cellis SOLIS stant: lux in cubiculo
 * manet. Dolia, valvae, creaturae in cellis non sunt: umbras iaciunt,
 * lucem non reddunt.
 *
 * PUGNA legibilis maneat: pars solis et caeli semper manet, claritate
 * electa.
 *
 * USUS:
 *   l = harena_lumen_creare(piscina, pictrix, opifices);
 *   harena_descensus_picturam_illuminare(&descensus_pictura, l);
 *   harena_lumen_mores_ponere(l, VERUM, 0.25f);
 */
#ifndef HARENA_LUMEN_H
#define HARENA_LUMEN_H

/* <aedilis corpus="lib/harena_lumen.c"/> */

#include "latina.h"
#include "harena_hypogeum.h"
#include "harena_hypogeum_pictura.h"
#include "opifices.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura HarenaLumen HarenaLumen;

nomen structura {
    i32 fontes;          /* lucentia in indice quadri ultimi */
    i32 electi;          /* foci qui lucent */
    i32 cellarum;
    i32 explorantium;
    f32 cella;           /* latus: in aulis maius */
    i32 structurae;      /* quotiens cellae structae sint */
    i32 mutationes;      /* lucernae in conspectu mutatae: vide
                          * _mutationes_numerare */
} HarenaLuminisNumeri;

/* @opifices: NIHIL: opus in filo vocantis. Redde: NIHIL si argumentum
 * deest aut machina negat */
HarenaLumen*
harena_lumen_creare (
    Piscina* piscina,
    Pictrix* pictrix,
   Opifices* opifices);

/* post pictrix_restituere: lux cubiculi denuo petitur. NIHIL licet */
vacuum
harena_lumen_restituere (
    HarenaLumen* l);

/* ante piscinam et pictricem */
vacuum
harena_lumen_destruere (
    HarenaLumen* l);

/* @accensum FALSUM: pictura vetus */
vacuum
harena_lumen_mores_ponere (
    HarenaLumen* l,
            b32  accensum,
            f32  claritas);

/* intra quadrum, ante scaenam. @index: quod pingitur; @locus: persona
 * (xyz). Redde: FALSUM si pictura vetus manet */
b32
harena_lumen_accendere (
                  HarenaLumen* l,
        HarenaHypogeumPictura* pictura,
      constans HarenaHypogeum* h,
       constans StatuaLocatae* index,
                 constans f32* locus,
                          f32  mundi,
             StatuaPictrixLux* lux);

constans HarenaLuminisNumeri*
harena_lumen_numeri (
    constans HarenaLumen* l);

#endif /* HARENA_LUMEN_H */
