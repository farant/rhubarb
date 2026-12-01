/* aead.c - ChaCha20-Poly1305 (RFC 8439) super primitiva BearSSL
 * (vide include/aead.h). br_poly1305_ctmul_run constructionem AEAD
 * totam facit: clavem Poly1305 ex ChaCha20 (numerator 0), cifrationem
 * (numerator 1...), et signum super aad || data cifrata || mensuras. */
#include "../vendor/bearssl_amalgama.h"
#include "latina.h"
#include "aead.h"
#include <string.h>

vacuum
aead_sigillare (
    constans i8* clavis,
    constans i8* vector,
    constans i8* aad,
            i32  aad_n,
             i8* data,
            i32  n,
             i8* signum)
{
    br_poly1305_ctmul_run(clavis, vector, data, (size_t)n, aad,
        (size_t)aad_n, signum, &br_chacha20_ct_run, I);
}

b32
aead_aperire (
    constans i8* clavis,
    constans i8* vector,
    constans i8* aad,
            i32  aad_n,
             i8* data,
            i32  n,
    constans i8* signum)
{
     i8 computatum[AEAD_SIGNUM];
     i8 differentia = ZEPHYRUM;
    i32 k;

    /* BearSSL in apertione signum super data CIFRATA computat et
     * deinde decifrat - planum igitur ante iudicium in 'data' stat;
     * si signum non congruit, deletur */
    br_poly1305_ctmul_run(clavis, vector, data, (size_t)n, aad,
        (size_t)aad_n, computatum, &br_chacha20_ct_run, ZEPHYRUM);
    per (k = ZEPHYRUM; k < AEAD_SIGNUM; k++)
    {
        differentia = (i8)(differentia | (computatum[k] ^ signum[k]));
    }
    memset(computatum, ZEPHYRUM, magnitudo(computatum));
    si (differentia != ZEPHYRUM)
    {
        si (n > ZEPHYRUM)
        {
            memset(data, ZEPHYRUM, (size_t)n);
        }
        redde FALSUM;
    }
    redde VERUM;
}
