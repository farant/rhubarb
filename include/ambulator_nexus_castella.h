/* ambulator_nexus_castella.h - CASTELLA: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -castella 0|1  CASTELLA in terra infinita (castella-spec gradus VI;
 *                ordinarie 1): cellae situum, situs terrae aptati,
 *                formae humi et muri eorum (opus operarii per situm).
 *                -ad-castellum: initium iuxta situm proximum.
 * -castellum S   CASTELLUM RUINOSUM unum (castella-spec gradus IV),
 *                semine S, prope initium: forma humi
 *                eius in terram ponitur, muri pinguntur et ambulantur.
 *                -castelli-genus: 0 anulus, I promunturium, II rupes,
 *                III litus, IV specula (aliter e semine); -castelli-
 *                aetas: 0 novum .. XVI (ordinaria X); -castelli-lapis:
 *                0 granitum, I arenarius, II calcarius; -castelli-
 *                textura 0: colores plani sine tegulis. Initium XVI
 *                unitates ANTE PORTAM stat (sine porta: extra murum);
 *                -castelli-distantia N: centrum potius N unitates
 *                ante initium (-z)
 */
#ifndef AMBULATOR_NEXUS_CASTELLA_H
#define AMBULATOR_NEXUS_CASTELLA_H

/* <aedilis corpus="lib/ambulator_nexus_castella.c"/> */

#include "latina.h"
#include "optiones_ludi.h"
#include "terrenum.h"

structura Cursus;
structura Optiones;

nomen structura {
    s64 castella;  /* situs in terra */
    b32 ad_castellum;  /* initium iuxta proximum */
    s64 semen;  /* -I nullum */
    s64 genus;  /* -I e semine */
    s64 aetas;
    s64 lapis;
    s64 textura;  /* 0: colores plani */
    s64 distantia;  /* ab initio, -z */
} OptionesCastellorum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_castella_optiones (
    OptionesCastellorum* o);

/* -ad-castellum castella ipsa poscit. Semper VERUM */
b32
ambulator_nexus_castella_perficere (
    OptionesCastellorum* o);

/* castellum iussum AUT situs terrae infinitae, ante copias regionis
 * (tesserae, oves, sonus) */
vacuum
ambulator_nexus_castella_parare (
               structura Cursus* cursus,
    constans structura Optiones* optiones,
                  TerrenumRegio* regio);

/* cellae et muri prope focum et personam. OMNIS regio quae formas
 * castellorum tenet hic sequi debet (oves; sonus; limaces, castra,
 * corvi, antra, machina volans): quae omittitur castella deleta
 * monstrat */
vacuum
ambulator_nexus_castella_curare (
    structura Cursus* cursus,
                  f32 x,
                  f32 z,
                  f32 alter_x,
                  f32 alter_z);

#endif /* AMBULATOR_NEXUS_CASTELLA_H */
