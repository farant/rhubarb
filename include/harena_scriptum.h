/* harena_scriptum.h - MOLAE PER SCRIPTUM: plagula C89 dum luditur
 * interpretata dicit quomodo trabes pontium vertantur
 *
 * Quae scriptum a ludo petat aut ei det, in capite
 * scripta/mola_insidians.c dicitur; quid scriptum sit, in
 * scriptum_ludi.h. Sine scripto, aut cum scriptum sistitur, molae
 * vertuntur ut solent.
 *
 * Plagula quoque semisecundo ludi inspicitur. Memoria scripti cum solo
 * mutatur vacatur, cum scripto mutato manet.
 *
 * USUS:
 *   hs = harena_scriptum_creare(piscina, machinae, "scripta/x.c");
 *   quoque gradu: harena_scriptum_curare(hs);
 *   harena_scriptum_nuntius(hs) monstrandus est ("": nihil)
 *   harena_scriptum_destruere(hs);
 */
#ifndef HARENA_SCRIPTUM_H
#define HARENA_SCRIPTUM_H

/* <aedilis corpus="lib/harena_scriptum.c"/> */

#include "latina.h"
#include "harena_machinae.h"
#include "piscina.h"

#define HARENA_SCRIPTUM_INSPECTIO  XXX     /* gradus */
#define HARENA_SCRIPTUM_NUNTIUS    240     /* gradus quibus manet */

nomen structura HarenaScriptum HarenaScriptum;

/* NIHIL si memoria deficit; plagula prava ludum non impedit: nuntius
 * causam dicit et plagula emendata sumitur */
HarenaScriptum*
harena_scriptum_creare (
               Piscina* piscina,
        HarenaMachinae* machinae,
    constans character* via);

vacuum
harena_scriptum_destruere (
    HarenaScriptum* hs);

/* ante gradum ludi */
vacuum
harena_scriptum_curare (
    HarenaScriptum* hs);

/* Anglice, lusori: receptum aut causa (haec manet donec emendatur) */
constans character*
harena_scriptum_nuntius (
    constans HarenaScriptum* hs);

/* vocationes et instructiones ab initio */
vacuum
harena_scriptum_census (
    constans HarenaScriptum* hs,
                        i64* vocationes,
                        i64* instructiones);

#endif /* HARENA_SCRIPTUM_H */
