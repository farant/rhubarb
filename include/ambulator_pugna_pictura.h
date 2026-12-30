/* <aedilis corpus="lib/ambulator_pugna_pictura.c"/> */
/* ambulator_pugna_pictura.h - limaces, arcus ictuum, corda,
 * scintillae et gestus personae in scaena ambulatoris
 *
 * Eadem forma et idem tempus ac in harena_pictura (ictus picturae et
 * ictus pugnae simul cadunt), sed in terra vera: altitudines ex pugna.
 *
 * PERSONA: corpus mundi ipsum (mundus_corpus_locare) locatam dat; dum
 * pugna personam tenet, positura cycli pugnae matrices substituit.
 * Persona quae cyclos pugnae in statua habet (attack_1 .. attack_3,
 * stomp_windup, stomp_drop, stomp_hit, hurt, down, get_up; momentum
 * "ictus") eis utitur, quaecumque est. Quae non habet, toto corpore
 * vertitur, inclinatur, cadit: arcus ictus ubique idem pingitur.
 */

#ifndef AMBULATOR_PUGNA_PICTURA_H
#define AMBULATOR_PUGNA_PICTURA_H

#include "latina.h"
#include "chorda.h"
#include "gigas.h"
#include "mandatum.h"
#include "piscina.h"
#include "pugna.h"
#include "statua.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

/* locatae summae: limaces, corda, particulae, arcus */
#define AMBULATOR_PUGNAE_LOCATAE  600
#define AMBULATOR_PUGNAE_VAPORES  CXXVIII

nomen structura AmbulatorPugnaPictura AmbulatorPugnaPictura;

/* formae particularum */
nomen enumeratio {
    AMBULATOR_FRUSTUM_LIMACIS = ZEPHYRUM,
    AMBULATOR_FRUSTUM_SCINTILLAE,
    AMBULATOR_FRUSTUM_STELLAE,
    AMBULATOR_FRUSTUM_LAPIDIS,
    AMBULATOR_FRUSTUM_GLACIEI,
    AMBULATOR_FRUSTUM_FLAMMAE,         /* ascendunt */
    AMBULATOR_FRUSTUM_FULGORIS,
    AMBULATOR_FRUSTUM_FOLII,
    AMBULATOR_FRUSTUM_PULVERIS         /* vapor, non forma */
} AmbulatorFrustum;

/* @limax: textus figurae plasticae. NIHIL: memoria aut figura prava */
AmbulatorPugnaPictura*
ambulator_pugna_pictura_creare (
    Piscina* piscina,
     chorda  limax);

vacuum
ambulator_pugna_pictura_destruere (
    AmbulatorPugnaPictura* p);

/* persona alia (aut eadem iterum lecta). Statuae priores mortuae
 * sint: pictrix eas iam dimiserit. @statua NIHIL: nulla */
vacuum
ambulator_pugna_pictura_personam_ponere (
      AmbulatorPugnaPictura* p,
            constans Statua* statua,
    constans StatuaMomentum* momenta,
                        i32  momentorum);

/* post gradum quemque pugnae */
vacuum
ambulator_pugna_picturam_gradui (
    AmbulatorPugnaPictura* p,
           constans Pugna* pugna);

/* ornatus quem vocans ipse addit */
vacuum
ambulator_pugna_picturam_spargere (
    AmbulatorPugnaPictura* p,
         AmbulatorFrustum  genus,
                      f32  x,
                      f32  y,
                      f32  z,
                      i32  numerus,
                      f32  celeritas,
                      f32  mensura,
                      f32  vita);

/* idem pro gigante (corpus eius gigas_pictura.h pingit): pulvis et
 * frusta lapidum ex eventibus */
vacuum
ambulator_pugna_picturam_gigantis (
    AmbulatorPugnaPictura* p,
           constans Gigas* g,
                      f32  moles);

/* oculus in (x, y, z): particulae ei proximae minuuntur, ne quadrum
 * impleant. @vis 0 .. 1; 0 (initio): oculus nihil mutat */
vacuum
ambulator_pugna_picturam_tenuare (
    AmbulatorPugnaPictura* p,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  vis);

/* omnia praeter personam et gigantem in indicem. Redde: quot vapores (vide
 * ambulator_pugna_pictura_vapores) */
i32
ambulator_pugna_pictura_locare (
    AmbulatorPugnaPictura* p,
            StatuaLocatae* index,
           constans Pugna* pugna,
           constans Pugna* prior,
      constans PugnaMores* mores,
                      f32  pars);

constans StatuaVapor*
ambulator_pugna_pictura_vapores (
    constans AmbulatorPugnaPictura* p);

/* locatam personae secundum pugnam mutare. FALSUM: hoc quadro
 * persona non pingitur (post vulnus micat) */
b32
ambulator_pugna_pictura_personam (
    AmbulatorPugnaPictura* p,
           constans Pugna* pugna,
           constans Pugna* prior,
      constans PugnaMores* mores,
                      f32  pars,
             StatuaLocata* locata);

/* corda plana super picturam, ab (x, y) dextrorsum: @plena rubra,
 * cetera ad @summam fusca */
vacuum
ambulator_pugna_corda_pingere (
    Mandata* md,
        s32  x,
        s32  y,
        s32  plena,
        s32  summa);

/* vita gigantis: linea ab (x, y), @latitudo lata; @pars 0 .. 1.
 * @gradus_ii, @gradus_iii: notae in linea. Fessus (occasio) flavet */
vacuum
ambulator_pugna_gigantem_pingere (
    Mandata* md,
        s32  x,
        s32  y,
        s32  latitudo,
        f32  pars,
        f32  gradus_ii,
        f32  gradus_iii,
        b32  apertus);

#endif /* AMBULATOR_PUGNA_PICTURA_H */
