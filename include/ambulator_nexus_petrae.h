/* ambulator_nexus_petrae.h - PETRAE: granitum, schistus, tofus, saxa
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
 *
 * Materiae rupium terreni semel generantur et tesseris dantur; coni
 * tofi et moles graniti opera fixa sunt; formae schisti et graniti
 * insulae in operariis fiunt et quoque quadro curantur
 */
#ifndef AMBULATOR_NEXUS_PETRAE_H
#define AMBULATOR_NEXUS_PETRAE_H

/* <aedilis corpus="lib/ambulator_nexus_petrae.c"/> */

#include "latina.h"
#include "ambulator_schisti.h"
#include "statua.h"
#include "terrenum.h"

structura Cursus;
structura Optiones;

/* statua situs deletur: res eius in machina solvuntur */
vacuum
ambulator_nexus_petrae_statua_dimissa (
             vacuum* ctx,
    constans Statua* statua);

/* tegulam graniti semel generare (rupes terreni et muri castelli
 * eam communicant). Redde: FALSUM si deficit */
b32
ambulator_nexus_petrae_tegulam_generare (
    structura Cursus* cursus);

vacuum
ambulator_nexus_petrae_rupem_parare (
    structura Cursus* cursus);

/* -schistus N: N centesimae terrae schistum in rupibus vestitis habent
 * (terrenum_petra.h). Sine optione: granitum ubique, ut semper */
vacuum
ambulator_nexus_petrae_schistum_parare (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* -tofus N: N centesimae terrae tofum habent (terrenum_tofus.h) */
vacuum
ambulator_nexus_petrae_tofum_parare (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* CONI tofi (-locus-tofi coni): formae paucae saepius positae, quaeque
 * a strato pileorum pendens. Opera fixa sunt: ante tesseras */
vacuum
ambulator_nexus_petrae_conos_parare (
    structura Cursus* cursus);

/* MOLES graniti (-locus-graniti): opera fixa ante tesseras, ut coni
 * tofi */
vacuum
ambulator_nexus_petrae_moles_parare (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* si nullum saxum gignitur, saxa terreni ut antea manent */
vacuum
ambulator_nexus_petrae_saxa_parare (
    structura Cursus* cursus);

/* pinnae et iuga schisti: loca ex insula, formae in operariis */
vacuum
ambulator_nexus_petrae_schisti_parare (
    structura Cursus* cursus,
       TerrenumRegio* regio);

/* tholi graniti: ut supra; operarius suus unus, ne solum propinquum
 * moretur */
vacuum
ambulator_nexus_petrae_graniti_parare (
    structura Cursus* cursus,
       TerrenumRegio* regio);

/* schistus et granitum */
vacuum
ambulator_nexus_petrae_formas_notare (
             structura Cursus* cursus,
           constans character* saxum,
    constans AmbulatorSchisti* s);

vacuum
ambulator_nexus_petrae_formas_procul_addere (
             structura Cursus* cursus,
    constans AmbulatorSchisti* s);

/* VERUM: copia formarum mutata est */
b32
ambulator_nexus_petrae_curare (
    structura Cursus* cursus,
                  f32 x,
                  f32 z);

#endif /* AMBULATOR_NEXUS_PETRAE_H */
