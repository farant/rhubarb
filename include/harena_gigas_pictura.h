/* harena_gigas_pictura.h - PICTURA GIGANTIS: conclave eius muscosum,
 * pulvis, tremor, oculus. Gigantem ipsum gigas_pictura.h pingit.
 *
 * Cyclus cuiusque actus per partes ita aptatur, ut ictus picturae et
 * ictus gigantis (gigas.h) simul cadant, quicumque numeri in tabula
 * stent. Sine plagula GLB forma simplex pingitur.
 *
 * USUS:
 *   gp = harena_gigas_pictura_creare(piscina, &gigas_glb, &saxum_glb,
 *       &trux_glb);
 *   harena_picturam_locum_ponere(pictura, harena_gigas_locare, gp);
 *   pugna nova: harena_gigas_picturam_incipere(gp, pictura, &g, I, &p);
 *   post harena_picturam_gradui quoque gradu:
 *       harena_gigas_picturam_gradui(gp, pictura, &g, I, &p, &gm,
 *           &hm);
 */
#ifndef HARENA_GIGAS_PICTURA_H
#define HARENA_GIGAS_PICTURA_H

/* <aedilis corpus="lib/harena_gigas_pictura.c"/> */

#include "latina.h"
#include "gigantes.h"
#include "gigas.h"
#include "harena_mores.h"
#include "harena_pictura.h"
#include "piscina.h"
#include "pugna.h"
#include "statua_glb.h"
#include "statua_locatae.h"

nomen structura HarenaGigasPictura HarenaGigasPictura;

/* @gigas, @saxum, @trux: fructus legendi (statua NIHIL: forma simplex),
 * vivant dum pictura. NIHIL si memoria deest */
HarenaGigasPictura*
harena_gigas_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* gigas,
    constans StatuaFructus* saxum,
    constans StatuaFructus* trux);

/* @g: series @numerus gigantum (gigantes.h), singuli genere suo
 * pinguntur */
vacuum
harena_gigas_picturam_incipere (
    HarenaGigasPictura* p,
         HarenaPictura* pictura,
        constans Gigas* g,
                   i32  numerus,
        constans Pugna* pugna);

/* in loco alieno (hypogeo) conclave proprium non pingitur */
vacuum
harena_gigas_picturam_sine_conclavi (
    HarenaGigasPictura* p,
                   b32  sine);

/* gigas abest: nihil eius pingitur donec iterum incipitur */
vacuum
harena_gigas_picturam_dimittere (
    HarenaGigasPictura* p,
         HarenaPictura* pictura);

/* eventus gradus ornantur (pulvis, frusta, tremor); oculus partim ad
 * gigantem trahitur */
vacuum
harena_gigas_picturam_gradui (
      HarenaGigasPictura* p,
           HarenaPictura* pictura,
          constans Gigas* g,
                     i32  numerus,
          constans Pugna* pugna,
     constans GigasMores* mores,
    constans HarenaMores* visus);

/* HarenaLocator (harena_pictura.h); @datum: HarenaGigasPictura* */
/* singuli in campo aperto: veniunt et abeunt, quisque mores suos habet.
 * @mores: per locum; locus gigantis vacui praeteritur. Lapideus unus
 * tantum simul. Oculus lusorem sequitur, et longinqui solum non
 * quatiunt */
vacuum
harena_gigas_picturam_vagorum_gradui (
                HarenaGigasPictura*  p,
                     HarenaPictura*  pictura,
                    constans Gigas*  g,
                               i32   numerus,
                    constans Pugna*  pugna,
    constans GigasMores* constans*   mores,
              constans HarenaMores*  visus);

vacuum
harena_gigas_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi);

#endif /* HARENA_GIGAS_PICTURA_H */
