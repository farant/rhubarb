/* memoria_custodita.h - regio cui pagina INTERDICTA statim sequitur
 *
 * Pro probationibus lectorum: datum ad finem regionis positum, lectio
 * vel scriptura unius octeti ultra finem processum sistit (SIGSEGV aut
 * SIGBUS; in Windows violatio accessus) - numquam tacite transit.
 *
 *   i8* custodia = memoria_custodita_creare(spatium);
 *   i8* datum    = custodia + spatium - n;
 *   memcpy(datum, fons, n);
 *   ... lector sub probatione legit datum[0 .. n) ...
 *   memoria_custodita_destruere(custodia, spatium);
 *
 * Finis est custodia + spatium EXACTE, quodcumque spatium est (initium
 * ergo in pagina inclinatum esse potest). Ante initium nulla custodia.
 *
 * Implementationes: lib/memoria_custodita_posix.c (mmap, mprotect),
 * lib/memoria_custodita_windows.c (VirtualAlloc, VirtualProtect).
 */

#ifndef MEMORIA_CUSTODITA_H
#define MEMORIA_CUSTODITA_H

#include "latina.h"

/* NIHIL si spatium ZEPHYRUM est aut systema recusat; octeti nulli */
i8*
memoria_custodita_creare (
    i32 spatium);

/* spatium IDEM quod creationi datum est; NIHIL licet */
vacuum
memoria_custodita_destruere (
     i8* custodia,
    i32  spatium);

#endif /* MEMORIA_CUSTODITA_H */
