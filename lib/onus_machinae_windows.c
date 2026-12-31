/* onus_machinae_windows.c - onus machinae per GetSystemTimes et
 * GetProcessTimes (vide onus_machinae.h).
 *
 * <windows.h> ANTE latina.h: numeri Romani et verba latina macra
 * sunt. */

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "onus_machinae.h"
#include <string.h>

#define TENTAMINA  V

/* intervalla centum nanosecundarum in microsecundas */
interior i64
_microsecundae (
    constans FILETIME* t)
{
    redde (((i64)t->dwHighDateTime << 32) | (i64)t->dwLowDateTime)
        / 10u;
}

b32
onus_machinae_legere (
    OnusMachinae* onus)
{
    FILETIME otium;
    FILETIME nucleus;
    FILETIME usor;
    FILETIME creatio;
    FILETIME exitus;

    si (!onus)
    {
        redde FALSUM;
    }
    memset(onus, ZEPHYRUM, magnitudo(*onus));
    si (!GetSystemTimes(&otium, &nucleus, &usor))
    {
        redde FALSUM;
    }
    /* tempus nuclei systematis otium INCLUDIT */
    onus->totum      = _microsecundae(&nucleus) + _microsecundae(&usor);
    onus->occupatum  = onus->totum - _microsecundae(&otium);
    si (!GetProcessTimes(GetCurrentProcess(), &creatio, &exitus,
        &nucleus, &usor))
    {
        memset(onus, ZEPHYRUM, magnitudo(*onus));
        redde FALSUM;
    }
    onus->proprium = _microsecundae(&nucleus) + _microsecundae(&usor);
    redde VERUM;
}

i64
onus_fili_pulsus (vacuum)
{
    ULONG64 pulsus = 0;

    si (!QueryThreadCycleTime(GetCurrentThread(), &pulsus))
    {
        redde ZEPHYRUM;
    }
    redde (i64)pulsus;
}

/* pulsus fili celeritate constanti currunt, quam systema non dicit:
 * laborando quaeritur. Filum interim fortasse stetit, ergo celeritas
 * MAXIMA ex pluribus vera est */
f64
onus_fili_ms_per_pulsum (vacuum)
{
    LARGE_INTEGER frequentia;
              f64 maxima = 0.0;
              i32 k;

    si (!QueryPerformanceFrequency(&frequentia))
    {
        redde 0.0;
    }
    per (k = ZEPHYRUM; k < TENTAMINA; k++)
    {
        LARGE_INTEGER ab;
        LARGE_INTEGER ad;
                  i64 pulsus;
                  f64 ms;

        (vacuum)QueryPerformanceCounter(&ab);
        pulsus = onus_fili_pulsus();
        fac
        {
            (vacuum)QueryPerformanceCounter(&ad);
            ms = (f64)(ad.QuadPart - ab.QuadPart) * 1000.0
                / (f64)frequentia.QuadPart;
        }
        dum (ms < 0.2);
        pulsus = onus_fili_pulsus() - pulsus;
        (vacuum)QueryPerformanceCounter(&ad);
        ms = (f64)(ad.QuadPart - ab.QuadPart) * 1000.0
            / (f64)frequentia.QuadPart;
        maxima = (f64)pulsus / ms > maxima ? (f64)pulsus / ms : maxima;
    }
    redde maxima > 0.0 ? 1.0 / maxima : 0.0;
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
#include "latina.h"
nomen integer onus_machinae_windows_vacuum;

#endif /* _WIN32 */
