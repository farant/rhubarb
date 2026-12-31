/* ordo_hospes_posix.c - ordo cursuum in macOS et Linux (vide caput) */
#include "postulata_posix.h"
#include "ordo_hospes.h"

#include <sys/types.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define ORDO_ROTAE_OCCIDENDI  XX

structura OrdoProles {
      pid_t pid;           /* et identitas sessionis */
      pid_t vigil;
    integer fistula;       /* finis custodis: verbum = finis bonus */
        b32 messus;
        i32 codex;
};

interior vacuum
_dormire_ms (
    i32 ms)
{
    structura timespec t;

    t.tv_sec   = (time_t)(ms / M);
    t.tv_nsec  = (longus)(ms % M) * 1000000L;
    (vacuum)nanosleep(&t, NIHIL);
}

vacuum
ordo_hospes_parare (
    vacuum)
{
}

/* flumina tria ad /dev/null */
interior vacuum
_flumina_vacare (
    vacuum)
{
    /* <tolera codex="CANALIS_PRAETERITUS" (>/dev/null, non plagula */
    integer d = open("/dev/null", O_RDWR);

    si (d >= ZEPHYRUM)
    {
        (vacuum)dup2(d, ZEPHYRUM);
        (vacuum)dup2(d, I);
        (vacuum)dup2(d, II);
        si (d > II)
        {
            (vacuum)close(d);
        }
    }
}

b32
ordo_hospes_solvere (
    constans character* via_programmatis,
    constans character* mandatum,
    constans character* argumentum,
                   b32* solutus_out)
{
      pid_t pid;
    integer status;

    *solutus_out  = VERUM;
    pid           = fork();
    si (pid < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (pid == ZEPHYRUM)
    {
        (vacuum)setsid();
        pid = fork();
        si (pid != ZEPHYRUM)
        {
            _exit(pid < ZEPHYRUM ? I : ZEPHYRUM);
        }
        (vacuum)signal(SIGHUP, SIG_IGN);
        _flumina_vacare();
        execl(via_programmatis, via_programmatis, mandatum, argumentum,
            (character*)NIHIL);
        _exit(CXXVII);
    }
    dum (waitpid(pid, &status, ZEPHYRUM) < ZEPHYRUM && errno == EINTR)
    {
    }
    redde WIFEXITED(status) && WEXITSTATUS(status) == ZEPHYRUM;
}

s32
ordo_hospes_medius (
    constans character* via_programmatis,
    constans character* mandatum,
    constans character* argumentum)
{
    (vacuum)via_programmatis;
    (vacuum)mandatum;
    (vacuum)argumentum;
    redde II;
}

/* Signum omnibus processibus sessionis; numerus tactorum. Per 'ps'
 * (macOS et Linux idem), sessio per getsid: columna 'sess' in macOS
 * identitatem non dat. */
interior i32
_sessionem_signare (
      pid_t sessio,
    integer signum)
{
         FILE* f;
    character  versus[LXIV];
          i32  n = ZEPHYRUM;

    f = popen("ps -axo pid=", "r");
    si (f == NIHIL)
    {
        redde ZEPHYRUM;
    }
    dum (fgets(versus, (integer)magnitudo(versus), f) != NIHIL)
    {
        pid_t p = (pid_t)strtol(versus, NIHIL, X);

        si (p > I && p != getpid() && getsid(p) == sessio)
        {
            n++;
            (vacuum)kill(p, signum);
        }
    }
    (vacuum)pclose(f);
    redde n;
}

interior i32
_sessionem_occidere (
    pid_t sessio)
{
    i32 primi = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < ORDO_ROTAE_OCCIDENDI; k++)
    {
        i32 n = _sessionem_signare(sessio, SIGKILL);

        si (k == ZEPHYRUM)
        {
            primi = n;
        }
        si (n == ZEPHYRUM)
        {
            frange;
        }
        _dormire_ms(L);
    }
    redde primi;
}

interior vacuum
_vigilare (
    integer fistula,
      pid_t sessio)
{
    character c;
      ssize_t n;

    /* sessio propria: signa gregis custodis vigilem non tangunt */
    (vacuum)setsid();
    (vacuum)signal(SIGHUP, SIG_IGN);
    (vacuum)signal(SIGINT, SIG_IGN);
    (vacuum)signal(SIGTERM, SIG_IGN);
    fac
    {
        /* <tolera codex="CANALIS_PRAETERITUS" (>fistula, non plagula */
        n = read(fistula, &c, I);
    } dum (n < ZEPHYRUM && errno == EINTR);
    si (n != I)
    {
        (vacuum)_sessionem_occidere(sessio);
    }
    _exit(ZEPHYRUM);
}

