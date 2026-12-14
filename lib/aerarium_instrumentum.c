/* aerarium_instrumentum.c - instrumentum aerarii (vide
 * aerarium_instrumentum.h). Capsae secretae (phrasis, clavis aerarii,
 * secretum) per _purgare ante reditum nullae fiunt. */
#include "postulata_posix.h"
#include "aerarium_instrumentum.h"
#include "aerarium.h"
#include "chorda.h"
#include "piscina.h"
#include "processus.h"
#include "xar.h"
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <termios.h>
#include <unistd.h>

#define VIA_TERMINALIS   "/dev/tty"
#define LINEA_MAXIMA     MXXIV
#define VIA_MAXIMA       MXXIV
#define SIGNA_CUSTODITA  IV

/* purgatio quam compilator tollere nequit (monstrator volatilis) */
interior vacuum
_purgare (
    vacuum* locus,
       i32  n)
{
    volatilis i8* o = (volatilis i8*)locus;
             i32  k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        o[k] = ZEPHYRUM;
    }
}


/* ==================================================
 * lectio ex terminali
 * ================================================== */

hic_manens volatilis sig_atomic_t _signum_captum = ZEPHYRUM;

interior vacuum
_signum_notare (
    integer signum)
{
    _signum_captum = (sig_atomic_t)signum;
}

