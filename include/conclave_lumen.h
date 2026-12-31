/* conclave_lumen.h - LUX CONCLAVIS: lucernae umbras molles iaciunt et
 * lux a parietibus redit, duabus viis (lux_resultans.h)
 *
 * Quod diu computatur (cellae ex statuis; memoria) OPUS est in filo
 * operario (opifices.h): ludus interim lucem priorem pingit et nihil
 * exspectat. Ergo conclave antequam intratur paratur, et ianua mota
 * (petitio iterata) quadrum nullum moratur: umbrae statim vera sunt, lux
 * reflexa paucis quadris post sequitur.
 *
 * CLARITAS una scala est quam homo eligit: 0 obscurum et calidum
 * (flammae solae et quod parietes reddunt), I clarum (lux aequabilis
 * tota addita).
 *
 * USUS:
 *   l = conclave_lumen_creare(piscina, pictrix, opifices);
 *   conclave_lumen_petere(l, &conclave, locatae, numerus, ad, via);
 *   dum (!conclave_lumen_curare(l)) quadrum proximum;
 *   quoque quadro, INTRA quadrum, ante scaenam:
 *     lux = conclave_lux(&conclave, &status);
 *     conclave_lumen_accendere(l, &conclave, &status, ad, 0.25f, &lux);
 */
#ifndef CONCLAVE_LUMEN_H
#define CONCLAVE_LUMEN_H

/* <aedilis corpus="lib/conclave_lumen.c"/> */

#include "latina.h"
#include "conclave.h"
#include "conclave_visus.h"
#include "opifices.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"
#include "stereometria.h"

/* quot statuae locum fingant (parietes, res fixae, valva) */
#define CONCLAVE_LUMINIS_LOCATAE  IV
#define CONCLAVE_LUMINIS_CLARITAS 0.25f

/* unde lux reflexa veniat */
enumeratio {
    CONCLAVE_LUMEN_NULLUM = 0,
    CONCLAVE_LUMEN_CASCADAE,   /* in machina quoque quadro */
    CONCLAVE_LUMEN_MEMORIA     /* semel, pro machinis debilibus */
};

nomen structura ConclaveLumen ConclaveLumen;

/* @opifices: NIHIL: opus in filo vocantis currit (instrumenta).
 * Redde: NIHIL si argumentum deest aut machina negat */
ConclaveLumen*
conclave_lumen_creare (
    Piscina* piscina,
    Pictrix* pictrix,
   Opifices* opifices);

/* opus currens exspectat */
vacuum
conclave_lumen_destruere (
    ConclaveLumen* l);

/* conclave relinquitur: lux eius deletur. Redde: FALSUM dum opus statuas
 * adhuc legit: statuae maneant, iterum proximo quadro vocetur */
b32
conclave_lumen_solvere (
    ConclaveLumen* l);

/* locus novus aut mutatus (ianua mota, via alia). Lux prior manet donec
 * nova parata est.
 *
 * @locatae: ad CONCLAVE_LUMINIS_LOCATAE; statuae et matrices vivant et
 *     non mutentur donec conclave_lumen_solvere VERUM reddit
 * @ad_lucem: ad solem aut lunam, axes conclavis
 * @via: CONCLAVE_LUMEN_CASCADAE aut _MEMORIA
 *
 * Redde: FALSUM si opus prius nondum messum est (iterum voca) aut
 * argumentum pravum */
b32
conclave_lumen_petere (
             ConclaveLumen* l,
         constans Conclave* c,
     constans StatuaLocata* locatae,
                       i32  numerus,
        StereometriaVector  ad_lucem,
                       s32  via);

/* quoque quadro: opus finitum metitur. Redde: VERUM si nihil exspectatur
 * (etiam si lux fieri non potuit) */
b32
conclave_lumen_curare (
    ConclaveLumen* l);

/* via quae nunc lucet; NULLUM: nulla */
s32
conclave_lumen_via (
    constans ConclaveLumen* l);

/* foci @lux umbras et flammam accipiunt, lux reflexa computatur et in
 * @lux ponitur, lux aequabilis per @claritas minuitur. Foci quos
 * conclave non habet (fax lusoris) ad duos quoque reflectuntur.
 *
 * @lux: ex conclave_lux, focis alienis post additis licet
 * Redde: FALSUM si lux reflexa nulla est; tum @lux solum umbras et
 * flammam accepit */
b32
conclave_lumen_accendere (
            ConclaveLumen* l,
        constans Conclave* c,
  constans ConclaveStatus* status,
       StereometriaVector  ad_lucem,
                      f32  claritas,
         StatuaPictrixLux* lux);

/* machina graphica periit: ansae sine solutione deponuntur, lux iterum
 * petenda est */
vacuum
conclave_lumen_oblivisci (
    ConclaveLumen* l);

#endif /* CONCLAVE_LUMEN_H */
