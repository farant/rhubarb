/* clonatio_posix.c - clonatio sine clonefile(2) (vide clonatio.h)
 *
 * Arbor res post rem copiatur. Plagula quaeque: in Linux primum
 * ioctl FICLONE tentatur (copy-on-write ubi systema fasciculorum id
 * praebet: btrfs, xfs cum reflink); si recusat, octeti copiantur.
 * Modus et tempora servantur; possessor NON (sine radice non licet).
 *
 * DIFFERENTIAE a clonefile:
 *  - non atomica: si in medio deficit, pars iam scripta deletur et
 *    errno defectus primi redditur;
 *  - inter areas diversas copiat (EXDEV numquam);
 *  - res quae nec plagula nec directorium nec nexus est (fifo,
 *    socket, instrumentum): ENOTSUP;
 *  - destinatio INTRA fontem: directorium destinationis ipsum
 *    transilitur (aliter in se descenderet sine fine).
 */
#include "postulata_posix.h"
#include "clonatio.h"
#ifndef _WIN32
#include "filum.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#ifdef __linux__
#include <linux/fs.h>
#include <sys/ioctl.h>
#endif

#define CLONATIO_VIA_MAXIMA    4096
#define CLONATIO_ALVEI_MENSURA 65536

/* directorium destinationis summum: ne arbor in se descendat */
hic_manens b32   radix_nota = FALSUM;
hic_manens dev_t radix_area;
hic_manens ino_t radix_numerus;

interior b32
_rem_copiare (
    constans character* fons,
    constans character* destinatio,
                   b32  sequi);

/* via = directorium + "/" + titulus. FALSUM (ENAMETOOLONG) si alveus
 * non capit. */
interior b32
_viam_iungere (
             character* alveus,
    constans character* directorium,
    constans character* titulus)
{
    size_t mensura_directorii  = strlen(directorium);
    size_t mensura_tituli      = strlen(titulus);

    si (mensura_directorii + mensura_tituli + II > CLONATIO_VIA_MAXIMA)
    {
        errno = ENAMETOOLONG;
        redde FALSUM;
    }
    memcpy(alveus, directorium, mensura_directorii);
    alveus[mensura_directorii] = '/';
    memcpy(alveus + mensura_directorii + I, titulus,
        mensura_tituli + I);
    redde VERUM;
}

/* tempora accessus et mutationis fontis in destinationem (nexum non
 * sequitur). Defectus tacetur: copia valet etiam sine temporibus. */
interior vacuum
_tempora_ponere (
       constans character* destinatio,
    constans structura stat* status)
{
    structura timespec tempora[II];

#if defined(__linux__)
    tempora[ZEPHYRUM] = status->st_atim;
    tempora[I]        = status->st_mtim;
#elif defined(__APPLE__)
    tempora[ZEPHYRUM] = status->st_atimespec;
    tempora[I]        = status->st_mtimespec;
#else
    tempora[ZEPHYRUM].tv_sec   = status->st_atime;
    tempora[ZEPHYRUM].tv_nsec  = ZEPHYRUM;
    tempora[I].tv_sec          = status->st_mtime;
    tempora[I].tv_nsec         = ZEPHYRUM;
#endif
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>clonatio: tempora
     * fontis in copiam, extra librum consulto */
    (vacuum)utimensat(AT_FDCWD, destinatio, tempora,
        AT_SYMLINK_NOFOLLOW);
}

/* octetos fontis aperti in destinationem apertam */
interior b32
_octetos_copiare (
    integer fd_fontis,
    integer fd_destinationis)
{
    hic_manens character alveus[CLONATIO_ALVEI_MENSURA];

#if defined(__linux__) && defined(FICLONE)
    si (ioctl(fd_destinationis, FICLONE, fd_fontis) == ZEPHYRUM)
    {
        redde VERUM;
    }
#endif
    per (;;)
    {
        ssize_t lecta;
        ssize_t scripta = ZEPHYRUM;

        lecta = read(fd_fontis, alveus, magnitudo(alveus));
        si (lecta == ZEPHYRUM)
        {
            redde VERUM;
        }
        si (lecta < ZEPHYRUM)
        {
            si (errno == EINTR)
            {
                perge;
            }
            redde FALSUM;
        }
        dum (scripta < lecta)
        {
            ssize_t gradus;

            gradus = write(fd_destinationis, alveus + scripta,
                (size_t)(lecta - scripta));
            si (gradus < ZEPHYRUM && errno == EINTR)
            {
                perge;
            }
            si (gradus <= ZEPHYRUM)
            {
                si (gradus == ZEPHYRUM)
                {
                    errno = EIO;
                }
                redde FALSUM;
            }
            scripta += gradus;
        }
    }
}

/* contentum per librum lectionum NON it: clonatio arborem transfert,
 * non legit - fabrica photographiam ingressum non putat */
