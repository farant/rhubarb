/* conclave_supellex.h - SUPELLEX domus Italicae: focus, mensa cenae,
 * armaria, tela, cupae, cunae, libri, felis. Pars stili quem
 * conclave_statua.h totum struit; res pistrini ibi sunt
 *
 * USUS:
 *   f = conclave_forma(s, prima, x, y, z, r->gyrus, r->semen);
 *   conclave_supellectilem_struere(&f, r, tectum);
 */
#ifndef CONCLAVE_SUPELLEX_H
#define CONCLAVE_SUPELLEX_H

/* <aedilis corpus="lib/conclave_supellex.c"/> */

#include "latina.h"
#include "conclave.h"
#include "conclave_forma.h"

/* @tectum: altitudo tecti supra pedem rei. Genus ignotum: nihil */
vacuum
conclave_supellectilem_struere (
    constans ConclaveForma* f,
      constans ConclaveRes* r,
                       f32  tectum);

/* flammae et prunae FOCI aut FOCULI, in statuam ignis */
vacuum
conclave_focum_accendere (
    constans ConclaveForma* f,
      constans ConclaveRes* r);

#endif /* CONCLAVE_SUPELLEX_H */
