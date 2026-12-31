/* ambulator_pedes.h - pedes lusoris clivo et scalis ambulatoris se
 * aptant (pedes.h)
 *
 * SOLA PICTURA: matrices exscribuntur, corpus (mundus.h) tantum
 * legitur. Solum ex tabula gressus venit, eadem quam corpus calcat.
 *
 * Valet dum corpus stat, ambulat, currit aut modo descendit; in aere,
 * aqua alta, muro, ictu, volatu positura cycli manet. Figura sine
 * genibus aut pedibus notis manet ut est.
 *
 * USUS, quoque quadro, post habitus ceteros, ante pannum:
 *   (vacuum)ambulator_pedes_aptare(p, &lusor->corpus, solum, tituli,
 *       nunc, &l);
 *   statua figurae mutata: ambulator_pedes_exuere(p);
 */
#ifndef AMBULATOR_PEDES_H
#define AMBULATOR_PEDES_H

/* <aedilis corpus="lib/ambulator_pedes.c"/> */

#include "latina.h"
#include "chorda.h"
#include "mundus.h"
#include "mundus_solum.h"
#include "piscina.h"
#include "statua_pictura.h"

nomen structura AmbulatorPedes AmbulatorPedes;

/* NIHIL si memoria deficit; tum cetera nihil faciunt */
AmbulatorPedes*
ambulator_pedes_creare (
    Piscina* piscina);

vacuum
ambulator_pedes_destruere (
    AmbulatorPedes* p);

/* @tituli: nodorum figurae; NIHIL: ordo HeroisArticulus. @ms: tempus
 * ludi. @l: matrices eius per nostras substituuntur, validas ad
 * vocationem proximam. FALSUM: @l intacta */
b32
ambulator_pedes_aptare (
           AmbulatorPedes* p,
    constans MundusCorpus* corpus,
     constans MundusSolum* solum,
                   chorda* tituli,
                      s64  ms,
             StatuaLocata* l);

/* statua figurae mortua est aut mutata, etsi locum eundem tenet */
vacuum
ambulator_pedes_exuere (
    AmbulatorPedes* p);

#endif /* AMBULATOR_PEDES_H */