interior b32
_plagulam_copiare (
         constans character* fons,
         constans character* destinatio,
    constans structura stat* status)
{
     mode_t modus = (mode_t)(status->st_mode & 07777);
    integer fd_fontis;
    integer fd_destinationis;
    integer servatus;
        b32 bene;

    /* <tolera codex="CANALIS_PRAETERITUS" (>clonatio arboris */
    fd_fontis = open(fons, O_RDONLY);
    si (fd_fontis < ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>clonatio arboris */
    fd_destinationis = open(destinatio, O_WRONLY | O_CREAT | O_EXCL,
        modus);
    si (fd_destinationis < ZEPHYRUM)
    {
        servatus = errno;
        (vacuum)close(fd_fontis);
        errno = servatus;
        redde FALSUM;
    }
    bene      = _octetos_copiare(fd_fontis, fd_destinationis);
    servatus  = errno;
    (vacuum)close(fd_fontis);
    si (close(fd_destinationis) != ZEPHYRUM && bene)
    {
        servatus  = errno;
        bene      = FALSUM;
    }
    si (!bene)
    {
        errno = servatus;
        redde FALSUM;
    }
    /* modus fontis integer, umask non obstante */
    si (!filum_modum_ponere(destinatio, (integer)modus))
    {
        redde FALSUM;
    }
    _tempora_ponere(destinatio, status);
    redde VERUM;
}

/* nexus symbolicus intra arborem UT NEXUS: scopus idem, non secutus */
interior b32
_nexum_copiare (
         constans character* fons,
         constans character* destinatio,
    constans structura stat* status)
{
    character scopus[CLONATIO_VIA_MAXIMA];
      ssize_t mensura;

    mensura = readlink(fons, scopus, magnitudo(scopus) - I);
    si (mensura < ZEPHYRUM)
    {
        redde FALSUM;
    }
    scopus[mensura] = '\0';
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>clonatio: nexus
     * arboris clonatae, extra librum consulto */
    si (symlink(scopus, destinatio) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    _tempora_ponere(destinatio, status);
    redde VERUM;
}

interior b32
_directorium_copiare (
         constans character* fons,
         constans character* destinatio,
    constans structura stat* status)
{
        character via_fontis[CLONATIO_VIA_MAXIMA];
        character via_destinationis[CLONATIO_VIA_MAXIMA];
    structura stat status_novi;
              DIR* directorium;
          integer  servatus;
              b32  bene = VERUM;

    /* 0700 dum impletur; modus fontis in fine */
    si (!filum_directorium_creare_cum_modo(destinatio, 0700))
    {
        redde FALSUM;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>clonatio: identitas
     * destinationis, non ingressus */
    si (!radix_nota && lstat(destinatio, &status_novi) == ZEPHYRUM)
    {
        radix_area     = status_novi.st_dev;
        radix_numerus  = status_novi.st_ino;
        radix_nota     = VERUM;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>clonatio arborem
     * transfert, non legit */
    directorium = opendir(fons);
    si (directorium == NIHIL)
    {
        redde FALSUM;
    }
    dum (bene)
    {
        structura dirent* res;

        errno  = ZEPHYRUM;
        res    = readdir(directorium);
        si (res == NIHIL)
        {
            bene = errno == ZEPHYRUM;
            frange;
        }
        si (   strcmp(res->d_name, ".")  == ZEPHYRUM
            || strcmp(res->d_name, "..") == ZEPHYRUM)
        {
            perge;
        }
        bene = _viam_iungere(via_fontis, fons, res->d_name)
            && _viam_iungere(via_destinationis, destinatio,
                res->d_name)
            && _rem_copiare(via_fontis, via_destinationis, FALSUM);
    }
    servatus = errno;
    (vacuum)closedir(directorium);
    errno = servatus;
    si (!bene)
    {
        redde FALSUM;
    }
    si (!filum_modum_ponere(destinatio,
        (integer)(status->st_mode & 07777)))
    {
        redde FALSUM;
    }
    _tempora_ponere(destinatio, status);
    redde VERUM;
}

/* rem unam secundum genus. sequi: fons summus, si nexus est, ut
 * scopus eius copiatur (ut clonefile vexillis 0); intra arborem
 * nexus manent nexus. */
interior b32
_rem_copiare (
    constans character* fons,
    constans character* destinatio,
                   b32  sequi)
{
    structura stat status;
          integer eventus;

    si (sequi)
    {
        /* <tolera codex="CANALIS_PRAETERITUS" (>clonatio arborem
         * transfert, non legit */
        eventus = stat(fons, &status);
    }
    alioquin
    {
        /* <tolera codex="CANALIS_PRAETERITUS" (>clonatio arborem
         * transfert, non legit */
        eventus = lstat(fons, &status);
    }
    si (eventus != ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (S_ISDIR(status.st_mode))
    {
        si (   radix_nota && status.st_dev == radix_area
            && status.st_ino == radix_numerus)
        {
            redde VERUM;
        }
        redde _directorium_copiare(fons, destinatio, &status);
    }
    si (S_ISREG(status.st_mode))
    {
        redde _plagulam_copiare(fons, destinatio, &status);
    }
    si (S_ISLNK(status.st_mode))
    {
        redde _nexum_copiare(fons, destinatio, &status);
    }
    errno = ENOTSUP;
    redde FALSUM;
}

b32
clonatio_facere (
    constans character* fons,
    constans character* destinatio)
{
    structura stat status;
          integer servatus;

    si (fons == NIHIL || destinatio == NIHIL)
    {
        redde FALSUM;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>clonatio: destinatio
     * exstare non debet */
    si (lstat(destinatio, &status) == ZEPHYRUM)
    {
        errno = EEXIST;
        redde FALSUM;
    }
    /* fons absens: nihil creatur */
    /* <tolera codex="CANALIS_PRAETERITUS" (>clonatio arborem
     * transfert, non legit */
    si (stat(fons, &status) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    radix_nota = FALSUM;
    si (_rem_copiare(fons, destinatio, VERUM))
    {
        redde VERUM;
    }
    servatus = errno;
    (vacuum)filum_arborem_delere(destinatio);
    errno = servatus;
    redde FALSUM;
}

#else
nomen integer clonatio_posix_vacuum;
#endif
