/* stamen_posix.c - stratum platformae filorum super pthread (macOS
 * et Linux; vide stamen.h; soror: stamen_windows.c).
 *
 *   filum     pthread_create / pthread_join
 *   sera      pthread_mutex_t (ordinaria, non recursiva)
 *   signum    pthread_cond_t; tempus summum per horologium parietis
 *             (gettimeofday + pthread_cond_timedwait)
 *   nuclei    sysconf(_SC_NPROCESSORS_ONLN)
 */

#ifndef _WIN32

#include "postulata_posix.h"
#include "stamen.h"

#include <pthread.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

structura Stamen {
        pthread_t  filum;
    StamenFunctio  functio;
           vacuum* ctx;
};

structura StamenSera {
    pthread_mutex_t sera;
};

structura StamenSignum {
    pthread_cond_t signum;
};

interior vacuum*
_saltus (
    vacuum* p)
{
    Stamen* s = (Stamen*)p;

    s->functio(s->ctx);
    redde NIHIL;
}

Stamen*
stamen_incipere (
    StamenFunctio  f,
           vacuum* ctx)
{
    Stamen* s;

    si (!f)
    {
        redde NIHIL;
    }
    s = (Stamen*)malloc(magnitudo(Stamen));
    si (!s)
    {
        redde NIHIL;
    }
    s->functio  = f;
    s->ctx      = ctx;
    si (pthread_create(&s->filum, NIHIL, _saltus, s) != ZEPHYRUM)
    {
        free(s);
        redde NIHIL;
    }
    redde s;
}

vacuum
stamen_iungere (
    Stamen* s)
{
    si (!s)
    {
        redde;
    }
    (vacuum)pthread_join(s->filum, NIHIL);
    free(s);
}

b32
stamen_summittere (
     Stamen* s,
        b32  summissum)
{
    (vacuum)s;
    (vacuum)summissum;
    redde FALSUM;
}

b32
stamen_summissum (
    vacuum)
{
    redde FALSUM;
}

memoriae_index
stamen_currens (
    vacuum)
{
    /* pthread_t in macOS index est, in Linux numerus */
    redde (memoriae_index)pthread_self();
}

StamenSera*
stamen_sera_creare (
    vacuum)
{
    StamenSera* s = (StamenSera*)malloc(magnitudo(StamenSera));

    si (!s)
    {
        redde NIHIL;
    }
    si (pthread_mutex_init(&s->sera, NIHIL) != ZEPHYRUM)
    {
        free(s);
        redde NIHIL;
    }
    redde s;
}

vacuum
stamen_sera_destruere (
    StamenSera* s)
{
    si (!s)
    {
        redde;
    }
    (vacuum)pthread_mutex_destroy(&s->sera);
    free(s);
}

vacuum
stamen_sera_claudere (
    StamenSera* s)
{
    si (s)
    {
        (vacuum)pthread_mutex_lock(&s->sera);
    }
}

vacuum
stamen_sera_aperire (
    StamenSera* s)
{
    si (s)
    {
        (vacuum)pthread_mutex_unlock(&s->sera);
    }
}

StamenSignum*
stamen_signum_creare (
    vacuum)
{
    StamenSignum* s = (StamenSignum*)malloc(magnitudo(StamenSignum));

    si (!s)
    {
        redde NIHIL;
    }
    si (pthread_cond_init(&s->signum, NIHIL) != ZEPHYRUM)
    {
        free(s);
        redde NIHIL;
    }
    redde s;
}

vacuum
stamen_signum_destruere (
    StamenSignum* s)
{
    si (!s)
    {
        redde;
    }
    (vacuum)pthread_cond_destroy(&s->signum);
    free(s);
}

b32
stamen_signum_exspectare (
    StamenSignum* s,
      StamenSera* sera,
             s64  ms)
{
    structura timeval   nunc;
    structura timespec  finis;
               longus nanosecundae;

    si (!s || !sera)
    {
        redde FALSUM;
    }
    si (ms <= ZEPHYRUM)
    {
        redde pthread_cond_wait(&s->signum, &sera->sera) == ZEPHYRUM;
    }
    (vacuum)gettimeofday(&nunc, NIHIL);
    nanosecundae   = (longus)nunc.tv_usec * 1000L
        + (longus)(ms % 1000) * 1000000L;
    finis.tv_sec   = nunc.tv_sec + (time_t)(ms / 1000)
        + (time_t)(nanosecundae / 1000000000L);
    finis.tv_nsec  = nanosecundae % 1000000000L;
    redde pthread_cond_timedwait(&s->signum, &sera->sera, &finis)
        == ZEPHYRUM;
}

vacuum
stamen_signum_excitare (
    StamenSignum* s)
{
    si (s)
    {
        (vacuum)pthread_cond_signal(&s->signum);
    }
}

vacuum
stamen_signum_omnes (
    StamenSignum* s)
{
    si (s)
    {
        (vacuum)pthread_cond_broadcast(&s->signum);
    }
}

i32
stamen_nuclei (
    vacuum)
{
    longus n = sysconf(_SC_NPROCESSORS_ONLN);

    redde n < I ? I : (i32)n;
}

#endif /* !_WIN32 */
