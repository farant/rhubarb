/* ambulator_nexus_antra.h - ORA ANTRORUM: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -antra N       ORA ANTRORUM in rupibus terrae infinitae: I
 *                (ordinarium) portae lapideae cum facibus hic illic
 *                sub rupibus patent; per tenebras portae in hypogeum
 *                itur, quod quisque locus suum habet. Ad scalas
 *                sursum E aut bulla A (aut P, deinde Q) foras
 *                ducit, ante os idem. 0 nulla; II et III probationes:
 *                prope portam intrat ipsum,
 *                et automaton pugnat (II) aut mox exit (III).
 */
#ifndef AMBULATOR_NEXUS_ANTRA_H
#define AMBULATOR_NEXUS_ANTRA_H

/* <aedilis corpus="lib/ambulator_nexus_antra.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 antra;  /* -I: I nisi passus fixus */
} OptionesAntrorum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_antra_optiones (
    OptionesAntrorum* o);

#endif /* AMBULATOR_NEXUS_ANTRA_H */
