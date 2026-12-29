/* gigas_pictura.h - PICTURA GIGANTIS (gigas.h) in quolibet loco:
 * gigas ipse, saxa, undae soli et loca signata, in indicem scaenae
 *
 * Nec conclave nec pulverem pingit: vocans eventus gigantis suo more
 * ornat. Cyclus cuiusque actus per partes ita aptatur, ut ictus
 * picturae et ictus gigantis simul cadant, quicumque numeri in tabula
 * stent. Sine plagula GLB forma simplex pingitur. Altitudines ex
 * Pugna.terra; sine ea solum in 0 est.
 *
 * USUS:
 *   gp = gigas_pictura_creare(piscina, &gigas_glb, &saxum_glb);
 *   gigas novus: gigas_picturam_incipere(gp, &g, &pugna);
 *   post gradum quemque: gigas_picturam_gradui(gp, &g, &pugna, &gm);
 *   quoque quadro: gigas_picturam_locare(gp, index, pars, mundi);
 */
#ifndef GIGAS_PICTURA_H
#define GIGAS_PICTURA_H

/* <aedilis corpus="lib/gigas_pictura.c"/> */

#include "latina.h"
#include "gigas.h"
#include "piscina.h"
#include "pugna.h"
#include "statua_glb.h"
#include "statua_locatae.h"

nomen structura GigasPictura GigasPictura;

/* @gigas, @saxum: fructus legendi (statua NIHIL: forma simplex),
 * vivant dum pictura. NIHIL si memoria deest */
GigasPictura*
gigas_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* gigas,
    constans StatuaFructus* saxum);

/* idem pro truce (GIGAS_TRUX): cycli eius alii, saxa nulla */
GigasPictura*
trux_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* trux);

vacuum
gigas_picturam_incipere (
      GigasPictura* p,
    constans Gigas* g,
    constans Pugna* pugna);

/* gigas abest: nihil pingitur donec iterum incipitur */
vacuum
gigas_picturam_dimittere (
    GigasPictura* p);

b32
gigas_picturae_parata (
    constans GigasPictura* p);

/* @candor: laesus albet; @admonitio: ante ictum rubet. Initio ambo */
vacuum
gigas_picturae_monitus_ponere (
    GigasPictura* p,
             b32  candor,
             b32  admonitio);

vacuum
gigas_picturam_gradui (
           GigasPictura* p,
         constans Gigas* g,
         constans Pugna* pugna,
    constans GigasMores* mores);

/* @pars: 0 .. 1 inter gradum priorem et ultimum; @mundi: secundae
 * semper crescentes (positurae miscentur, stellae gyrant) */
vacuum
gigas_picturam_locare (
     GigasPictura* p,
    StatuaLocatae* index,
              f32  pars,
              f32  mundi);

#endif /* GIGAS_PICTURA_H */
