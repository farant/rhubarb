/* ambulator_nexus_aquae.h - AQUAE: flumina, lapsus, librae, mare
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
 *
 * Aqua orbis, rivi loci tofi, aqua scaenae probationis: copiae
 * pictricis semel fiunt, quadro quoque in lucem ponuntur
 */
#ifndef AMBULATOR_NEXUS_AQUAE_H
#define AMBULATOR_NEXUS_AQUAE_H

/* <aedilis corpus="lib/ambulator_nexus_aquae.c"/> */

#include "latina.h"
#include "statua_pictrix.h"

structura Cursus;

/* texturam librarum solvere; libra ipsa cum piscina orbis manet */
/* post pictrix_restituere: aquae terrae quadro proximo denuo fiunt,
 * aqua scaenae probationis abest */
vacuum
ambulator_nexus_aquae_oblivisci (
    structura Cursus* cursus);

vacuum
ambulator_nexus_aquae_solvere (
    structura Cursus* cursus);

/* aqua, ventus, caelum nocturnum terrae infinitae */
vacuum
ambulator_nexus_aquae_in_lucem (
    structura Cursus* cursus,
    StatuaPictrixLux* lux);

#endif /* AMBULATOR_NEXUS_AQUAE_H */
