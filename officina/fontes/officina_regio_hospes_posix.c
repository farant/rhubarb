/* officina_regio_hospes_posix.c - opera spatii per mmap (macOS,
 * Linux). Vide officina_regio_hospes.h. */

#include "postulata_posix.h"
#include "officina_regio_hospes.h"

#ifndef _WIN32

#include <errno.h>
#include <stdio.h>
#include <sys/mman.h>

/* RESERVATIO SINE PIGNORE (M6 I.1). Linux reservationem scriptibilem
 * contra memoriam et permutationem numerat (overcommit heuristicus):
 * LXIV GB in machina XVI GB ENOMEM dat. MAP_NORESERVE pignus tollit
 * - paginae tactu solo dantur, ut in macOS semper. Ubi hospes
 * vexillum non definit (macOS), nihil additur. */
#ifdef MAP_NORESERVE
#define REGIO_VEXILLA_MMAP  (MAP_PRIVATE | MAP_ANON | MAP_NORESERVE)
#else
#define REGIO_VEXILLA_MMAP  (MAP_PRIVATE | MAP_ANON)
#endif

b32
regio_hospes_reservare (
    memoriae_index  basis,
    memoriae_index  mensura,
               b32  accessibilis,
               b32  severa,
         character* causa)
{
    vacuum* datus;

    datus = mmap((vacuum*)basis, mensura,
        (accessibilis && !severa) ? (PROT_READ | PROT_WRITE)
        : PROT_NONE, REGIO_VEXILLA_MMAP, -1, 0);
    si (datus == MAP_FAILED)
    {
        sprintf(causa, "mmap %s ad 0x%lx recusatum: errno %d",
            accessibilis ? "regionis" : "absentiae",
            (insignatus longus)basis, errno);
        redde FALSUM;
    }
    si (datus != (vacuum*)basis)
    {
        /* basis aliena: determinismus periret - honeste recusa */
        sprintf(causa, "basis %saliena: 0x%lx pro 0x%lx",
            accessibilis ? "" : "absentiae ",
            (insignatus longus)(memoriae_index)datus,
            (insignatus longus)basis);
        munmap(datus, mensura);
        redde FALSUM;
    }
    redde VERUM;
}

b32
regio_hospes_praestare (
    memoriae_index  initium,
    memoriae_index  mensura,
               b32  severa,
         character* causa)
{
    si (!severa)
    {
        redde VERUM;
    }
    si (mprotect((vacuum*)initium, mensura, PROT_READ | PROT_WRITE)
        != ZEPHYRUM)
    {
        sprintf(causa, "mprotect ad 0x%lx (%lu KB) recusatum:"
            " errno %d", (insignatus longus)initium,
            (insignatus longus)(mensura / 1024UL), errno);
        redde FALSUM;
    }
    redde VERUM;
}

vacuum
regio_hospes_solvere (
    memoriae_index basis,
    memoriae_index mensura)
{
    munmap((vacuum*)basis, mensura);
}

#else

/* in Windows: unitas translationis non vacua (C89 6.7) */
nomen integer officina_regio_hospes_posix_vacuum;

#endif /* !_WIN32 */
