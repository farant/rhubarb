/* ambulator_nexus_memoriale.h - MEMORIALE ambulatoris: omnis ludus ex
 * quo servatum aperitur scribitur (memoriale.h), et homo signum
 * "mirum erat" ponit: clavis F6, aut baculi ambo simul pressi
 *
 * UBI: ~/.rhubarb/memorialia/ (cursus occulti in occulta/), aut
 * -memoriale DIR; '-' nusquam. Cum -passus nihil scribitur nisi
 * DIR datur. Numquam in repositorium: res hominis sunt.
 *
 * IN SERVATO NOVO: servatum transcribitur, antequam aperitur. Ludus
 * sine servato (probationes) a gradu primo scribitur.
 *
 * MENSURAE (lineae 'n'), ordo numerorum:
 *   persona       x y z (centesimae) facies (gradus decimae) celeritas
 *                 sursum (centesimae per s) status altitudo supra solum
 *                 (centesimae; -1 ignota)              vicies per s
 *   oculus        x y z gyrus inclinatio campus (centesimae): ut
 *                 pictum est                           vicies per s
 *   oculi causae  gyrus inclinatio petita, distantia, distantia
 *                 petita, elatio (centesimae), via clausa ms, angustiae
 *                 ms, velum caligo (centesimae), arcus, sectiones,
 *                 manus dextrorsum sursum (centesimae)  vicies per s
 *   circum        hora (bita f32), dies, tempus anni, hostes, silva,
 *                 schistus (centesimae; -1 ignotus)      semel per s
 * Seminibus et loco cetera circum (saxa, arbores) denuo gigni possunt.
 *
 * USUS (tools/ambulator.c):
 *   ambulator_nexus_memoriale_aperire(cursus, &optiones, commissum);
 *   ante servatum:   ambulator_nexus_memoriale_incipere(cursus, via);
 *   eventu quoque:   ambulator_nexus_memoriale_eventum(cursus, &e);
 *   moderamina:      dum (ambulator_nexus_memoriale_haurire(cursus, &n))
 *   ante gradum:     ambulator_nexus_memoriale_gradus(cursus, ms);
 *   post gradum:     ambulator_nexus_memoriale_curare(cursus, scaena)
 */
#ifndef AMBULATOR_NEXUS_MEMORIALE_H
#define AMBULATOR_NEXUS_MEMORIALE_H

/* <aedilis corpus="lib/ambulator_nexus_memoriale.c"/> */

#include "latina.h"
#include "ambulator_cursus.h"
#include "ambulator_optiones.h"
#include "eventus.h"
#include "moderamen.h"
#include "signatura.h"

/* ante servatum primum. @optiones et @commissum per cursum vivant */
vacuum
ambulator_nexus_memoriale_aperire (
                Cursus* cursus,
     constans Optiones* optiones,
    constans character* commissum);

vacuum
ambulator_nexus_memoriale_claudere (
    Cursus* cursus);

/* servatum @via (nondum apertum) mox luditur; memoriale prius
 * finitur */
vacuum
ambulator_nexus_memoriale_incipere (
                Cursus* cursus,
    constans character* via);

/* servatum clauditur */
vacuum
ambulator_nexus_memoriale_finire (
    Cursus* cursus);

vacuum
ambulator_nexus_memoriale_eventum (
              Cursus* cursus,
    constans Eventus* e);

/* notitia proxima ut ludus eam videat; cruda prius scribitur */
b32
ambulator_nexus_memoriale_haurire (
              Cursus* cursus,
    ModeramenNotitia* notitia);

vacuum
ambulator_nexus_memoriale_gradus (
    Cursus* cursus,
       s64  ms);

/* post gradum. Redde: VERUM si friatio status nunc debetur
 * (ambulator_nexus_memoriale_friationem) */
b32
ambulator_nexus_memoriale_curare (
                Cursus* cursus,
    constans character* scaena);

vacuum
ambulator_nexus_memoriale_friationem (
                Cursus* cursus,
    constans Signatura* signatura);

/* SIGNUM hominis; commentarius quoque secundas ultimas servat */
vacuum
ambulator_nexus_memoriale_signum (
                Cursus* cursus,
    constans character* causa);

/* "Bookmarked" breviter post signum, ubicumque homo est; intra quadrum
 * pictricis */
vacuum
ambulator_nexus_memoriale_pingere (
    Cursus* cursus);

#endif /* AMBULATOR_NEXUS_MEMORIALE_H */
