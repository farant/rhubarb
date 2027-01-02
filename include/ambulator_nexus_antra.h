/* ambulator_nexus_antra.h - ORA ANTRORUM: portae et hypogea
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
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

structura Cursus;

nomen structura {
    s64 antra;  /* -I: I nisi passus fixus */
} OptionesAntrorum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_antra_optiones (
    OptionesAntrorum* o);

/* hypogeum: lux vera ut in conclavibus electa, sed pictura simplex
 * veterem servat. Extra quadrum */
vacuum
ambulator_nexus_antra_lumen_curare (
    structura Cursus* cursus);

/* persona per portam in tenebras it: velum clauditur, sub nigro
 * ambulator_nexus_antra_intrare. In probationibus prope stare satis
 * est */
b32
ambulator_nexus_antra_os_curare (
    structura Cursus* cursus);

vacuum
ambulator_nexus_antra_intrare (
    structura Cursus* cursus);

/* gradus quadri dum in hypogeo: mundus exterior stat */
vacuum
ambulator_nexus_antra_agere (
    structura Cursus* cursus,
       s64  ms);

#endif /* AMBULATOR_NEXUS_ANTRA_H */