interior integer
_exitum_aperire (
    constans character* via)
{
    /* <tolera codex="CANALIS_PRAETERITUS" (>effusio cursus alieni,
     * non lectio nostra */
    integer d = open(via, O_WRONLY | O_CREAT | O_TRUNC | O_APPEND,
        0600);

    si (d >= ZEPHYRUM)
    {
        (vacuum)fcntl(d, F_SETFD, FD_CLOEXEC);
    }
    redde d;
}

OrdoProles*
ordo_hospes_incipere (
    constans character* constans* argumenta,
             constans character*  via_effusionis,
             constans character*  via_errati,
             constans character*  opus,
                         Piscina* piscina)
{
    OrdoProles* p;
       integer  porta[II];
       integer  vigilia[II];
       integer  ef;
       integer  er;
     character  c = 'i';

    (vacuum)opus;
    p = (OrdoProles*)piscina_allocare(piscina,
        (memoriae_index)magnitudo(OrdoProles));
    memset(p, ZEPHYRUM, magnitudo(*p));
    ef = _exitum_aperire(via_effusionis);
    er = _exitum_aperire(via_errati);
    si (   ef < ZEPHYRUM || er < ZEPHYRUM
        || pipe(porta) != ZEPHYRUM || pipe(vigilia) != ZEPHYRUM)
    {
        redde NIHIL;
    }
    (vacuum)fcntl(vigilia[0], F_SETFD, FD_CLOEXEC);
    (vacuum)fcntl(vigilia[I], F_SETFD, FD_CLOEXEC);
    (vacuum)fcntl(porta[0], F_SETFD, FD_CLOEXEC);
    (vacuum)fcntl(porta[I], F_SETFD, FD_CLOEXEC);
    p->pid = fork();
    si (p->pid < ZEPHYRUM)
    {
        redde NIHIL;
    }
    si (p->pid == ZEPHYRUM)
    {
        ssize_t n;

        (vacuum)setsid();
        (vacuum)close(porta[I]);
        (vacuum)close(vigilia[I]);
        /* ante vigilem natum nihil currit; custos mortuus = EOF */
        fac
        {
            /* <tolera codex="CANALIS_PRAETERITUS" (>fistula */
            n = read(porta[0], &c, I);
        } dum (n < ZEPHYRUM && errno == EINTR);
        si (n != I)
        {
            _exit(CXXVII);
        }
        (vacuum)signal(SIGHUP, SIG_DFL);
        (vacuum)signal(SIGPIPE, SIG_DFL);
        _flumina_vacare();
        (vacuum)dup2(ef, I);
        (vacuum)dup2(er, II);
        {
            unio {
                constans character* constans* c;
                           character* constans* m;
            } u;

            u.c = argumenta;
            execvp(argumenta[0], u.m);
        }
        _exit(CXXVII);
    }
    p->vigil = fork();
    si (p->vigil == ZEPHYRUM)
    {
        (vacuum)close(porta[0]);
        (vacuum)close(porta[I]);
        (vacuum)close(vigilia[I]);
        (vacuum)close(ef);
        (vacuum)close(er);
        _vigilare(vigilia[0], p->pid);
    }
    (vacuum)close(ef);
    (vacuum)close(er);
    (vacuum)close(porta[0]);
    (vacuum)close(vigilia[0]);
    p->fistula = vigilia[I];
    /* sine vigile nihil currit: porta clauditur, proles exit */
    si (   p->vigil < ZEPHYRUM
        || write(porta[I], &c, I) != I)
    {
        (vacuum)close(porta[I]);
        (vacuum)waitpid(p->pid, NIHIL, ZEPHYRUM);
        redde NIHIL;
    }
    (vacuum)close(porta[I]);
    redde p;
}

b32
ordo_hospes_finitum (
    OrdoProles* proles,
           i32* codex_out)
{
    si (!proles->messus)
    {
        integer status;
          pid_t r = waitpid(proles->pid, &status, WNOHANG);

        si (r != proles->pid)
        {
            redde FALSUM;
        }
        proles->messus  = VERUM;
        proles->codex   = WIFEXITED(status)
            ? (i32)WEXITSTATUS(status)
            : CXXVIII + (i32)WTERMSIG(status);
    }
    *codex_out = proles->codex;
    redde VERUM;
}

