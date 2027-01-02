/* ambulator_nexus_servata.h - SERVATA: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -possessiones VIA  quidquid lusor habet (glandes, res emptae,
 *                asseclae, artes) in VIA servatur. Ordinarie
 *                DOMUS/.rhubarb/servata/ambulator/possessiones.volumen,
 *                quo vetus build/ambulator/possessiones.volumen semel
 *                transfertur. Sine hac optione nihil legitur nec
 *                scribitur cum -occulta, -ficta, -secundae, -passus
 *                aut -fumus: probationes servatum hominis non tangunt
 *                Personae ceterae iuxta eam sunt (persona-2.volumen
 *                ... persona-32.volumen: ambulator_servata.h); sine
 *                indice novissima earum luditur
 */
#ifndef AMBULATOR_NEXUS_SERVATA_H
#define AMBULATOR_NEXUS_SERVATA_H

/* <aedilis corpus="lib/ambulator_nexus_servata.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

structura Cursus;

nomen structura {
    constans character* possessiones;  /* NIHIL: ut editiones */
} OptionesServatorum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_servata_optiones (
    OptionesServatorum* o);

/* quod lusor habet in plagulam, si quid mutatum est */
vacuum
ambulator_nexus_servata_condere (
    structura Cursus* cursus);

/* locus personae cum possessionibus servandus */
vacuum
ambulator_nexus_servata_locum_notare (
    structura Cursus* cursus,
       f32  x,
       f32  z);

#endif /* AMBULATOR_NEXUS_SERVATA_H */
