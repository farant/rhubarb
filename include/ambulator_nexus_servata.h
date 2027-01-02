/* ambulator_nexus_servata.h - SERVATA: plagula personae
 * aperitur, conditur, clauditur
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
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
structura Optiones;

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
                  f32 x,
                  f32 z);

/* servatum relinquitur: conditur, clauditur, nihil habetur */
vacuum
ambulator_nexus_servata_claudere (
    structura Cursus* cursus);

/* plagula tenta aut laesa manet ut est: hoc cursu nihil servatur */
b32
ambulator_nexus_servata_aperire (
      structura Cursus* cursus,
    constans character* via);

/* dum hic cursus non servatur, causa in summo schirmo stat, in omni
 * parte ludi; aliter nihil pingitur */
vacuum
ambulator_nexus_servata_defectum_pingere (
    structura Cursus* cursus);

/* via data ipsa aperitur; servata hominis: novissimum, aut index */
vacuum
ambulator_nexus_servata_parare (
               structura Cursus* cursus,
    constans structura Optiones* optiones);

/* quoque quadro, postquam dies personae positus est: dies mundi in
 * possessiones. Velo moto exspectatur: tempus anni nondum mutatum est.
 * Dies novus aut tempus novum statim in plagulam it */
vacuum
ambulator_nexus_servata_diem_curare (
    structura Cursus* cursus);

/* locus in quo lusor ultimum stetit huius mundi est */
b32
ambulator_nexus_servata_locus_valet (
    constans structura Cursus* cursus);

#endif /* AMBULATOR_NEXUS_SERVATA_H */
