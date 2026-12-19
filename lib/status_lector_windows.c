/* status_lector_windows.c - facta plagulae per ansam
 * (GetFileInformationByHandle). Vide status_lector.h.
 *
 * Ansa sine iure legendi aperitur (accessus ZEPHYRUM): facta sola
 * poscuntur, ergo plagula ab alio processu tenta non obstat.
 * FILE_FLAG_BACKUP_SEMANTICS directoria quoque aperit. Nexus
 * symbolici sequuntur (sine FILE_FLAG_OPEN_REPARSE_POINT). */

#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h */
#endif
/* inclusiones domus EXTRA bracchium _WIN32: clausura ubique Latina
 * legitur (silva, aedilis) */
#include "status_lector.h"
#include "lectiones.h"

#ifdef _WIN32
#include <errno.h>
#include <string.h>

/* FILETIME (centena nanosecundorum ab anno MDCI) -> secundae ab epocha
 * Unix, deorsum rotundatae ut st_mtime */
interior s64
_secundae (
    FILETIME tempus)
{
    s64 centena;
    s64 secundae;

    centena = (s64)(((i64)tempus.dwHighDateTime << XXXII)
            | (i64)tempus.dwLowDateTime)
            - (s64)116444736 * (s64)1000000000;
    secundae = centena / (s64)10000000;
    si (centena % (s64)10000000 < ZEPHYRUM)
    {
        secundae--;
    }
    redde secundae;
}

b32
status_lector_legere (
     constans character*  via,
         StatusPlagulae*  status,
     constans character** causa)
{
    BY_HANDLE_FILE_INFORMATION facta;
                        HANDLE ansa;
                         DWORD error;
                           b32 bene;

    error  = ERROR_SUCCESS;
    bene   = FALSUM;
    ansa   = CreateFileA(via, ZEPHYRUM,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        NIHIL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NIHIL);
    si (ansa == INVALID_HANDLE_VALUE)
    {
        error = GetLastError();
    }
    alioquin
    {
        bene = (b32)(GetFileInformationByHandle(ansa, &facta)
            != ZEPHYRUM);
        (vacuum)CloseHandle(ansa);
    }
    lectiones_notare(bene ? LECTIO_EXSTAT : LECTIO_ABSENS, via);
    si (!bene)
    {
        *causa = (   error == ERROR_FILE_NOT_FOUND
                  || error == ERROR_PATH_NOT_FOUND
                  || error == ERROR_INVALID_NAME)
               ? strerror(ENOENT) : "legi nequit";
        redde FALSUM;
    }
    status->inodus   = ((i64)facta.nFileIndexHigh << XXXII)
                     | (i64)facta.nFileIndexLow;
    status->mensura  = ((i64)facta.nFileSizeHigh << XXXII)
                     | (i64)facta.nFileSizeLow;
    status->tempus   = _secundae(facta.ftLastWriteTime);
    si (facta.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
    {
        status->modus = (i32)0777;
    }
    alioquin
    {
        status->modus =
            (facta.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
            ? (i32)0444 : (i32)0666;
    }
    redde VERUM;
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
nomen integer status_lector_windows_vacuum;

#endif /* _WIN32 */
