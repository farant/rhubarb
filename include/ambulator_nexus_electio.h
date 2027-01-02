/* ambulator_nexus_electio.h - INDEX PERSONARUM et hortus lapidum
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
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
#include "eventus.h"
#include "moderamen.h"
#include "optiones_ludi.h"

structura Cursus;
structura Optiones;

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

/* INITIUM LUDI claves et notitias omnes capit dum patet; ligamina
 * eadem ac tabellae artium. Redde: VERUM si captum est */
b32
ambulator_nexus_electio_clavem (
    structura Cursus* cursus,
    constans Eventus* e);

b32
ambulator_nexus_electio_notitiam (
             structura Cursus* cursus,
    constans ModeramenNotitia* n);

/* cum index patet, persona per claves [ ] non mutatur: servati est */
b32
ambulator_nexus_electio_clavem_tacere (
    constans structura Cursus* cursus,
             constans Eventus* e);

/* figura a homine electa; ignota (servatum vetus): ut erat */
vacuum
ambulator_nexus_electio_personam_ponere (
      structura Cursus* cursus,
    constans character* titulus);

/* mundus ut initio: limaces, vita, tabernae. Diem _diem_reddere
 * ponit */
vacuum
ambulator_nexus_electio_mundum_renovare (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* index patet: quae tenentur ictus non sunt */
vacuum
ambulator_nexus_electio_monstrare (
      structura Cursus* cursus,
    constans character* via);

/* e mundo in indicem: servatum conditum est et liberum */
vacuum
ambulator_nexus_electio_redire (
    structura Cursus* cursus);

/* persona in mundum alium it quam qui patet: cursus finiendus. FALSUM:
 * idem mundus */
b32
ambulator_nexus_electio_mundum_mutare (
    structura Cursus* cursus);

/* post mundum et pictricem paratam. Index sine pictrice monstrari non
 * potest: tum novissima persona statim luditur */
vacuum
ambulator_nexus_electio_incipere (
    structura Cursus* cursus);

vacuum
ambulator_nexus_electio_hortum_e_mundo (
    structura Cursus* cursus);

/* sub velo nigro: servatum personae electae aperitur, hortus lapidum
 * eius patet. Cum -kana hortus litteras quoque additas monstrat, sed
 * tum nihil horti servatur */
vacuum
ambulator_nexus_electio_hortum_intrare (
    structura Cursus* cursus);

vacuum
ambulator_nexus_electio_hortum_agere (
    structura Cursus* cursus,
                  s64 ms);

#endif /* AMBULATOR_NEXUS_ELECTIO_H */
