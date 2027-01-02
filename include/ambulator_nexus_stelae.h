/* ambulator_nexus_stelae.h - LAPIDES SCRIPTI, VERBA ET LITTERAE
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris). Ipsi
 * lapides in ambulator_stelae.h; hic quae statum ludi tangunt.
 *
 * -stelae N      LAPIDES SCRIPTI in terra infinita: I (ordinarium;
 *                cum -passus 0) saxa sub musco hic illic et iuxta
 *                quaeque castra stant; bulla ictus prope ea ludum
 *                aperit (muscum tergere, litteram sequi), et littera
 *                cum possessionibus servatur. 0 nulli.
 * -stelarum-manus I  probatio: lapidem ante quem persona stat manus
 *                ficta aperit et ducit
 * -verba LISTA   verba inventa, quae glossam habent: "glans,emere"
 *                (linguae/iaponica/verba.tsv) aut "all"
 * -kana LISTA    litterae notae, quarum sonus videtur, aut "all"
 */
#ifndef AMBULATOR_NEXUS_STELAE_H
#define AMBULATOR_NEXUS_STELAE_H

/* <aedilis corpus="lib/ambulator_nexus_stelae.c"/> */

#include "latina.h"
#include "eventus.h"
#include "statua_pictura.h"
#include "moderamen.h"
#include "optiones_ludi.h"

structura Cursus;
structura Optiones;

nomen structura {
                   s64  stelae;  /* -I: I nisi passus fixus */
                   s64  manus;
    constans character* verba;  /* NIHIL nulla */
    constans character* kana;  /* NIHIL nullae */
} OptionesStelarum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_stelae_optiones (
    OptionesStelarum* o);

/* mundus stat: quae tenentur solvuntur */
vacuum
ambulator_nexus_stelae_incipere (
    structura Cursus* cursus);

/* dum lapis luditur omnia ei dantur. Redde: VERUM si captum est */
b32
ambulator_nexus_stelae_clavem (
              structura Cursus* cursus,
    constans Eventus* e);

b32
ambulator_nexus_stelae_notitiam (
              structura Cursus* cursus,
    ModeramenNotitia* notitia);

/* post castra: loca eorum vitantur */
vacuum
ambulator_nexus_stelae_parare (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* lapides: quid prope sit, quid ductum sit. Mus solum dum lapis
 * luditur videtur */
vacuum
ambulator_nexus_stelae_agere (
    structura Cursus* cursus,
       s64  ms);

/* super scaenam: lux litterarum, voces, monita */
vacuum
ambulator_nexus_stelae_pingere (
                   structura Cursus* cursus,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo);

/* -kana litterae aut "all": supra ea quae lusor didicit, etiam sine
 * castris (hortus lapidum) */
vacuum
ambulator_nexus_stelae_kana_addere (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* -verba "id,id" aut "all": supra ea quae lusor didicit */
vacuum
ambulator_nexus_stelae_eruditionem_addere (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* mercator de eis loquitur quae lusor didicit */
vacuum
ambulator_nexus_stelae_eruditionem_dare (
    structura Cursus* cursus);

/* bulla ictus: lapidem ante quem persona stat aperire, si licet.
 * VERUM si apertus est (tum mundus stat) */
b32
ambulator_nexus_stelae_aperire (
    structura Cursus* cursus);

#endif /* AMBULATOR_NEXUS_STELAE_H */
