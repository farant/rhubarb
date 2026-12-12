/* secretum_posix.c - Plagulae secretae sub POSIX (pactum in capite)
 *
 * Modus 0600 in creatione, modus & 077 in lectione, O_NOFOLLOW in
 * ambabus. Codex ex custodia.c et communio_cliens.c collectus, ubi
 * bis scriptus erat.
 */
#include "postulata_posix.h"
#include "secretum.h"
#ifndef _WIN32
#include "filum.h"

#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

SecretumStatus
secretum_legere (
    constans character* via,
                    i8* alveus,
                   i32  capacitas,
                   i32* lecta)
{
    structura stat  st;
           integer fd;
               i32 n       = ZEPHYRUM;
    SecretumStatus status  = SECRETUM_BENE;

    si (lecta)
    {
        *lecta = ZEPHYRUM;
    }
    si (!via || !alveus || !lecta || capacitas == ZEPHYRUM)
    {
        redde SECRETUM_ERROR;
    }
    memset(alveus, ZEPHYRUM, (size_t)capacitas);
    /* secretum: per librum lectionum fabrica contentum sigillaret -
     * ergo lectio cruda */
    /* <tolera codex="CANALIS_PRAETERITUS" (>plagula secreta */
    fd = open(via, O_RDONLY | O_NOFOLLOW);
    si (fd < ZEPHYRUM)
    {
        redde errno == ENOENT ? SECRETUM_ABEST : SECRETUM_ERROR;
    }
    si (fstat(fd, &st) != ZEPHYRUM)
    {
        status = SECRETUM_ERROR;
    }
    alioquin si (!S_ISREG(st.st_mode))
    {
        status = SECRETUM_NON_REGULARE;
    }
    alioquin si ((st.st_mode & 077) != ZEPHYRUM)
    {
        status = SECRETUM_PATET;
    }
    dum (status == SECRETUM_BENE && n < capacitas)
    {
        ssize_t r = read(fd, alveus + n, (size_t)(capacitas - n));

        si (r <= ZEPHYRUM)
        {
            frange;
        }
        n += (i32)r;
    }
    (vacuum)close(fd);
    si (status == SECRETUM_BENE)
    {
        *lecta = n;
    }
    redde status;
}

SecretumStatus
secretum_scribere_novum (
    constans character* via,
           constans i8* datum,
                   i32  mensura)
{
    integer fd;
        i32 n = ZEPHYRUM;
        b32 bene;

    si (!via || (!datum && mensura > ZEPHYRUM))
    {
        redde SECRETUM_ERROR;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>plagula secreta nova */
    fd = open(via, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
    si (fd < ZEPHYRUM)
    {
        redde errno == EEXIST ? SECRETUM_EXSTAT : SECRETUM_ERROR;
    }
    dum (n < mensura)
    {
        ssize_t w = write(fd, datum + n, (size_t)(mensura - n));

        si (w <= ZEPHYRUM)
        {
            frange;
        }
        n += (i32)w;
    }
    bene = n == mensura && fsync(fd) == ZEPHYRUM;
    bene = close(fd) == ZEPHYRUM && bene;
    si (!bene)
    {
        (vacuum)filum_delere(via);
        redde SECRETUM_ERROR;
    }
    redde SECRETUM_BENE;
}

#else
nomen integer secretum_posix_vacuum;
#endif
