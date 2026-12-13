/* systema_windows.h - capita systematis Windows, sedes UNA (privatum)
 *
 * Plagulae lib/ quae bracchium _WIN32 ferunt hoc caput includunt, sub
 * #ifdef _WIN32, PRIMUM post postulata_posix.h - ANTE latina.h: numeri
 * Romani et verba latina macra sunt quae capita Windows ut nomina
 * adhibent.
 *
 * CUR CAPUT PROPRIUM, non #include <io.h> in plagula ipsa: amalgamatores
 * (silva, officina) omnem lineam #include <...> plagulae vendicatae in
 * caput amalgamatis tollunt, condicione NEGLECTA - <io.h> in
 * lectiones.c sub #ifdef _WIN32 amalgama officinae in Mac fregit
 * (2026-12-09). Inclusio citata localis tantum vacuatur.
 */
#ifndef SYSTEMA_WINDOWS_H
#define SYSTEMA_WINDOWS_H

/* winsock2 ANTE windows.h: hoc aliter <winsock.h> (versionem I)
 * trahit, quae cum winsock2 pugnat (fossa_windows.c) */
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <io.h>       /* _open, _write, _close */
#include <direct.h>   /* _getcwd, _mkdir */
#include <process.h>  /* _getpid */
#include <bcrypt.h>   /* BCryptGenRandom (fortuita.c) */

#endif /* SYSTEMA_WINDOWS_H */
