/* status_lector_posix.c - facta plagulae per stat(2). Vide
 * status_lector.h. */
#include "postulata_posix.h"
#include "status_lector.h"
#include "lectiones.h"
#include <errno.h>
#include <string.h>
#include <sys/stat.h>

b32
status_lector_legere (
     constans character*  via,
         StatusPlagulae*  status,
     constans character** causa)
{
    structura stat st;

    si (lectiones_stat(via, &st) != ZEPHYRUM)
    {
        *causa = strerror(errno);
        redde FALSUM;
    }
    status->inodus   = (i64)st.st_ino;
    status->mensura  = (i64)st.st_size;
    status->tempus   = (s64)st.st_mtime;
    status->modus    = (i32)(st.st_mode & 07777);
    redde VERUM;
}
