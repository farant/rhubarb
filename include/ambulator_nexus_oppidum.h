/* ambulator_nexus_oppidum.h - OPPIDUM ET VICANI: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -oppidum N     OPPIDUM in clivo: semen N; 0 nullum. Sine optione: in
 *                insula nova II in rupe fluminis (ut -oppidi-sedes 1),
 *                alibi et cum -passus nullum. Locus servatus qui nunc
 *                in pariete aut sub terra est ad proximum liberum
 *                movetur
 * -oppidi-sedes N  I: oppidum in loco eius in insula nova; 0: -oppidum
 *                N in mundo probationis stat
 * -lumina-foris N OPPIDUM NOCTU ET FOCULUS (ambulator_lumina.h):
 *                0 nihil, 1 res fulgent, 2 lucem dant et umbras
 *                iaciunt, 3 lux a rebus redit. Sine optione
 *                "pictura.nox" tabulae communis valet (ordinarie 3)
 * -foculus 1     cum -lumina-foris: foculus ante initium ardet
 */
#ifndef AMBULATOR_NEXUS_OPPIDUM_H
#define AMBULATOR_NEXUS_OPPIDUM_H

/* <aedilis corpus="lib/ambulator_nexus_oppidum.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 semen;  /* 0 nullum; -I: _optiones_oppidum iudicat */
    s64 sedes;  /* I: in ora rupis insulae; 0: mundus probationis */
    s64 directio;  /* 0: +z */
    s64 lapides;  /* unitates; 0 nullae; in tubere numquam */
    s64 munia;  /* puteus et pistrinum */
    s64 vicani;
    s64 fumaria;
    s64 oculus;  /* 0: oculus vetus in vicis */
    s64 lumina;  /* AMBULATOR_LUMINA_*; -I: ex tabula */
    s64 foculus;
} OptionesOppidi;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_oppidum_optiones (
    OptionesOppidi* o);

#endif /* AMBULATOR_NEXUS_OPPIDUM_H */
