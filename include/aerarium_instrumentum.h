/* aerarium_instrumentum.h - instrumentum aerarii: verba, rogationes
 * in terminali, exitus (aerarium-plan T5). tools/aerarium.c solum
 * principale tenet; omnia hic, ut probatio codicem recentem in
 * pseudo-terminali currat sine binario instituto.
 *
 *   aerarium [-radix DIR] condere
 *   aerarium [-radix DIR] ponere TITULUS [-ex-filo VIA] [-renovare]
 *   aerarium [-radix DIR] enumerare
 *   aerarium [-radix DIR] aperire TITULUS -- MANDATUM [ARGUMENTA...]
 *   aerarium [-radix DIR] phrasim
 *   aerarium [-radix DIR] delere TITULUS
 *
 * Radix ordinaria: $HOME/.rhubarb/aerarium.
 *
 * PHRASIS semper ex /dev/tty legitur, resonantia exstincta, numquam
 * ex introitu ordinario; sine terminali regente recusatur. Conatus
 * UNUS per cursum. 'ponere' secretum ex /dev/tty legit (linea una,
 * finis lineae abiectus) aut ex filo (-ex-filo: octetim; filum
 * regulare, 0600, non nexus).
 *
 * 'aperire' secretum mandato ut INTROITUM ORDINARIUM TOTUM dat;
 * effusio et erratum mandati recta ad vocatorem eunt. Secretum
 * numquam in argumentis, ambitu aut filo. NULLUM VERBUM SECRETUM
 * SCRIBIT ('aperire T -- cat' id faceret: mandatum Frani est).
 *
 * EXITUS: 0 factum, I defectus, II usus malus. 'aperire': codex
 * mandati ipsius si cucurrit (CXXVIII + signum si signo periit);
 * CXXV si aerarium ante initium mandati defecit. */
#ifndef AERARIUM_INSTRUMENTUM_H
#define AERARIUM_INSTRUMENTUM_H

/* <aedilis corpus="lib/aerarium_instrumentum.c"/> */

#include "latina.h"

#define AERARIUM_EXITUS_BENE           ZEPHYRUM
#define AERARIUM_EXITUS_DEFECTUS       I
#define AERARIUM_EXITUS_USUS           II
#define AERARIUM_EXITUS_ANTE_MANDATUM  CXXV

/* lineam unam ex terminali legere, resonantia exstincta.
 * via_terminalis aperitur (instrumentum "/dev/tty" dat), monitum ibi
 * scribitur, linea legitur (finis lineae abiectus), status terminalis
 * in OMNI semita restituitur - etiam signo (SIGINT, SIGTERM, SIGHUP,
 * SIGQUIT): tunc status restituitur, capsa nullatur et signum
 * iteratur. FALSUM (capsa nulla, *n nullus) si via terminale non est,
 * linea capacitatem excedit aut finis introitus ante lineam venit. */
b32
aerarium_ex_terminali_legere (
    constans character* via_terminalis,
    constans character* monitum,
                    i8* exitus,
                   i32  capacitas,
                   i32* n);

/* instrumentum totum: argv[0] nomen programmatis. Reddit codicem
 * exitus processus. */
integer
aerarium_instrumentum_currere (
      integer   argc,
    character** argv);

#endif /* AERARIUM_INSTRUMENTUM_H */
