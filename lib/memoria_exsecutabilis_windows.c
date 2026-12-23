/* memoria_exsecutabilis_windows.c - memoria exsecutabilis in Windows:
 * NONDUM praebetur (officina M6 II.5). Vide memoria_exsecutabilis.h.
 *
 * Solus cliens tergum nativum officinae est, quod arm64 solum emittit
 * et in Windows x64 non currit. Haec plagula superficiem praebet ut
 * clientes NECTANTUR; reservare NOMINE recusat (NIHIL + causa), ergo
 * nulla regio umquam exstat et cetera numquam cum regione vera
 * vocantur. Qui memoriam exsecutabilem veram in Windows vult
 * (VirtualAlloc + VirtualProtect + FlushInstructionCache) hic eam
 * scribat.
 */

#ifdef _WIN32

#include "memoria_exsecutabilis.h"

MemoriaExsecutabilis*
memoria_exsecutabilis_reservare (
           Piscina* piscina,
    memoriae_index  inscriptio_optata,
    memoriae_index  mensura_octetorum,
            chorda* causa_out)
{
    (vacuum)inscriptio_optata;
    (vacuum)mensura_octetorum;
    si (causa_out != NIHIL)
    {
        *causa_out = chorda_ex_literis(
            "memoria exsecutabilis in Windows nondum praebetur",
            piscina);
    }
    redde NIHIL;
}

vacuum*
memoria_exsecutabilis_basis (
    constans MemoriaExsecutabilis* m)
{
    (vacuum)m;
    redde NIHIL;
}

memoriae_index
memoria_exsecutabilis_mensura (
    constans MemoriaExsecutabilis* m)
{
    (vacuum)m;
    redde ZEPHYRUM;
}

vacuum
memoria_exsecutabilis_aperire (
    MemoriaExsecutabilis* m)
{
    (vacuum)m;
}

b32
memoria_exsecutabilis_sigillare (
    MemoriaExsecutabilis* m,
          memoriae_index  offset,
          memoriae_index  mensura)
{
    (vacuum)m;
    (vacuum)offset;
    (vacuum)mensura;
    redde FALSUM;
}

vacuum
memoria_exsecutabilis_liberare (
    MemoriaExsecutabilis* m)
{
    (vacuum)m;
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
#include "latina.h"
nomen integer memoria_exsecutabilis_windows_vacuum;

#endif /* _WIN32 */
