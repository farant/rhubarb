/* ambulator_nexus_viae.h - VIAE ET VIATORES: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -viae N        VIAE (ambulator_viae.h) in insula nova: I (ordinarium;
 *                cum -passus 0) viae inter oppida, portum, fodinas,
 *                castella in solo iacent, cum pontibus, vadis,
 *                miliariis; 0 nullae. Extra insulam nihil agit
 * -viatores N    VIATORES in viis (viatores.h): quot; ordinarium
 *                XLVIII, cum -passus 0. Sine viis nulli
 */
#ifndef AMBULATOR_NEXUS_VIAE_H
#define AMBULATOR_NEXUS_VIAE_H

/* <aedilis corpus="lib/ambulator_nexus_viae.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 viae;  /* -I: I nisi passus fixus */
    s64 viatores;  /* -I: XLVIII nisi passus fixus */
} OptionesViarum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_viae_optiones (
    OptionesViarum* o);

#endif /* AMBULATOR_NEXUS_VIAE_H */