b32
aerarium_ex_terminali_legere (
    constans character* via_terminalis,
    constans character* monitum,
                    i8* exitus,
                   i32  capacitas,
                   i32* n)
{
    hic_manens constans integer signa[SIGNA_CUSTODITA] = {
        SIGINT, SIGTERM, SIGHUP, SIGQUIT
    };
    structura sigaction actio;
    structura sigaction priores[SIGNA_CUSTODITA];
      structura termios vetus;
      structura termios novus;
                integer fd;
                integer captum;
                    i32 lecta   = ZEPHYRUM;
                    i32 k;
                    b32 finita  = FALSUM;
                    b32 nimia   = FALSUM;
                     i8 c;

    si (n)
    {
        *n = ZEPHYRUM;
    }
    si (exitus && capacitas > ZEPHYRUM)
    {
        memset(exitus, ZEPHYRUM, capacitas);
    }
    si (!via_terminalis || !monitum || !exitus || !n)
    {
        redde FALSUM;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>terminale regens: phrasis
     * et secretum inde leguntur, numquam per librum lectionum */
    fd = open(via_terminalis, O_RDWR);
    si (fd < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (!isatty(fd) || tcgetattr(fd, &vetus) != ZEPHYRUM)
    {
        close(fd);
        redde FALSUM;
    }

    /* signa: sine SA_RESTART, ut lectio interrumpatur et status
     * terminalis ante mortem restituatur */
    _signum_captum = ZEPHYRUM;
    memset(&actio, ZEPHYRUM, magnitudo(actio));
    actio.sa_handler = _signum_notare;
    (vacuum)sigemptyset(&actio.sa_mask);
    per (k = ZEPHYRUM; k < SIGNA_CUSTODITA; k++)
    {
        (vacuum)sigaction(signa[k], &actio, &priores[k]);
    }

    novus          = vetus;
    novus.c_lflag  &= ~(insignatus longus)ECHO;
    (vacuum)tcsetattr(fd, TCSAFLUSH, &novus);
    {
        ssize_t scripta = write(fd, monitum, strlen(monitum));

        (vacuum)scripta;
    }
    dum (!finita && _signum_captum == ZEPHYRUM)
    {
        ssize_t r = read(fd, &c, I);

        si (r == I)
        {
            si (c == '\n')
            {
                finita = VERUM;
            }
            alioquin si (lecta < capacitas)
            {
                exitus[lecta++] = c;
            }
            alioquin
            {
                nimia = VERUM;
            }
            perge;
        }
        si (r < ZEPHYRUM && errno == EINTR)
        {
            perge;
        }
        frange;   /* finis introitus aut error */
    }
    c = ZEPHYRUM;
    {
        /* linea nova (resonantia exstincta eam non reddidit) */
        ssize_t scripta = write(fd, "\n", I);

        (vacuum)scripta;
    }
    (vacuum)tcsetattr(fd, TCSAFLUSH, &vetus);
    per (k = ZEPHYRUM; k < SIGNA_CUSTODITA; k++)
    {
        (vacuum)sigaction(signa[k], &priores[k], NIHIL);
    }
    close(fd);

    captum = (integer)_signum_captum;
    si (captum != ZEPHYRUM)
    {
        /* status restitutus est; nunc signum ut sine nobis ageret */
        _purgare(exitus, capacitas);
        (vacuum)kill(getpid(), captum);
        redde FALSUM;
    }
    si (!finita || nimia)
    {
        _purgare(exitus, capacitas);
        redde FALSUM;
    }
    si (lecta > ZEPHYRUM && exitus[lecta - I] == '\r')
    {
        exitus[--lecta] = ZEPHYRUM;
    }
    *n = lecta;
    redde VERUM;
}


/* ==================================================
 * adiutoria instrumenti
 * ================================================== */

interior vacuum
_usus (vacuum)
{
    fprintf(stderr,
        "usus: aerarium [-radix DIR] VERBUM ...\n"
        "  condere                       aerarium novum (phrasis bis"
        " rogatur)\n"
        "  ponere TITULUS [-ex-filo VIA] [-renovare]\n"
        "                                secretum sub titulo ponere\n"
        "  enumerare                     tituli (phrasi non eget)\n"
        "  aperire TITULUS -- MANDATUM [ARGUMENTA...]\n"
        "                                mandatum cum secreto ut"
        " introitu ordinario\n"
        "  phrasim                       phrasim mutare\n"
        "  delere TITULUS\n"
        "phrasis ex terminali (/dev/tty) legitur, numquam ex introitu"
        " ordinario\n"
        "ad rogationem terminale lineam ad summum 1023 octetorum"
        " tradit; secretum longius: ponere -ex-filo\n"
        "exitus: 0 factum, 1 defectus, 2 usus; aperire: codex mandati,"
        " 125 ante initium\n");
}

interior vacuum
_nuntiare (
    AerariumExitus exitus)
{
    fprintf(stderr, "aerarium: %s\n", aerarium_exitus_nomen(exitus));
}

/* linea ex terminali regente; FALSUM cum nuntio si legi nequit */
interior b32
_rogare (
    constans character* monitum,
                    i8* capsa,
                   i32* n)
{
    si (!aerarium_ex_terminali_legere(VIA_TERMINALIS, monitum, capsa,
        LINEA_MAXIMA, n))
    {
        fprintf(stderr, "aerarium: ex terminali legi non potuit"
            " (terminale regens " VIA_TERMINALIS " requiritur;"
            " introitus ordinarius non accipitur)\n");
        redde FALSUM;
    }
    redde VERUM;
}

/* phrasim rogare et aerarium reserare; phrasis statim purgatur.
 * Non BENE: nuntius iam scriptus, clavis nulla. */
interior AerariumExitus
_reserare (
    constans character* radix,
                    i8* clavis)
{
                i8 phrasis[LINEA_MAXIMA];
               i32 n = ZEPHYRUM;
    AerariumExitus exitus;

    memset(clavis, ZEPHYRUM, AERARIUM_CLAVIS);
    si (!_rogare("phrasis: ", phrasis, &n))
    {
        redde AERARIUM_SYSTEMA;
    }
    exitus = aerarium_reserare(radix, phrasis, n, clavis);
    _purgare(phrasis, LINEA_MAXIMA);
    si (exitus != AERARIUM_BENE)
    {
        _nuntiare(exitus);
    }
    redde exitus;
}

/* phrasim novam bis rogare; FALSUM cum nuntio */
interior b32
_phrasim_novam_rogare (
     i8* phrasis,
    i32* n)
{
     i8 iterata[LINEA_MAXIMA];
    i32 iterata_n = ZEPHYRUM;
    b32 bene;

    si (!_rogare("phrasis nova: ", phrasis, n))
    {
        redde FALSUM;
    }
    si (*n < AERARIUM_PHRASIS_MINIMA)
    {
        _purgare(phrasis, LINEA_MAXIMA);
        _nuntiare(AERARIUM_PHRASIS_BREVIS);
        redde FALSUM;
    }
    si (!_rogare("iterum: ", iterata, &iterata_n))
    {
        _purgare(phrasis, LINEA_MAXIMA);
        redde FALSUM;
    }
    bene = iterata_n == *n
        && memcmp(phrasis, iterata, *n) == ZEPHYRUM;
    _purgare(iterata, LINEA_MAXIMA);
    si (!bene)
    {
        _purgare(phrasis, LINEA_MAXIMA);
        fprintf(stderr, "aerarium: phrases non congruunt\n");
    }
    redde bene;
}

interior chorda
_chorda_ex (
    character* litterae)
{
    chorda c;

    c.datum    = (i8*)litterae;
    c.mensura  = (i32)strlen(litterae);
    redde c;
}

/* secretum ex filo octetim: filum regulare, 0600, usoris ipsius, non
 * nexus, I..AERARIUM_SECRETUM_MAXIMUM octeti */
interior b32
_secretum_ex_filo (
    constans character* via,
                    i8* capsa,
                   i32* n)
{
    structura stat st;
          integer fd;
              i32 lecta = ZEPHYRUM;

    *n = ZEPHYRUM;
    /* <tolera codex="CANALIS_PRAETERITUS" (>secretum planum: per
     * librum lectionum fabrica contentum sigillaret; O_NOFOLLOW et
     * fstat modi in eodem descriptore */
    fd = open(via, O_RDONLY | O_NOFOLLOW);
    si (fd < ZEPHYRUM)
    {
        fprintf(stderr, "aerarium: filum secreti aperiri nequit"
            " (abest aut nexus est)\n");
        redde FALSUM;
    }
    si (   fstat(fd, &st)     != ZEPHYRUM || !S_ISREG(st.st_mode)
        || (st.st_mode & 077) != ZEPHYRUM || st.st_uid != geteuid())
    {
        close(fd);
        fprintf(stderr, "aerarium: filum secreti: %s\n",
            aerarium_exitus_nomen(AERARIUM_MODUS));
        redde FALSUM;
    }
    dum (lecta < AERARIUM_SECRETUM_MAXIMUM)
    {
        ssize_t r = read(fd, capsa + lecta,
            (size_t)(AERARIUM_SECRETUM_MAXIMUM - lecta));

        si (r <= ZEPHYRUM)
        {
            frange;
        }
        lecta += (i32)r;
    }
    close(fd);
    si (lecta < I || (off_t)lecta != st.st_size)
    {
        _purgare(capsa, AERARIUM_SECRETUM_MAXIMUM);
        fprintf(stderr, "aerarium: filum secreti: %s\n",
            aerarium_exitus_nomen(AERARIUM_MENSURA));
        redde FALSUM;
    }
    *n = lecta;
    redde VERUM;
}


/* ==================================================
 * verba
 * ================================================== */

interior integer
_condere (
    constans character* radix)
{
                i8 phrasis[LINEA_MAXIMA];
               i32 n = ZEPHYRUM;
    AerariumExitus exitus;

    si (!_phrasim_novam_rogare(phrasis, &n))
    {
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    exitus = aerarium_condere(radix, phrasis, n);
    _purgare(phrasis, LINEA_MAXIMA);
    si (exitus != AERARIUM_BENE)
    {
        _nuntiare(exitus);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    printf("aerarium conditum: %s\n", radix);
    redde AERARIUM_EXITUS_BENE;
}

interior integer
_ponere (
    constans character*  radix,
               integer   argc,
             character** argv)
{
          hic_manens i8  secretum[AERARIUM_SECRETUM_MAXIMUM];
     constans character* ex_filo   = NIHIL;
                    b32  renovare  = FALSUM;
                 chorda  titulus;
                     i8  clavis[AERARIUM_CLAVIS];
                     i8  probatio[I];
                    i32  n           = ZEPHYRUM;
                    i32  probatio_n  = ZEPHYRUM;
                integer  k;
         AerariumExitus  exitus;
                    b32  lectum;

    si (argc < I)
    {
        _usus();
        redde AERARIUM_EXITUS_USUS;
    }
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-renovare") == ZEPHYRUM && !renovare)
        {
            renovare = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-ex-filo") == ZEPHYRUM
                     && !ex_filo && k + I < argc)
        {
            ex_filo = argv[++k];
        }
        alioquin
        {
            _usus();
            redde AERARIUM_EXITUS_USUS;
        }
    }
    titulus = _chorda_ex(argv[ZEPHYRUM]);
    si (!aerarium_titulus_validus(titulus))
    {
        _nuntiare(AERARIUM_TITULUS);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    si (_reserare(radix, clavis) != AERARIUM_BENE)
    {
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    /* titulus exsistens ANTE rogationem secreti nuntiatur (iudex
     * verus aerarium_ponere manet) */
    si (   !renovare
        && aerarium_capere(radix, clavis, titulus, probatio, I,
               &probatio_n) != AERARIUM_ABEST)
    {
        _purgare(probatio, I);
        _purgare(clavis, AERARIUM_CLAVIS);
        _nuntiare(AERARIUM_IAM_ADEST);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    _purgare(probatio, I);

    si (ex_filo)
    {
        lectum = _secretum_ex_filo(ex_filo, secretum, &n);
    }
    alioquin
    {
        lectum = _rogare("secretum: ", secretum, &n);
    }
    si (!lectum)
    {
        _purgare(clavis, AERARIUM_CLAVIS);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    exitus = aerarium_ponere(radix, clavis, titulus, secretum, n,
        renovare);
    _purgare(secretum, AERARIUM_SECRETUM_MAXIMUM);
    _purgare(clavis, AERARIUM_CLAVIS);
    si (exitus != AERARIUM_BENE)
    {
        _nuntiare(exitus);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    printf("positum: %s (%lu octeti)\n", argv[ZEPHYRUM],
        (insignatus longus)n);
    redde AERARIUM_EXITUS_BENE;
}

interior integer
_enumerare (
    constans character* radix)
{
           Piscina* p = piscina_generare_dynamicum("aerarium_enumerare",
                            (memoriae_index)(LXIV * MXXIV));
               Xar* tituli = NIHIL;
    AerariumExitus  exitus;
               i32  k;

    si (!p)
    {
        _nuntiare(AERARIUM_SYSTEMA);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    exitus = aerarium_enumerare(radix, &tituli, p);
    si (exitus != AERARIUM_BENE)
    {
        piscina_destruere(p);
        _nuntiare(exitus);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    per (k = ZEPHYRUM; k < xar_numerus(tituli); k++)
    {
        chorda* t = (chorda*)xar_obtinere(tituli, k);

        printf("%.*s\n", (integer)t->mensura,
            (constans character*)t->datum);
    }
    piscina_destruere(p);
    redde AERARIUM_EXITUS_BENE;
}

/* aperire TITULUS -- MANDATUM...: omnis defectus ante initium
 * mandati = CXXV */
interior integer
_aperire (
    constans character*  radix,
               integer   argc,
             character** argv)
{
        hic_manens i8  secretum[AERARIUM_SECRETUM_MAXIMUM];
    ProcessusOptiones  optiones;
    ProcessusResultus  r;
              Piscina* p;
                   i8  clavis[AERARIUM_CLAVIS];
                  i32  n = ZEPHYRUM;
       AerariumExitus  exitus;
                 unio {
                     character** m;
                     constans character* constans* c;
                 } mandatum;

    si (argc < III || strcmp(argv[I], "--") != ZEPHYRUM)
    {
        _usus();
        redde AERARIUM_EXITUS_USUS;
    }
    si (!aerarium_titulus_validus(_chorda_ex(argv[ZEPHYRUM])))
    {
        _nuntiare(AERARIUM_TITULUS);
        redde AERARIUM_EXITUS_ANTE_MANDATUM;
    }
    si (_reserare(radix, clavis) != AERARIUM_BENE)
    {
        redde AERARIUM_EXITUS_ANTE_MANDATUM;
    }
    exitus = aerarium_capere(radix, clavis, _chorda_ex(argv[ZEPHYRUM]),
        secretum, AERARIUM_SECRETUM_MAXIMUM, &n);
    _purgare(clavis, AERARIUM_CLAVIS);
    si (exitus != AERARIUM_BENE)
    {
        _nuntiare(exitus);
        redde AERARIUM_EXITUS_ANTE_MANDATUM;
    }
    p = piscina_generare_dynamicum("aerarium_aperire",
        (memoriae_index)(LXIV * MXXIV));
    si (!p)
    {
        _purgare(secretum, AERARIUM_SECRETUM_MAXIMUM);
        _nuntiare(AERARIUM_SYSTEMA);
        redde AERARIUM_EXITUS_ANTE_MANDATUM;
    }
    /* secretum = introitus ordinarius TOTUS mandati; effusio et
     * erratum eius recta ad vocatorem; sine termino temporis */
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.introitus.datum     = secretum;
    optiones.introitus.mensura   = n;
    optiones.effusio_hereditata  = VERUM;
    mandatum.m                   = argv + II;
    fflush(stdout);
    fflush(stderr);
    r = processus_exsequi_cum(mandatum.c, &optiones, ZEPHYRUM, p);
    _purgare(secretum, AERARIUM_SECRETUM_MAXIMUM);
    si (!r.successus)
    {
        fprintf(stderr, "aerarium: mandatum non incepit: %s\n",
            processus_error_nomen(r.error));
        piscina_destruere(p);
        redde AERARIUM_EXITUS_ANTE_MANDATUM;
    }
    piscina_destruere(p);
    si (r.signum != ZEPHYRUM)
    {
        redde (integer)(CXXVIII + r.signum);
    }
    redde (integer)r.codex_exitus;
}

interior integer
_phrasim (
    constans character* radix)
{
                i8 vetus[LINEA_MAXIMA];
                i8 nova[LINEA_MAXIMA];
                i8 clavis[AERARIUM_CLAVIS];
               i32 vetus_n  = ZEPHYRUM;
               i32 nova_n   = ZEPHYRUM;
    AerariumExitus exitus;

    si (!_rogare("phrasis: ", vetus, &vetus_n))
    {
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    /* phrasis vetus ANTE rogationem novae probatur */
    exitus = aerarium_reserare(radix, vetus, vetus_n, clavis);
    _purgare(clavis, AERARIUM_CLAVIS);
    si (exitus != AERARIUM_BENE)
    {
        _purgare(vetus, LINEA_MAXIMA);
        _nuntiare(exitus);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    si (!_phrasim_novam_rogare(nova, &nova_n))
    {
        _purgare(vetus, LINEA_MAXIMA);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    exitus = aerarium_phrasim_mutare(radix, vetus, vetus_n, nova,
        nova_n);
    _purgare(vetus, LINEA_MAXIMA);
    _purgare(nova, LINEA_MAXIMA);
    si (exitus != AERARIUM_BENE)
    {
        _nuntiare(exitus);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    printf("phrasis mutata\n");
    redde AERARIUM_EXITUS_BENE;
}

interior integer
_delere (
    constans character* radix,
             character* titulus)
{
    AerariumExitus exitus = aerarium_delere(radix, _chorda_ex(titulus));

    si (exitus != AERARIUM_BENE)
    {
        _nuntiare(exitus);
        redde AERARIUM_EXITUS_DEFECTUS;
    }
    printf("deletum: %s\n", titulus);
    redde AERARIUM_EXITUS_BENE;
}

integer
aerarium_instrumentum_currere (
      integer   argc,
    character** argv)
{
       structura rlimit  nullus;
              character  ordinaria[VIA_MAXIMA];
     constans character* radix  = NIHIL;
     constans character* verbum;
                integer  i      = I;
                integer  reliqua;
                integer  exitus = AERARIUM_EXITUS_USUS;

    /* imago memoriae (core) secreta in discum effunderet */
    nullus.rlim_cur = ZEPHYRUM;
    nullus.rlim_max = ZEPHYRUM;
    (vacuum)setrlimit(RLIMIT_CORE, &nullus);

    si (i < argc && strcmp(argv[i], "-radix") == ZEPHYRUM)
    {
        si (i + I >= argc)
        {
            _usus();
            redde AERARIUM_EXITUS_USUS;
        }
        radix  = argv[i + I];
        i      += II;
    }
    si (i >= argc)
    {
        _usus();
        redde AERARIUM_EXITUS_USUS;
    }
    si (!radix)
    {
        constans character* domus = getenv("HOME");

        si (!domus || strlen(domus) + XXXII > VIA_MAXIMA)
        {
            fprintf(stderr, "aerarium: HOME deest; -radix DIR da\n");
            redde AERARIUM_EXITUS_DEFECTUS;
        }
        sprintf(ordinaria, "%s/.rhubarb/aerarium", domus);
        radix = ordinaria;
    }
    verbum   = argv[i];
    reliqua  = argc - i - I;
    si (strcmp(verbum, "condere") == ZEPHYRUM && reliqua == ZEPHYRUM)
    {
        exitus = _condere(radix);
    }
    alioquin si (strcmp(verbum, "ponere") == ZEPHYRUM)
    {
        exitus = _ponere(radix, reliqua, argv + i + I);
    }
    alioquin si (   strcmp(verbum, "enumerare") == ZEPHYRUM
                 && reliqua                     == ZEPHYRUM)
    {
        exitus = _enumerare(radix);
    }
    alioquin si (strcmp(verbum, "aperire") == ZEPHYRUM)
    {
        exitus = _aperire(radix, reliqua, argv + i + I);
    }
    alioquin si (   strcmp(verbum, "phrasim") == ZEPHYRUM
                 && reliqua                   == ZEPHYRUM)
    {
        exitus = _phrasim(radix);
    }
    alioquin si (strcmp(verbum, "delere") == ZEPHYRUM && reliqua == I)
    {
        exitus = _delere(radix, argv[i + I]);
    }
    alioquin
    {
        /* verbum ignotum aut argumenta verbi mala. Codex II MANDATI
         * (aperire) huc non venit: usus aerarii non est. */
        _usus();
    }
    redde exitus;
}
