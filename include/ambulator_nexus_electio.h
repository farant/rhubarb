/* ambulator_nexus_electio.h - INDEX PERSONARUM: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -electio N     INITIUM LUDI: I index personarum servatarum ante
 *                mundum (persona nova ibi creatur; Menu aut Esc ex
 *                mundo eo redit; G aut Y hortum lapidum eius aperit,
 *                ubi litterae inventae iterum ducuntur); 0 statim in
 *                mundum. Ordinarie I si
 *                homo ludit et nulla optio mundum eligit (tum mundus
 *                ordinarius est, vide _electionem_iudicare), aliter 0.
 *                Cum -occulta indicem monstrat solum si -possessiones
 *                viam dat
 * -persona T     figura lusoris (fox rabbit golem raccoon giraffe
 *                mushroom aviator); nihil in servato mutat
 * -figura VIA    figura ex plagula heroes/NOMEN.stml
 *                (heros_descriptio.h) pro quacumque electa; plagula mutata statim in ludo
 *                mutatur (heros_officina.h)
 */
#ifndef AMBULATOR_NEXUS_ELECTIO_H
#define AMBULATOR_NEXUS_ELECTIO_H

/* <aedilis corpus="lib/ambulator_nexus_electio.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
                   s64  electio;  /* -I ordinarie */
    constans character* persona;  /* NIHIL: servati */
    constans character* figura;   /* NIHIL: persona electa */
} OptionesElectionis;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_electio_optiones (
    OptionesElectionis* o);

/* verba quae tabula iudicare non potest. FALSUM: causa nominata */
b32
ambulator_nexus_electio_perficere (
    OptionesElectionis* o,
         OptionesCausa* causa);

#endif /* AMBULATOR_NEXUS_ELECTIO_H */
