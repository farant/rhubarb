/* ambulator_signatura.h - quid ex ambulatore in signaturam cursus
 * (signatura.h) intret
 *
 * PARTES: lusor (corpus totum, oculus, athleta), hora (hora, tempus
 * anni, dies), creaturae (limaces et cetera quae pugnant, oves, vicani,
 * aves, corvi), possessiones (ut servantur).
 *
 * Friatur quod ludus AGIT, non quod pingitur: pulvis, folia, lampyrides
 * et sonus absunt; item comites, castra, loca aligeri vacui.
 *
 * USUS:
 *   ambulator_signaturam_incipere(&s);
 *   post gradum quemque: ambulator_signaturam_addere(&s, &fontes);
 *   signatura_scribere(&s, linea, magnitudo(linea));
 */
#ifndef AMBULATOR_SIGNATURA_H
#define AMBULATOR_SIGNATURA_H

/* <aedilis corpus="lib/ambulator_signatura.c"/> */

#include "latina.h"
#include "ambulator_corvi.h"
#include "aves.h"
#include "grex.h"
#include "incola_vita.h"
#include "mundus_lusor.h"
#include "possessiones.h"
#include "pugna.h"
#include "signatura.h"

/* lineae scriptae: quadrum quodque quod hoc dividit, et ultimum */
#define AMBULATOR_SIGNATURAE_INTERVALLUM  LX

/* NIHIL ubique licet: pars illa tacet */
nomen structura {
       constans MundusLusor* lusor;
                       f32   hora;
                       i32   tempus_anni;
                       i32   dies;
             constans Pugna* pugna;
              constans Grex* oves;
        constans IncolaVita* vicani;
              constans Aves* aves;
    constans AmbulatorCorvi* corvi;
      constans Possessiones* possessiones;
} AmbulatorSignaturaeFontes;

vacuum
ambulator_signaturam_incipere (
    Signatura* s);

/* quadrum unum: partes ex fontibus, deinde clausum */
vacuum
ambulator_signaturam_addere (
                              Signatura* s,
     constans AmbulatorSignaturaeFontes* fontes);

#endif /* AMBULATOR_SIGNATURA_H */
