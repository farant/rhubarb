/* memoria_custodita_windows.c - pagina interdicta per VirtualProtect.
 * Vide memoria_custodita.h. */

#ifdef _WIN32

#include "systema_windows.h"   /* ANTE latina.h */
#include "memoria_custodita.h"

interior memoriae_index
_pagina (
    vacuum)
{
    SYSTEM_INFO facta;

    GetSystemInfo(&facta);
    redde (memoriae_index)facta.dwPageSize;
}

/* spatium ad paginas integras sursum */
interior memoriae_index
_paginis_rotundare (
               i32 spatium,
    memoriae_index pagina)
{
    redde ((memoriae_index)spatium + pagina - I) / pagina * pagina;
}

i8*
memoria_custodita_creare (
    i32 spatium)
{
    memoriae_index  pagina;
    memoriae_index  mensura;
                i8* basis;
             DWORD  vetus;

    si (spatium == ZEPHYRUM)
    {
        redde NIHIL;
    }
    pagina   = _pagina();
    mensura  = _paginis_rotundare(spatium, pagina);
    basis    = (i8*)VirtualAlloc(NIHIL, mensura + pagina,
        MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    si (basis == NIHIL)
    {
        redde NIHIL;
    }
    si (!VirtualProtect(basis + mensura, pagina, PAGE_NOACCESS,
            &vetus))
    {
        (vacuum)VirtualFree(basis, ZEPHYRUM, MEM_RELEASE);
        redde NIHIL;
    }
    redde basis + mensura - spatium;
}

vacuum
memoria_custodita_destruere (
     i8* custodia,
    i32  spatium)
{
    si (custodia == NIHIL)
    {
        redde;
    }
    (vacuum)VirtualFree(
        custodia + spatium - _paginis_rotundare(spatium, _pagina()),
        ZEPHYRUM, MEM_RELEASE);
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
#include "latina.h"
nomen integer memoria_custodita_windows_vacuum;

#endif /* _WIN32 */
