/* harena_pictura.h - PICTURA harenae: ex statu pugnae in indicem
 * scaenae
 *
 * Conclave semel struitur; personae ex plagulis GLB, limax ex figura
 * plastica. Positura quaeque ex actu et tempore eius legitur: tempus
 * cycli per partes ita aptatur, ut ictus picturae et ictus pugnae
 * semper simul cadant, quicumque numeri in tabula stent.
 *
 * ORNATUS (scintillae, pulvis, quassatio, oculus sequens) hic vivit,
 * non in pugna: harena_picturam_gradui post gradum quemque eventus
 * accipit. Cursus idem picturam eandem dat.
 */
#ifndef HARENA_PICTURA_H
#define HARENA_PICTURA_H

/* <aedilis corpus="lib/harena_pictura.c"/> */

#include "latina.h"
#include "chorda.h"
#include "harena_mores.h"
#include "harena_personae.h"
#include "piscina.h"
#include "pugna.h"
#include "statua.h"
#include "statua_glb.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"


nomen structura HarenaPictura HarenaPictura;

/* @personae: fructus legendi (statua NIHIL: forma prima), HARENAE_
 * PERSONAE numero, vivant dum pictura. @bestiae: textus
 * figurarum plasticarum, PUGNA_GENERA numero. NIHIL si
 * memoria deest aut figura prava est */
HarenaPictura*
harena_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* personae,
           constans chorda* bestiae,
    constans StatuaFructus* spora);

/* locus alius pro conclavi: res eius quoque quadro in indicem
 * addit. @mundi: secundae */
nomen vacuum (*HarenaLocator) (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi);

/* @locator NIHIL: conclave (initio) */
vacuum
harena_picturam_locum_ponere (
    HarenaPictura* pictura,
    HarenaLocator  locator,
           vacuum* datum);

/* oculus a latere, plano z = 0 obversus: x dextrorsum, y sursum */
nomen structura {
    f32 x;               /* medium picturae */
    f32 y;
    f32 distantia;
    f32 inclinatio;      /* gradus sub horizonte */
    f32 campus;          /* angulus verticalis */
} HarenaOculusLateralis;

/* pro oculo obliquo, donec NIHIL ponitur. Copiatur: ante quadrum
 * quodque iterum ponatur */
vacuum
harena_picturam_a_latere (
                     HarenaPictura* pictura,
    constans HarenaOculusLateralis* oculus);

/* ornatus et oculus ad initium pugnae */
vacuum
harena_picturam_incipere (
       HarenaPictura* pictura,
      constans Pugna* pugna,
constans HarenaMores* mores);

/* post gradum quemque */
vacuum
harena_picturam_gradui (
          HarenaPictura* pictura,
         constans Pugna* pugna,
    constans PugnaMores* pugnae,
   constans HarenaMores* mores);

/* directio schirmi in mundum */
vacuum
harena_directio_mundi (
     f32  dextrorsum,
     f32  sursum,
     f32* x,
     f32* z);

/* scaenam totam pingere, inter pictrix_quadrum_incipere et
 * praesentare. @prior: status gradus prioris; @pars 0 .. 1 inter
 * eos. @personae_index: index personae cuiusque athletae */
b32
harena_pictura_pingere (
          HarenaPictura* pictura,
          StatuaLocatae* index,
          StatuaPictrix* sp,
         constans Pugna* pugna,
         constans Pugna* prior,
    constans PugnaMores* pugnae,
   constans HarenaMores* mores,
           constans i32* personae_index,
                    f32  pars,
                    i32  latitudo,
                    i32  altitudo);

#endif /* HARENA_PICTURA_H */
