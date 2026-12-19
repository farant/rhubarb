/* memoria_custodita_posix.c - pagina interdicta per mprotect. Vide
 * memoria_custodita.h.
 *
 * mprotect PROT_NONE, non munmap (ut exemplaria olim in probationibus):
 * locus demappatus ab mmap sequente occupari potest, et custodia tum
 * tacite evanescit. */
#include "postulata_posix.h"
#include "memoria_custodita.h"
#ifndef _WIN32
#include <sys/mman.h>

/* multiplex omnis paginae usitatae (IV, XVI, LXIV KiB), ergo mensura
 * paginae non quaeritur */
#define CUSTODITA_PAGINA ((memoriae_index)(LXIV * MXXIV))

/* spatium ad paginas integras sursum */
interior memoriae_index
_paginis_rotundare (
    i32 spatium)
{
    redde ((memoriae_index)spatium + CUSTODITA_PAGINA - I)
        / CUSTODITA_PAGINA * CUSTODITA_PAGINA;
}

i8*
memoria_custodita_creare (
    i32 spatium)
{
    memoriae_index  mensura;
                i8* basis;

    si (spatium == ZEPHYRUM)
    {
        redde NIHIL;
    }
    mensura  = _paginis_rotundare(spatium);
    basis    = (i8*)mmap(NIHIL, mensura + CUSTODITA_PAGINA,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -I, ZEPHYRUM);
    si ((vacuum*)basis == MAP_FAILED)
    {
        redde NIHIL;
    }
    si (mprotect(basis + mensura, CUSTODITA_PAGINA, PROT_NONE)
        != ZEPHYRUM)
    {
        (vacuum)munmap(basis, mensura + CUSTODITA_PAGINA);
        redde NIHIL;
    }
    redde basis + mensura - spatium;
}

vacuum
memoria_custodita_destruere (
     i8* custodia,
    i32  spatium)
{
    memoriae_index mensura;

    si (custodia == NIHIL)
    {
        redde;
    }
    mensura  = _paginis_rotundare(spatium);
    (vacuum)munmap(custodia + spatium - mensura,
        mensura + CUSTODITA_PAGINA);
}

#else
nomen integer memoria_custodita_posix_vacuum;
#endif
