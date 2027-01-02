/* stamen_windows.c - stratum platformae filorum super Win32 (vide
 * stamen.h; soror: stamen_posix.c).
 *
 *   filum     _beginthreadex / WaitForSingleObject / CloseHandle
 *             (_beginthreadex, non CreateThread: status CRT cuiusque
 *             fili recte paratur et solvitur)
 *   sera      CRITICAL_SECTION
 *   signum    CONDITION_VARIABLE (SleepConditionVariableCS)
 *   nuclei    GetSystemInfo
 *
 * <windows.h> ANTE latina.h: numeri Romani et verba latina macra sunt
 * quae capita Windows ut nomina adhibent. */

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <process.h>
#include <stdlib.h>
#endif

/* extra custodiam: plagula in omni hospite latina.h in clausura
 * habeat (census latinus silvae plagulas sine latina.h NON
 * LATINIZATAS numerat) */
#include "stamen.h"

#ifdef _WIN32

structura Stamen {
           HANDLE  ansa;
    StamenFunctio  functio;
           vacuum* ctx;
};

structura StamenSera {
    CRITICAL_SECTION sera;
};

structura StamenSignum {
    CONDITION_VARIABLE signum;
};

interior unsigned __stdcall
_saltus (
    vacuum* p)
{
    Stamen* s = (Stamen*)p;

    s->functio(s->ctx);
    redde ZEPHYRUM;
}

Stamen*
stamen_incipere (
    StamenFunctio  f,
           vacuum* ctx)
{
    Stamen* s;

    si (!f)
    {
        redde NIHIL;
    }
    s = (Stamen*)malloc(magnitudo(Stamen));
    si (!s)
    {
        redde NIHIL;
    }
    s->functio  = f;
    s->ctx      = ctx;
    s->ansa     = (HANDLE)_beginthreadex(NIHIL, ZEPHYRUM, _saltus, s,
        ZEPHYRUM, NIHIL);
    si (!s->ansa)
    {
        free(s);
        redde NIHIL;
    }
    redde s;
}

vacuum
stamen_iungere (
    Stamen* s)
{
    si (!s)
    {
        redde;
    }
    (vacuum)WaitForSingleObject(s->ansa, INFINITE);
    (vacuum)CloseHandle(s->ansa);
    free(s);
}

b32
stamen_summittere (
    Stamen* s,
        b32 summissum)
{
    redde s && SetThreadPriority(s->ansa, summissum
        ? THREAD_PRIORITY_BELOW_NORMAL : THREAD_PRIORITY_NORMAL);
}

b32
stamen_summissum (
    vacuum)
{
    redde GetThreadPriority(GetCurrentThread())
        == THREAD_PRIORITY_BELOW_NORMAL;
}

memoriae_index
stamen_currens (
    vacuum)
{
    redde (memoriae_index)GetCurrentThreadId();
}

StamenSera*
stamen_sera_creare (
    vacuum)
{
    StamenSera* s = (StamenSera*)malloc(magnitudo(StamenSera));

    si (!s)
    {
        redde NIHIL;
    }
    InitializeCriticalSection(&s->sera);
    redde s;
}

vacuum
stamen_sera_destruere (
    StamenSera* s)
{
    si (!s)
    {
        redde;
    }
    DeleteCriticalSection(&s->sera);
    free(s);
}

vacuum
stamen_sera_claudere (
    StamenSera* s)
{
    si (s)
    {
        EnterCriticalSection(&s->sera);
    }
}

vacuum
stamen_sera_aperire (
    StamenSera* s)
{
    si (s)
    {
        LeaveCriticalSection(&s->sera);
    }
}

StamenSignum*
stamen_signum_creare (
    vacuum)
{
    StamenSignum* s = (StamenSignum*)malloc(magnitudo(StamenSignum));

    si (!s)
    {
        redde NIHIL;
    }
    InitializeConditionVariable(&s->signum);
    redde s;
}

vacuum
stamen_signum_destruere (
    StamenSignum* s)
{
    /* CONDITION_VARIABLE rem systematis non tenet */
    free(s);
}

b32
stamen_signum_exspectare (
    StamenSignum* s,
      StamenSera* sera,
             s64  ms)
{
    si (!s || !sera)
    {
        redde FALSUM;
    }
    redde SleepConditionVariableCS(&s->signum, &sera->sera,
        ms <= ZEPHYRUM ? INFINITE : (DWORD)ms) != ZEPHYRUM;
}

vacuum
stamen_signum_excitare (
    StamenSignum* s)
{
    si (s)
    {
        WakeConditionVariable(&s->signum);
    }
}

vacuum
stamen_signum_omnes (
    StamenSignum* s)
{
    si (s)
    {
        WakeAllConditionVariable(&s->signum);
    }
}

i32
stamen_nuclei (
    vacuum)
{
    SYSTEM_INFO info;

    GetSystemInfo(&info);
    redde info.dwNumberOfProcessors < I
        ? I : (i32)info.dwNumberOfProcessors;
}

#endif /* _WIN32 */
