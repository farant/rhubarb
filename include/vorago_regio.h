/* vorago_regio.h - REGIO campi: quod circa res videtur et numquam
 * tangitur: solum, herbae, puteus foraminis, cinctura quae finem campi
 * monstrat
 *
 * Quaeque species campi (VoragoAspectus) suam habet; nova species una
 * linea tabulae et, si opus est, una cinctura est. Solum et herbae
 * PERFORABILIA sunt: foramen in eis secatur (statua.h).
 */

#ifndef VORAGO_REGIO_H
#define VORAGO_REGIO_H

/* <aedilis corpus="lib/vorago_regio.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "vorago_campus.h"

nomen structura {
    Statua* solum;
    Statua* herbae;      /* NIHIL: nudum */
    Statua* cinctura;
    Statua* puteus;
} VoragoRegio;

/* FALSUM si memoria deficit */
b32
vorago_regionem_struere (
    constans VoragoCampus* campus,
              VoragoRegio* regio,
                  Piscina* piscina);

#endif /* VORAGO_REGIO_H */
