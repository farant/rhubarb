/* sigillum_instrumentum.h - quae bin/ferramenta sigillum AGIT: digesta
 * plagularum (SHA-256, SHA-1, MD5) pro scriptis testae.
 *
 *   ferramenta sigillum [-256|-1|-5] [-nudum] [plagula...]
 *
 * FORMA eadem ac shasum: '<digestum>  <via>' per lineam, ordine
 * argumentorum; sine plagulis introitus ordinarius, via '-'. Plura
 * scripta has lineas iterum sigillant et summas fixas servant, ergo
 * forma mutari non debet. '-nudum' digestum solum scribit.
 *
 * Plagula quae legi nequit in nuntio nominatur, ceterae sigillantur,
 * reditus NON (ut shasum). Via quae '\\' aut lineam novam continet
 * recusatur: shasum eam aliter scribit, et linea ambigua esset. Cum
 * '-nudum' via non scribitur, ergo admittitur (viae Windows).
 *
 * SHA-1 et MD5 non ad securitatem: manifestum Google (NDK), claviarium
 * Apple, claves memoriarum. */
#ifndef SIGILLUM_INSTRUMENTUM_H
#define SIGILLUM_INSTRUMENTUM_H

/* <aedilis corpus="lib/sigillum_instrumentum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"

#define SIGILLUM_INSTRUMENTUM_BENE  ZEPHYRUM
#define SIGILLUM_INSTRUMENTUM_NON   I
#define SIGILLUM_INSTRUMENTUM_USUS  II

/* partem introitus accipit */
nomen vacuum (*SigillumReceptor)(
           vacuum* contextus,
      constans i8* datum,
              i32  mensura);

/* plagulam (via NIHIL: introitum ordinarium) per partes receptori
 * tradit; FALSUM cum causa si legi nequit. Per partes, quia plagulae
 * ingentes sunt (NDK: centena MB). */
nomen b32 (*SigillumFluxus)(
    constans character*  via,
       SigillumReceptor  receptor,
                 vacuum* contextus,
    constans character** causa);

s32
sigillum_instrumentum_exsequi (
                        integer   numerus,
    constans character* constans* verba,
                 SigillumFluxus   fluxus,
                          chorda* exitus,
                          chorda* nuntius,
                         Piscina* piscina);

#endif /* SIGILLUM_INSTRUMENTUM_H */
