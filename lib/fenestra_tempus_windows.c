/* fenestra_tempus_windows.c - horologium platformae super Win32
 * (vide fenestra_tempus.h; sorores: fenestra_tempus_macos.c,
 * fenestra_tempus_posix.c).
 *
 *   pulsus / frequentia   QueryPerformanceCounter / ...Frequency
 *                         (monotonum, initium arbitrarium)
 *   dormire               Sleep (granum I ms: microsecundae sursum
 *                         rotundantur, ne petitio brevis nihil dormiat)
 *   tempus parietis       GetSystemTimeAsFileTime (intervalla C ns ab
 *                         anno MDCI; epocha Unix 11644473600 s posterior)
 *
 * <windows.h> ANTE latina.h: numeri Romani et verba latina macra sunt
 * quae capita Windows ut nomina adhibent. */

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "fenestra_tempus.h"

i64
fenestra_tempus_obtinere_pulsus (
    vacuum)
{
    LARGE_INTEGER pulsus;

    si (!QueryPerformanceCounter(&pulsus))
    {
        redde ZEPHYRUM;
    }
    redde (i64)pulsus.QuadPart;
}

f64
fenestra_tempus_obtinere_frequentiam (
    vacuum)
{
    LARGE_INTEGER frequentia;

    si (!QueryPerformanceFrequency(&frequentia))
    {
        redde 0.0;
    }
    redde (f64)frequentia.QuadPart;
}

/* arithmetica integra (secunda integra + residuum): pulsus * M ante
 * divisionem post annos exundaret, et f64 praecisionem amitteret */
s64
fenestra_tempus_ms (
    vacuum)
{
    LARGE_INTEGER pulsus;
    LARGE_INTEGER frequentia;

    si (   !QueryPerformanceCounter(&pulsus)
        || !QueryPerformanceFrequency(&frequentia)
        || frequentia.QuadPart <= ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    redde (s64)((pulsus.QuadPart / frequentia.QuadPart) * M
        + ((pulsus.QuadPart % frequentia.QuadPart) * M)
            / frequentia.QuadPart);
}

vacuum
fenestra_dormire (
    i32 microsecundae)
{
    si (microsecundae > ZEPHYRUM)
    {
        Sleep((DWORD)((microsecundae + 999U) / 1000U));
    }
}

s64
fenestra_tempus_parietis_ms (
    vacuum)
{
          FILETIME ft;
    ULARGE_INTEGER intervalla;

    GetSystemTimeAsFileTime(&ft);
    /* per membrum nominatum 'u': structura sine nomine C89 non est,
     * et officina eam non legit */
    intervalla.u.LowPart   = ft.dwLowDateTime;
    intervalla.u.HighPart  = ft.dwHighDateTime;
    redde (s64)(intervalla.QuadPart / 10000U) - (s64)11644473600000;
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
#include "latina.h"
nomen integer fenestra_tempus_windows_vacuum;

#endif /* _WIN32 */
