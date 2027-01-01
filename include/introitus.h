/* introitus.h - INTROITUS LUDI: principale ludi unde systema vult
 *
 * In mensa principale programma ipsum est et ludus ansam suam tenet.
 * iOS filum principale sibi vindicat (UIApplicationMain numquam redit)
 * et fenestram dat cum vult. Hic ludus utrobique IDEM manet: functio
 * eius vocatur cum fenestra aperiri potest, ansam suam tenet, et
 * fenestra_perscrutari_eventus systemati tempus reddit.
 *
 * iOS (lib/introitus_ios.m): functio semel vocatur, scaena parata.
 * HOME = <app>/Library/Application Support (servata ibi, copia
 * securitatis comprehensa), directorium currens = <app>/Library/Caches
 * (build/umbratores et similia: systema ea delere potest). Cum functio
 * redit, processus exit.
 *
 * USUS:
 *   integer principale (integer argc, character** argv)
 *   {
 *       redde introitus_currere(argc, argv, _ludus);
 *   }
 */

#ifndef INTROITUS_H
#define INTROITUS_H

#include "latina.h"

nomen integer (*IntroitusFunctio)(
      integer   argc,
    character** argv);

/* Redde: quod functio reddit (iOS: numquam redit) */
integer
introitus_currere (
             integer   argc,
           character** argv,
    IntroitusFunctio   functio);

#endif /* INTROITUS_H */
