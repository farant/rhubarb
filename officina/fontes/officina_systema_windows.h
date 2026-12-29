/* officina_systema_windows.h - capita systematis Windows officinae,
 * sedes UNA (M6 II.5; exemplar lib/systema_windows.h)
 *
 * Plagula officinae quae ramum _WIN32 fert hoc caput includit PRIMUM
 * post postulata_posix.h - ANTE latina.h: numeri Romani et verba
 * latina macra sunt quae capita Windows ut nomina adhibent. Extra
 * Windows vacuum est, ergo sine condicione includitur.
 *
 * In amalgamate: amalgamator includenda haec in prooemium tollit sub
 * custode 'defined(_WIN32)' (silva_amalgama.c, condicio _WIN32 circa
 * includendum). lib/lectiones.c, quae "systema_windows.h" bibliothecae
 * citat (in amalgamate vacuatum), ex eodem prooemio vivit.
 */
#ifndef OFFICINA_SYSTEMA_WINDOWS_H
#define OFFICINA_SYSTEMA_WINDOWS_H

#ifdef _WIN32
#include <windows.h>   /* VirtualAlloc (regio); lectiones in amalgamate */
#include <io.h>        /* open, close, read, write, dup2, chmod, unlink */
#include <direct.h>    /* mkdir, rmdir, getcwd */
#include <process.h>   /* getpid, _exit */
#include <sys/locking.h> /* _locking (M6 2b.3) */
#include <psapi.h>     /* GetProcessMemoryInfo (M6 2b.4) */
#include <bcrypt.h>    /* BCryptGenRandom (M6 2b.6) */
#endif

#endif /* OFFICINA_SYSTEMA_WINDOWS_H */
