/* <aedilis corpus="lib/ambulator_pugna_sonus.c"/> */
/* ambulator_pugna_sonus.h - soni certaminis in mundo ambulatoris
 *
 * Sonitus idem ac in harena (harena_sonus.h), per exitum quem sonus
 * ambiens ambulatoris iam tenet; clausus exitus: silentium. Limax
 * procul saliens quietius sonat.
 */

#ifndef AMBULATOR_PUGNA_SONUS_H
#define AMBULATOR_PUGNA_SONUS_H

#include "latina.h"
#include "pugna.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"

/* unus per genus eventus, et ictus magnus */
#define AMBULATOR_PUGNAE_SONI  XXIV

nomen structura {
    SonusBrevis breves[AMBULATOR_PUGNAE_SONI];
    SonusBrevis nummus;
} AmbulatorPugnaSonus;

/* @ambiens iam initiatus */
vacuum
ambulator_pugna_sonum_parare (
    AmbulatorPugnaSonus* s,
           SonusAmbiens* ambiens);

/* post gradum quemque pugnae */
vacuum
ambulator_pugna_sonum_gradui (
    constans AmbulatorPugnaSonus* s,
                    SonusAmbiens* ambiens,
                  constans Pugna* pugna);

/* glans capta */
vacuum
ambulator_pugna_nummum_sonare (
    constans AmbulatorPugnaSonus* s,
                    SonusAmbiens* ambiens);

#endif /* AMBULATOR_PUGNA_SONUS_H */