vacuum
ordo_hospes_terminare (
    OrdoProles* proles,
           b32  vi)
{
    si (vi)
    {
        (vacuum)_sessionem_occidere(proles->pid);
    }
    alioquin
    {
        (vacuum)_sessionem_signare(proles->pid, SIGTERM);
    }
}

/* sine objecto operis tempus prolis nepotumque certum non est */
s64
ordo_hospes_labor (
    OrdoProles* proles)
{
    (vacuum)proles;
    redde -I;
}

i32
ordo_hospes_claudere (
    OrdoProles* proles)
{
    character c        = 'f';
          i32 relicti  = ZEPHYRUM;
          i32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        /* signum ZEPHYRUM numerat solum */
        relicti = _sessionem_signare(proles->pid, ZEPHYRUM);
        si (relicti == ZEPHYRUM)
        {
            frange;
        }
        _dormire_ms(CC);
    }
    si (relicti > ZEPHYRUM)
    {
        (vacuum)_sessionem_occidere(proles->pid);
    }
    (vacuum)write(proles->fistula, &c, I);
    (vacuum)close(proles->fistula);
    (vacuum)waitpid(proles->vigil, NIHIL, ZEPHYRUM);
    redde relicti;
}

integer
ordo_hospes_veterem_capere (
    constans character* via,
                   b32  communis,
    constans character* textus)
{
    /* <tolera codex="CANALIS_PRAETERITUS" (>sera, non lectio */
    integer d = open(via, O_RDWR | O_CREAT, 0600);

    si (d < ZEPHYRUM)
    {
        redde -I;
    }
    (vacuum)fcntl(d, F_SETFD, FD_CLOEXEC);
    si (flock(d, (communis ? LOCK_SH : LOCK_EX) | LOCK_NB) != ZEPHYRUM)
    {
        (vacuum)close(d);
        redde -I;
    }
    si (ftruncate(d, ZEPHYRUM) == ZEPHYRUM)
    {
        (vacuum)pwrite(d, textus, strlen(textus), ZEPHYRUM);
    }
    redde d;
}

vacuum
ordo_hospes_veterem_solvere (
    integer descriptor,
        b32 communis)
{
    si (descriptor < ZEPHYRUM)
    {
        redde;
    }
    /* textus levis alterius maneat: solus gravis suum delet */
    si (!communis)
    {
        (vacuum)ftruncate(descriptor, ZEPHYRUM);
    }
    (vacuum)flock(descriptor, LOCK_UN);
    (vacuum)close(descriptor);
}

integer
ordo_hospes_plagulam_aperire (
    constans character* via)
{
    /* <tolera codex="CANALIS_PRAETERITUS" (>effusio crescens, nulli
     * iudicio ingressus */
    redde open(via, O_RDONLY);
}

s32
ordo_hospes_partem_legere (
      integer  descriptor,
    character* capsa,
          i32  capax)
{
    ssize_t n;

    fac
    {
        /* <tolera codex="CANALIS_PRAETERITUS" (>vide supra */
        n = read(descriptor, capsa, (memoriae_index)capax);
    } dum (n < ZEPHYRUM && errno == EINTR);
    redde (s32)n;
}

b32
ordo_hospes_scribere (
               integer  flumen,
    constans character* capsa,
                   i32  numerus)
{
    i32 factum = ZEPHYRUM;

    dum (factum < numerus)
    {
        ssize_t n = write(flumen, capsa + factum,
            (memoriae_index)(numerus - factum));

        si (n < ZEPHYRUM && errno == EINTR)
        {
            perge;
        }
        si (n <= ZEPHYRUM)
        {
            redde FALSUM;
        }
        factum += (i32)n;
    }
    redde VERUM;
}

b32
ordo_hospes_ludum_quaerere (
             constans character*  classis,
    constans character* constans* opera,
                             b32* apertus_out,
                             b32* in_fronte_out,
                       character* programma_out)
{
    (vacuum)classis;
    (vacuum)opera;
    (vacuum)apertus_out;
    (vacuum)in_fronte_out;
    (vacuum)programma_out;
    redde FALSUM;
}
