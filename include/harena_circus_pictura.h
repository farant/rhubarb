/* harena_circus_pictura.h - PICTURA CIRCI: via super specum lucentem,
 * vehicula cum personis suis, glandes, oculus qui vehiculum sequitur
 *
 * Ut harena_carrus_pictura.h: LOCUS (HarenaLocator) et OCULUS, hic
 * liber (harena_picturam_libere); formae in piscina propria, quae cum
 * solo proximo destruitur. Limaces ut creaturas pugnae pictura
 * communis pingit.
 *
 * USUS:
 *   cp = harena_circus_pictura_creare(piscina);
 *   solum novum: harena_circus_picturam_incipere(cp, pictrix,
 *       pictura, &circus);
 *       harena_picturam_locum_ponere(pictura, harena_circus_locare,
 *           cp);
 *   quoque gradu: harena_circus_picturam_gradui(cp);
 *   quoque quadro: n = harena_circus_oculos(cp, pars, oculi);
 *       harena_picturam_libere(pictura, oculi, n);
 */
#ifndef HARENA_CIRCUS_PICTURA_H
#define HARENA_CIRCUS_PICTURA_H

/* <aedilis corpus="lib/harena_circus_pictura.c"/> */

#include "latina.h"
#include "harena_circus.h"
#include "harena_pictura.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura HarenaCircusPictura HarenaCircusPictura;

HarenaCircusPictura*
harena_circus_pictura_creare (
    Piscina* piscina);

/* @circus et @pictura vivant dum pingitur. FALSUM: memoria deest */
b32
harena_circus_picturam_incipere (
     HarenaCircusPictura* p,
           StatuaPictrix* pictrix,
           HarenaPictura* pictura,
   constans HarenaCircus* circus);

vacuum
harena_circus_picturam_dimittere (
    HarenaCircusPictura* p,
          StatuaPictrix* pictrix);

/* post harena_circus_gradi: oculus, fumus, scintillae */
vacuum
harena_circus_picturam_gradui (
    HarenaCircusPictura* p);

/* ante quadrum quodque. @pars: inter gradum priorem et praesentem.
 * @oculi: HARENA_PICTURAE_OCULI; redde numerum lusorum */
i32
harena_circus_oculos (
    HarenaCircusPictura* p,
                    f32  pars,
      HarenaOculusLiber* oculi);

/* HarenaLocator; @datum: HarenaCircusPictura* */
vacuum
harena_circus_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi);

#endif /* HARENA_CIRCUS_PICTURA_H */
