/* fossa_posix.c - fossae systematis sub POSIX (macOS, Linux, Android):
 * poll(), pipe(), sigaction(). Vide caput fossa.h. */
#include "postulata_posix.h"
#include "fossa.h"

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

s32
fossa_exspectare (
    FossaExspectata* fossae,
                i32  numerus,
                s32  mora_ms)
{
    structura pollfd  tabula[FOSSA_EXSPECTATAE_MAXIMAE];
             integer exitus;
                 i32 k;
                 s32 paratae = ZEPHYRUM;

    si (   numerus > FOSSA_EXSPECTATAE_MAXIMAE
        || (numerus > ZEPHYRUM && fossae == NIHIL))
    {
        redde FOSSA_EXSPECTATIO_ERROR;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        brevis petita = ZEPHYRUM;

        si (fossae[k].petita & FOSSA_LEGERE)
        {
            petita = (brevis)(petita | POLLIN);
        }
        si (fossae[k].petita & FOSSA_SCRIBERE)
        {
            petita = (brevis)(petita | POLLOUT);
        }
        tabula[k].fd       = fossae[k].fossa;
        tabula[k].events   = petita;
        tabula[k].revents  = ZEPHYRUM;
        fossae[k].reddita  = ZEPHYRUM;
    }
    exitus = poll(tabula, (nfds_t)numerus, (integer)mora_ms);
    si (exitus < ZEPHYRUM)
    {
        redde errno == EINTR ? FOSSA_EXSPECTATIO_INTERRUPTA
                             : FOSSA_EXSPECTATIO_ERROR;
    }
    si (exitus == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        brevis reddita = tabula[k].revents;
           i32 eventus = ZEPHYRUM;

        si (reddita & POLLIN)
        {
            eventus |= (i32)FOSSA_LEGERE;
        }
        si (reddita & POLLOUT)
        {
            eventus |= (i32)FOSSA_SCRIBERE;
        }
        si (reddita & POLLERR)
        {
            eventus |= (i32)FOSSA_ERROR;
        }
        si (reddita & POLLHUP)
        {
            eventus |= (i32)FOSSA_CLAUSUM;
        }
        fossae[k].reddita = eventus;
        si (reddita != ZEPHYRUM)
        {
            paratae++;
        }
    }
    redde paratae;
}

/* non obstruens, clausa in exec */
interior b32
_fossam_parare (
    integer fossa)
{
    integer vexilla = fcntl(fossa, F_GETFL, ZEPHYRUM);

    si (   vexilla < ZEPHYRUM
        || fcntl(fossa, F_SETFL, vexilla | O_NONBLOCK) < ZEPHYRUM)
    {
        redde FALSUM;
    }
    redde fcntl(fossa, F_SETFD, FD_CLOEXEC) >= ZEPHYRUM;
}

b32
fossa_par_creare (
    integer fines[II])
{
    si (fines == NIHIL)
    {
        redde FALSUM;
    }
    si (pipe(fines) != ZEPHYRUM)
    {
        fines[ZEPHYRUM]  = -I;
        fines[I]         = -I;
        redde FALSUM;
    }
    si (!_fossam_parare(fines[ZEPHYRUM]) || !_fossam_parare(fines[I]))
    {
        (vacuum)close(fines[ZEPHYRUM]);
        (vacuum)close(fines[I]);
        fines[ZEPHYRUM]  = -I;
        fines[I]         = -I;
        redde FALSUM;
    }
    redde VERUM;
}

s32
fossa_legere (
    integer  fossa,
     vacuum* alveus,
        i32  mensura)
{
    ssize_t n = read(fossa, alveus, (size_t)mensura);

    redde n < ZEPHYRUM ? -I : (s32)n;
}

s32
fossa_scribere (
            integer  fossa,
    constans vacuum* data,
                i32  mensura)
{
    ssize_t n = write(fossa, data, (size_t)mensura);

    redde n < ZEPHYRUM ? -I : (s32)n;
}

vacuum
fossa_claudere (
    integer fossa)
{
    si (fossa >= ZEPHYRUM)
    {
        (vacuum)close(fossa);
    }
}

b32
fossa_signum_capere (
                integer signum,
    FossaSigniTractator tractator)
{
    structura sigaction sa;

    si (signum <= ZEPHYRUM || tractator == NIHIL)
    {
        redde FALSUM;
    }
    memset(&sa, ZEPHYRUM, magnitudo(sa));
    sa.sa_handler  = tractator;
    sa.sa_flags    = SA_RESTART;
    (vacuum)sigemptyset(&sa.sa_mask);
    redde sigaction(signum, &sa, NIHIL) == ZEPHYRUM;
}

vacuum
fossa_signum_dimittere (
    integer signum)
{
    structura sigaction sa;

    memset(&sa, ZEPHYRUM, magnitudo(sa));
    sa.sa_handler = SIG_DFL;
    (vacuum)sigemptyset(&sa.sa_mask);
    (vacuum)sigaction(signum, &sa, NIHIL);
}
