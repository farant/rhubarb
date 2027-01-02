/* ambulator_nexus_aura.h - AURA, VENTUS, RES CADENTES: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -aura N        AURA COACTA (terra infinita): 0 serena, I nubila,
 *                II pluvia, III imber, IV nix; statim plena et non
 *                mutatur. Sine optione aura ex semine, tempore anni
 *                et parte diei eligitur et lente mutatur: solem
 *                obscurat, caelum et nebulam griseat, ventum auget;
 *                nix cadit solum cum ningit.
 * -cadentia N    RES CADENTES: I (ordinarium) nix hieme cadit et
 *                folia autumno ex arboribus latifoliis; in arca
 *                circa personam vivunt et eam sequuntur; 0 nullae.
 * -pulvis N      PULVIS SUB PEDIBUS: I (ordinarium) glebae parvae
 *                surgunt ubi persona ambulat, currit, descendit aut
 *                icit - pulvis coloris soli, nix hieme, guttae in
 *                vado; et nebula cum guttis ad lapsus fluminum; 0
 *                nullus.
 */
#ifndef AMBULATOR_NEXUS_AURA_H
#define AMBULATOR_NEXUS_AURA_H

/* <aedilis corpus="lib/ambulator_nexus_aura.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 aura;  /* genus coactum; -I ex semine */
    s64 nubes;  /* centesimae; -I ex aura */
    s64 nix;  /* centesimae; -I: nix plagulae mundi valet */
    s64 ventus;  /* centesimae unitatis, 0 nullus */
    s64 cadentia;
    s64 pulvis;
} OptionesAurae;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_aura_optiones (
    OptionesAurae* o);

#endif /* AMBULATOR_NEXUS_AURA_H */
