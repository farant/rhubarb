/* ambulator_nexus_oppidum.h - OPPIDUM ET VICANI: homines et lumina
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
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
#include "terrenum.h"
#include "oppidum_munia.h"
#include "statua_pictrix.h"
#include "optiones_ludi.h"

structura Cursus;
structura Optiones;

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

/* MUNIA oppidi (-munia 1): puteus, officinae, chors. Loca oppido dantur
 * antequam statuae eius struuntur, ne supellex aut fenestrae ibi sint */
OppidumMunia*
ambulator_nexus_oppidum_munia_parare (
    structura Cursus* cursus);

vacuum
ambulator_nexus_oppidum_parare (
              structura Cursus* cursus,
    constans structura Optiones* optiones);

/* -vicani: homines in viis oppidi */
vacuum
ambulator_nexus_oppidum_vicanos_parare (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* -oppidum: consilium et solum eius, antequam terra vivit. Sine
 * -oppidi-sedes mundus probationis; aliter locus oppidi primi in
 * insula (ambulator_sedes), postquam regio tota parata est */
b32
ambulator_nexus_oppidum_locare (
               structura Cursus* cursus,
    constans structura Optiones* optiones,
        TerrenumRegio* regio);

/* domus oppidi vere pictae? (positas esse non satis: alius opera posita
 * substituere potest) */
vacuum
ambulator_nexus_oppidum_domus_numerare (
    structura Cursus* cursus);

/* domus quae nunc pinguntur numerari possint (-_domus_numerare) */
vacuum
ambulator_nexus_oppidum_observare (
    structura Cursus* cursus);

/* partes oppidi accessu parare, discessu mutare: a puncto propiore
 * (focus picturae aut persona). Redde: VERUM si opera iterum tradenda
 * sunt */
b32
ambulator_nexus_oppidum_curare (
    structura Cursus* cursus,
       f32  x,
       f32  z,
       f32  gressus_x,
       f32  gressus_z);

/* partes relictae: cum nullum opus terrae eas legere potest */
vacuum
ambulator_nexus_oppidum_purgare (
    structura Cursus* cursus);

/* vicani solum dum oppidum onustum est vivunt et pinguntur: qui longe
 * abest eos videre non potest */
b32
ambulator_nexus_oppidum_vicani_vigent (
    constans structura Cursus* cursus);

b32
ambulator_nexus_oppidum_vicanos_curare (
    structura Cursus* cursus,
       s64  ms);

/* campanae: hora ludi, auditor quo oculus spectat (ut _sonum_curare) */
b32
ambulator_nexus_oppidum_campanam_curare (
    structura Cursus* cursus,
       s64  ms);

/* fumus oppidi post vapores lapsuum, quantum loci restat */
vacuum
ambulator_nexus_oppidum_fumaria_addere (
              structura Cursus* cursus,
    StatuaPictrixLux* lux);

b32
ambulator_nexus_oppidum_in_vico (
    constans structura Cursus* cursus);

/* quod homo aut optio nunc vult; res parantur cum primum poscuntur */
vacuum
ambulator_nexus_oppidum_lumina_eligere (
    structura Cursus* cursus);

vacuum
ambulator_nexus_oppidum_lumina_locare (
    structura Cursus* cursus);

/* quod stat in cellas venit: solum, rupes, saxa, arbores, opera quae
 * tesserae ferunt */
vacuum
ambulator_nexus_oppidum_lumina_accendere (
              structura Cursus* cursus,
    StatuaPictrixLux* lux);

#endif /* AMBULATOR_NEXUS_OPPIDUM_H */
