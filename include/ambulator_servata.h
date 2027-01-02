/* ambulator_servata.h - SERVATA PLURA: plagula una per personam, omnes
 * in directorio eodem
 *
 * Loculus primus plagula PRIMA est, quam ambulator semper habuit
 * (possessiones.volumen); ceteri iuxta eam "persona-2.volumen" ...
 * Plagula vetus ergo nec movetur nec mutatur, et programma vetus eam
 * adhuc invenit.
 *
 * Nihil hic deletur: quod removetur seponitur ("VIA.prior-N").
 *
 * USUS:
 *   ambulator_servata_legere(&s, prima);
 *   s.servata[k].via, s.servata[k].visum.p
 *   si (s.libera[ZEPHYRUM]) personae novae ibi scribendae
 */
#ifndef AMBULATOR_SERVATA_H
#define AMBULATOR_SERVATA_H

/* <aedilis corpus="lib/ambulator_servata.c"/> */

#include "latina.h"
#include "ludus_servatus.h"
#include "piscina.h"
#include "possessiones.h"

#define AMBULATOR_SERVATA_MAXIMA  XXXII
#define AMBULATOR_SERVATORUM_VIA  1024u

nomen structura {
                 character via[AMBULATOR_SERVATORUM_VIA];
    PossessionesConspectus visum;      /* numquam VACUUS */
} AmbulatorServatum;

nomen structura {
            character prima[AMBULATOR_SERVATORUM_VIA];
    AmbulatorServatum servata[AMBULATOR_SERVATA_MAXIMA];
                  i32 numerus;
                  i32 novissimum;      /* ultimo scriptum ex eis quae
                                        * legi possunt; 'numerus' si
                                        * nullum */
            character libera[AMBULATOR_SERVATORUM_VIA];
                                       /* loculus primus vacuus; ""
                                        * si omnes pleni */
} AmbulatorServata;

/* omnes loculos inspicere, ordine loculorum. @prima ipsa s->prima esse
 * potest. FALSUM: via nimis longa, @s vacuum */
b32
ambulator_servata_legere (
      AmbulatorServata* s,
    constans character* prima);

/* index servati cuius via haec est; s->numerus si nullum */
i32
ambulator_servatum_invenire (
    constans AmbulatorServata* s,
           constans character* via);

/* servatum seponere et omnia denuo legere. FALSUM: manet ubi est (ab
 * alio ludo tenetur, aut moveri non potest) */
b32
ambulator_servatum_seponere (
    AmbulatorServata* s,
                 i32  index,
             Piscina* piscina);

/* plagula @prima ab homine seposita est et abest: vetera iterum in eam
 * transferri non debent */
b32
ambulator_servata_prima_seposita (
    constans character* prima);

#endif /* AMBULATOR_SERVATA_H */
