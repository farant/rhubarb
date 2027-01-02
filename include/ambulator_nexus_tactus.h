/* ambulator_nexus_tactus.h - DIGITI IN VITRO: optiones initii, et
 * quomodo ludus bullas tactiles (ambulator_tactus.h) alat
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris)
 *
 * -tactus        bullae in vitro statim videntur et acta mensurae
 *                scribuntur (telephonum). Sine ea digitus nihilo minus
 *                valet, si fenestra digitos nuntiat
 *
 * USUS (ansa ludi, tools/ambulator.c):
 *   eventu quoque:     si (ambulator_nexus_tactus_eventum(cursus, &e))
 *                          perge;
 *   moderamina omnia:  dum (ambulator_nexus_tactus_haurire(cursus, &n))
 *   per gradum:        ambulator_nexus_tactus_curare(cursus);
 *   ante praesentare:  ambulator_nexus_tactus_pingere(cursus);
 */
#ifndef AMBULATOR_NEXUS_TACTUS_H
#define AMBULATOR_NEXUS_TACTUS_H

/* <aedilis corpus="lib/ambulator_nexus_tactus.c"/> */

#include "latina.h"
#include "ambulator_cursus.h"
#include "eventus.h"
#include "moderamen.h"
#include "optiones_ludi.h"

nomen structura {
    b32 tactus;
} OptionesTactus;

/* pars optionum; @o nullatur */
OptionesPars
ambulator_nexus_tactus_optiones (
    OptionesTactus* o);

/* ante ansam, tempore ludi incepto */
vacuum
ambulator_nexus_tactus_incipere (
                     Cursus* cursus,
    constans OptionesTactus* o);

/* VERUM: eventus digiti erat, ludo non tradatur */
b32
ambulator_nexus_tactus_eventum (
              Cursus* cursus,
    constans Eventus* e);

/* notitia proxima: digitorum, deinde moderaminum verorum */
b32
ambulator_nexus_tactus_haurire (
              Cursus* cursus,
    ModeramenNotitia* notitia);

/* quid persona nunc faciat: bullae eius; ictus in rotam apertam */
vacuum
ambulator_nexus_tactus_curare (
    Cursus* cursus);

/* ante visorem curandum: "Throw" et "Weapon" telum promunt, quod paulo
 * post ipsum conditur. Redde: iactus tenetur */
b32
ambulator_nexus_tactus_telum (
    Cursus* cursus,
       b32  licet,
       f32  secundae);

/* bullae super omnia, intra quadrum pictricis */
vacuum
ambulator_nexus_tactus_pingere (
    Cursus* cursus);

/* quadrum praesentatum in acta mensurae */
vacuum
ambulator_nexus_tactus_mensurare (
    Cursus* cursus);

#endif /* AMBULATOR_NEXUS_TACTUS_H */
