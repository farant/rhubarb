/* ambulator_nexus_pugna.h - LIMACES ET CERTAMEN: certamen sub caelo
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
 *
 * -pugna N       LIMACES ET CERTAMEN in terra infinita: I
 *                (ordinarium) limaces caeruleae in locis apertis
 *                habitant et personam petunt; cetera animalia ictus
 *                neglegunt. J, X (extra murum) aut bulla X ferit
 *                (ter: catena; in aere: impressio), F aut B limace
 *                petente vitat. Corda sub signis ictus; sine cordibus
 *                persona paulum iacet, deinde ibidem surgit. Tempus
 *                anni tunc crux sursum mutat (aut clavis
 *                k), aciem clavis b. Baculus dexter pressus aut U
 *                tabellam artium aperit; victi experientiam dant
 *                (artes.experientia.*). Raro, in locis solis sub
 *                rupibus, GIGAS muscosus ut acervus saxorum iacet et surgit
 *                si accedis (mores gigas.*; quam crebro: gigantes.pars).
 *                0: nulla, claves ut antea. Cum
 *                -passus ordinarie 0.
 */
#ifndef AMBULATOR_NEXUS_PUGNA_H
#define AMBULATOR_NEXUS_PUGNA_H

/* <aedilis corpus="lib/ambulator_nexus_pugna.c"/> */

#include "latina.h"
#include "eventus.h"
#include "moderamen.h"
#include "optiones_ludi.h"
#include "statua_pictrix.h"

structura Cursus;
structura Optiones;

nomen structura {
    s64 pugna;  /* -I: I nisi passus fixus */
} OptionesPugnae;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_pugna_optiones (
    OptionesPugnae* o);

vacuum
ambulator_nexus_pugna_telum_solvere (
    structura Cursus* cursus);

/* pugna absente bulla ictus tamen emit et lapides aperit */
b32
ambulator_nexus_pugna_bulla_ictus_valet (
    constans structura Cursus* cursus);

/* bulla ictus: apud mercem emit, ad lapidem scriptum eum aperit, alibi
 * ferit */
vacuum
ambulator_nexus_pugna_ferire (
    structura Cursus* cursus);

/* TELUM SUB CAELO: persona foris est, tormentum quiescit */
b32
ambulator_nexus_pugna_telum_licet (
    constans structura Cursus* cursus);

vacuum
ambulator_nexus_pugna_telum_commutare (
    structura Cursus* cursus);

/* BULLAE SUB CAELO, quas ambulator aliter legit (@pressae: modo
 * depressae). Y telum promit et condit, LB et RB telum mutant; crux
 * dextra machinam volantem vocat (ambulator_nexus_aliger_bullas), crux
 * sinistra rotam iussuum aperit, crux deorsum ornatum personae mutat
 * (_bullam_temporis_capere); tormentum in rota est. Telo prompto RT
 * iacit et LT adducit: tum persona sponte currit nisi iacit aut
 * adducit */
i32
ambulator_nexus_pugna_bullas_teli (
                     structura Cursus* cursus,
    constans ModeramenLectio* lectio,
                        i32  bullae,
                        i32  pressae);

/* Q telum promit et condit, C iacit (conditum promit), Z adducit,
 * ',' et '.' telum mutant; H tormentum est, C ambulatori. Redde: VERUM
 * si clavis consumpta */
b32
ambulator_nexus_pugna_clavem_teli (
     structura Cursus* cursus,
    Eventus* e);

/* J, et X extra murum: ictus. Redde: VERUM si clavis consumpta */
b32
ambulator_nexus_pugna_clavem (
              structura Cursus* cursus,
    constans Eventus* e);

vacuum
ambulator_nexus_pugna_gigantem_parare (
    structura Cursus* cursus);

/* figurae comitum; plagula deest: forma ex codice */
vacuum
ambulator_nexus_pugna_asseclas_parare (
    structura Cursus* cursus);

/* pugna nova, et ludi initio et cum alia persona e servatis intrat:
 * incipere omnia delet, ergo vocanda hic solum iunguntur */
vacuum
ambulator_nexus_pugna_incipere (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* res emptae in corpus personae: eaedem ac in hypogeo */
vacuum
ambulator_nexus_pugna_auctus_ferre (
    structura Cursus* cursus);

/* ante mundum (_personam_promovere). Redde: pingendum */
b32
ambulator_nexus_pugna_curare (
    structura Cursus* cursus,
       s64  ms);

/* statuae quadri aliae: persona denuo legenda (priores mortuae) */
vacuum
ambulator_nexus_pugna_personam_ponere (
    structura Cursus* cursus);

/* pulvis pugnae post vapores lapsuum, quantum loci restat */
vacuum
ambulator_nexus_pugna_vapores_addere (
              structura Cursus* cursus,
    StatuaPictrixLux* lux);

/* 0 .. I: quantum gigas vigilans oculum removerit */
f32
ambulator_nexus_pugna_recessus (
    constans structura Cursus* cursus);

/* gigas vigilans maior est quam ut in quadro sit: oculus leniter
 * sursum spectat, persona infra medium stat */
vacuum
ambulator_nexus_pugna_suspicere (
    constans structura Cursus* cursus,
       StatuaOculus* oculus);

/* experientia sub caelo collecta; gradus novus statim servatur */
b32
ambulator_nexus_pugna_victoriam_curare (
    structura Cursus* cursus,
       b32  victus_prior,
       s64  ms);

#endif /* AMBULATOR_NEXUS_PUGNA_H */
