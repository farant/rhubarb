/* officina_regio_hospes_windows.c - opera spatii per VirtualAlloc.
 * Vide officina_regio_hospes.h.
 *
 * MENSUM (cl 19.52, Windows 11 x64, 2026-12-22): MEM_RESERVE DLXXVI
 * GB ad basim fixam IV microsecundis datur et pignus nullum numerat;
 * MEM_COMMIT I GB gradibus I MB circa I ms; pagina reservata non
 * praestita vitium accessus dat (c0000005); praestatio contra limitem
 * recusata error 1455 dat et praestita priora integra relinquit. */

#ifdef _WIN32
#include "../../lib/systema_windows.h"   /* ANTE latina.h */
#endif
#include "officina_regio_hospes.h"

#ifdef _WIN32

#include <stdio.h>
#include <string.h>

/* inscriptio LXIV bitorum hexadecimalis, sine zephyris ducentibus:
 * 'longus' hic XXXII bitorum est, %lx eam truncaret */
interior vacuum
_hex_scribere (
         character* destinatio,
    memoriae_index  valor)
{
    hic_manens constans character NOTAE[] = "0123456789abcdef";
                       character  inversa[XVI];
                             s32  n = ZEPHYRUM;

    fac
    {
        inversa[n++] = NOTAE[valor & (memoriae_index)XV];
        valor >>= IV;
    }
    dum (valor != ZEPHYRUM && n < XVI);
    *destinatio++ = '0';
    *destinatio++ = 'x';
    dum (n > ZEPHYRUM)
    {
        *destinatio++ = inversa[--n];
    }
    *destinatio = '\0';
}

b32
regio_hospes_reservare (
    memoriae_index  basis,
    memoriae_index  mensura,
               b32  accessibilis,
               b32  severa,
         character* causa)
{
    vacuum* datus;

    (vacuum)severa;   /* Windows semper severa est */
    datus = VirtualAlloc((vacuum*)basis, (SIZE_T)mensura,
        MEM_RESERVE, accessibilis ? PAGE_READWRITE : PAGE_NOACCESS);
    si (datus != (vacuum*)basis)
    {
        character  sedes[XX];
            DWORD  error = GetLastError();

        /* sedes fixa aut datur aut nihil: 'aliena' = iam occupata */
        _hex_scribere(sedes, basis);
        sprintf(causa, "basis %saliena: %s non data (VirtualAlloc"
            " error %lu)", accessibilis ? "" : "absentiae ", sedes,
            (insignatus longus)error);
        si (datus != NIHIL)
        {
            (vacuum)VirtualFree(datus, ZEPHYRUM, MEM_RELEASE);
        }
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
    (vacuum)severa;
    si (VirtualAlloc((vacuum*)initium, (SIZE_T)mensura, MEM_COMMIT,
            PAGE_READWRITE) == NIHIL)
    {
        character  sedes[XX];
            DWORD  error = GetLastError();

        _hex_scribere(sedes, initium);
        sprintf(causa, "VirtualAlloc MEM_COMMIT ad %s (%lu KB)"
            " recusatum: error %lu", sedes,
            (insignatus longus)(mensura / 1024UL),
            (insignatus longus)error);
        redde FALSUM;
    }
    redde VERUM;
}

vacuum
regio_hospes_solvere (
    memoriae_index basis,
    memoriae_index mensura)
{
    (vacuum)mensura;
    (vacuum)VirtualFree((vacuum*)basis, ZEPHYRUM, MEM_RELEASE);
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
nomen integer officina_regio_hospes_windows_vacuum;

#endif /* _WIN32 */
