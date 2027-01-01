/* ambulator_nexus_stelae.h - LAPIDES ET VERBA: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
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
#include "optiones_ludi.h"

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

#endif /* AMBULATOR_NEXUS_STELAE_H */
