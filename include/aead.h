/* aead.h - ChaCha20-Poly1305 (RFC 8439) ut bibliotheca publica
 * (arca-spec II.1; arca-plan-1 T1).
 *
 * Sigillatio AUTHENTICATA in loco: data cifrantur et signum (XVI
 * octeti) super aad et data cifrata computatur. Primitiva BearSSL
 * (br_chacha20_ct_run + br_poly1305_ctmul_run, tempore constanti).
 *
 * LEX VECTORIS: par (clavis, vector) NUMQUAM bis adhibetur. Vocator
 * id praestat (TLS: numerus sequentiae; arca: clavis nova cuique
 * obiecto, index frusti in vectore).
 *
 * Consumptores: tls13_recordum (cifra TLS13_CHACHA20_POLY1305_SHA256),
 * arca_forma. */
#ifndef AEAD_H
#define AEAD_H

/* <aedilis corpus="lib/aead.c"/> */

#include "latina.h"

#define AEAD_CLAVIS  XXXII
#define AEAD_VECTOR  XII
#define AEAD_SIGNUM  XVI

/* sigillare in loco: data (n octeti) cifrantur, signum (AEAD_SIGNUM
 * octeti) scribitur. aad NIHIL licet si aad_n == 0; data NIHIL licet
 * si n == 0. */
vacuum
aead_sigillare (
    constans i8* clavis,
    constans i8* vector,
    constans i8* aad,
            i32  aad_n,
             i8* data,
            i32  n,
             i8* signum);

/* aperire in loco: signum PRIMUM probatur (comparatio temporis
 * constantis); VERUM = data nunc plana. FALSUM = signum non congruit:
 * data (n octeti) NULLA fiunt - planum falsum numquam redditur. */
b32
aead_aperire (
    constans i8* clavis,
    constans i8* vector,
    constans i8* aad,
            i32  aad_n,
             i8* data,
            i32  n,
    constans i8* signum);

#endif /* AEAD_H */
