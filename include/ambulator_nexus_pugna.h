/* ambulator_nexus_pugna.h - LIMACES ET CERTAMEN: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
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
#include "optiones_ludi.h"

structura Cursus;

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

#endif /* AMBULATOR_NEXUS_PUGNA_H */
