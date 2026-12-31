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

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
#include "latina.h"
nomen integer onus_machinae_windows_vacuum;

#endif /* _WIN32 */
