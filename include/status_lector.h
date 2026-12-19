/* status_lector.h - facta plagulae ex systemate VERO legenda: inodus,
 * mensura, tempus mutationis, licentiae (StatusPlagulae). Lector quem
 * status_instrumentum_exsequi poscit.
 *
 * Nexus symbolici sequuntur. Lectio in libro lectionum notatur
 * (lectiones.h: X si exstat, A si non).
 *
 * Windows: 'stat' CRT inodum ZEPHYRUM dat et plagulas ultra II GiB
 * recusat, ergo facta per ansam plagulae leguntur; inodus = index
 * plagulae NTFS (idem quem 'stat' Git Bash dat). Licentiae ibi
 * APPROXIMATAE sunt (tabulae accessus in tres digitos non cadunt):
 * plagula 666, solum legenda 444, directorium 777.
 *
 * Implementationes: lib/status_lector_posix.c,
 * lib/status_lector_windows.c. */
#ifndef STATUS_LECTOR_H
#define STATUS_LECTOR_H

#include "latina.h"
#include "status_instrumentum.h"

/* FALSUM cum causa si via legi nequit; 'status' tum non tangitur */
b32
status_lector_legere (
     constans character*  via,
         StatusPlagulae*  status,
     constans character** causa);

#endif /* STATUS_LECTOR_H */
