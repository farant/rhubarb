/* memoria_processus_windows.c - vestigium per GetProcessMemoryInfo
 * (PROCESS_MEMORY_COUNTERS: PagefileUsage = octeti commissi privati,
 * PeakPagefileUsage = apex eorum, WorkingSetSize = residens). Vide
 * memoria_processus.h.
 *
 * <windows.h> ANTE latina.h: numeri Romani et verba latina macra sunt.
 * K32GetProcessMemoryInfo in kernel32 stat (PSAPI_VERSION 2) - nulla
 * bibliotheca nexus addita. */

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#define PSAPI_VERSION 2
#include <windows.h>
#include <psapi.h>
#include "memoria_processus.h"
#include <string.h>

b32
memoria_processus_legere (
                  s32  pid,
     MemoriaProcessus* exitus)
{
    PROCESS_MEMORY_COUNTERS numeri;
                     HANDLE processus;
                        b32 bene;

    si (exitus == NIHIL)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(MemoriaProcessus));
    si (pid < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (pid == ZEPHYRUM)
    {
        processus = GetCurrentProcess();   /* pseudo-ansa: non clauditur */
    }
    alioquin
    {
        processus = OpenProcess(
            PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ,
            ZEPHYRUM, (DWORD)pid);
        si (processus == NIHIL)
        {
            redde FALSUM;
        }
    }
    memset(&numeri, ZEPHYRUM, magnitudo(numeri));
    numeri.cb = (DWORD)magnitudo(numeri);
    bene = (b32)(GetProcessMemoryInfo(processus, &numeri,
        (DWORD)magnitudo(numeri)) != ZEPHYRUM);
    si (pid != ZEPHYRUM)
    {
        (vacuum)CloseHandle(processus);
    }
    si (!bene)
    {
        redde FALSUM;
    }
    exitus->vestigium       = (i64)numeri.PagefileUsage;
    exitus->vestigium_apex  = (i64)numeri.PeakPagefileUsage;
    exitus->residens        = (i64)numeri.WorkingSetSize;
    redde VERUM;
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
#include "latina.h"
nomen integer memoria_processus_windows_vacuum;

#endif /* _WIN32 */
