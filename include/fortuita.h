/* fortuita.h - Octeti fortuiti SYSTEMATIS: fons unus domus
 *
 * Systema operativum solum octetos impraevisibiles praebere potest
 * (claves, signa, identitates). Haec plagula eum fontem UNUM tenet,
 * ne quaeque bibliotheca suum lectorem et suum reservum ferat:
 *   POSIX (macOS, Linux, Android, iOS): /dev/urandom
 *   Windows: BCryptGenRandom (generator systematis praelatus)
 *
 * SINE RESERVO. Si fons abest aut deficit, functio FALSUM reddit et
 * vocans REFUSAT. Reservum tacitum (rand, miscela temporis) valorem
 * divinabilem pareret qui ut successus spectat. Bibliotheca cui
 * UNICITAS sola sufficit (moneta_ulid) reservum SUUM ipsa fert et
 * nominat.
 *
 * Distincta a sors.h: sors seminabilis et deterministica est
 * (replay, probationes); fortuita nec seminari nec iterari potest.
 */
#ifndef FORTUITA_H
#define FORTUITA_H

#include "latina.h"

/* Implere effusio[0 .. mensura) octetis fortuitis systematis.
 *
 * Redde: VERUM si omnes octeti impleti.
 *        FALSUM si effusio NIHIL aut mensura 0 (effusio tunc
 *        intacta), aut fons deficit (effusio tunc INDEFINITA -
 *        ne utaris).
 */
b32
fortuita_systematis (
     i8* effusio,
    i32  mensura);

#endif /* FORTUITA_H */
