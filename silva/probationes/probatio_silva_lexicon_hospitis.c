/* probatio_silva_lexicon_hospitis.c - lexicon systematis pro hospite
 * (silva/fontes/silva_lexicon_hospitis.h; officina M6 gradus 1, opus 3)
 *
 * Par SYNTHETICUM (commune + supplementum) regulam ipsam probat:
 * substitutio, eadem, abest, nondum, congruentia titulo ET numero
 * occurrentiae, errores nominati. Deinde par REALE: systema_posix.h
 * cum systema_linux.h componitur, et in hospite sine supplemento
 * textus communis octeto non mutatur.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "credo.h"
#include "silva_lexicon.h"
#include "silva_lexicon_hospitis.h"
#include <stdio.h>
#include <string.h>

hic_manens constans character COMMUNE[] =
    "/* praefatio communis */\n"
    "/* <sectio semper=\"verum\"/> */\n"
    "typedef int BASIS_COMMUNIS;\n"
    "/* ====\n"
    " * <sectio caput=\"sys/a.h\"/>\n"
    " * ==== */\n"
    "int AAA_COMMUNIS(void);\n"
    "/* <sectio caput=\"u.h\"/> prima */\n"
    "int U_PRIMA_COMMUNIS(void);\n"
    "/* <sectio caput=\"sys/b.h\" poscit=\"sys/a.h\"/> */\n"
    "int B_COMMUNIS(void);\n"
    "/* <sectio caput=\"u.h\"/> secunda */\n"
    "int U_SECUNDA_COMMUNIS(void);\n"
    "/* <sectio caput=\"mac.h\"/> */\n"
    "int MAC_COMMUNIS(void);\n";

hic_manens constans character SUPPLEMENTUM[] =
    "/* praefatio supplementi */\n"
    "/* <sectio semper=\"verum\" eadem=\"verum\"/> */\n"
    "/* <sectio caput=\"sys/a.h\"/> */\n"
    "int A_HOSPITIS(void);\n"
    "/* <sectio caput=\"u.h\" nondum=\"verum\"/> */\n"
    "/* <sectio caput=\"sys/b.h\" eadem=\"verum\"/> */\n"
    "/* <sectio caput=\"u.h\"/> */\n"
    "int U_SECUNDA_HOSPITIS(void);\n"
    "/* <sectio caput=\"mac.h\" abest=\"verum\"/> */\n";

/* locus primus 'textus' in effusione, aut -1 */
interior s32
_locus (
    constans character* effusio,
                   i32  m,
    constans character* textus)
{
    i32 n = (i32)strlen(textus);
    i32 k;

    si (effusio == NIHIL)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k + n <= m; k++)
    {
        si (memcmp(effusio + k, textus, (memoriae_index)n) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior b32
_continet (
    constans character* effusio,
                   i32  m,
    constans character* textus)
{
    redde _locus(effusio, m, textus) >= ZEPHYRUM;
}

interior constans character*
_componere (
    constans character* commune,
    constans character* hospitis,
               Piscina* piscina,
                   i32* m,
                   i32* nondum,
             character* causa)
{
    causa[ZEPHYRUM]  = 'x';
    causa[I]         = '\0';
    redde silva_lexicon_hospitis_componere(piscina, commune,
        (i32)strlen(commune), hospitis,
        hospitis != NIHIL ? (i32)strlen(hospitis) : ZEPHYRUM, m,
        nondum, causa, CCLVI);
}


    /* ==================================================
     * HOSPES: nomen nativum, via supplementi
     * ================================================== */

interior vacuum
_sectio_hospes (
    CredoContextus* c)
{
    constans character* nativus = silva_lexicon_hospes_nativus();

    (vacuum)c;
    CREDO_NON_NIHIL (nativus);
    CREDO_VERUM (   strcmp(nativus, "macos") == ZEPHYRUM
                 || strcmp(nativus, "linux") == ZEPHYRUM
                 || strcmp(nativus, "windows") == ZEPHYRUM);
#if defined(__APPLE__)
    CREDO_VERUM (strcmp(nativus, "macos") == ZEPHYRUM);
#elif defined(__linux__)
    CREDO_VERUM (strcmp(nativus, "linux") == ZEPHYRUM);
#endif
    CREDO_NIHIL (silva_lexicon_hospitis_via("macos"));
    CREDO_NON_NIHIL (silva_lexicon_hospitis_via("linux"));
    si (silva_lexicon_hospitis_via("linux") != NIHIL)
    {
        CREDO_VERUM (strcmp(silva_lexicon_hospitis_via("linux"),
            "silva/fontes/systema_linux.h") == ZEPHYRUM);
    }
    CREDO_NON_NIHIL (silva_lexicon_hospitis_via("windows"));
    si (silva_lexicon_hospitis_via("windows") != NIHIL)
    {
        CREDO_VERUM (strcmp(silva_lexicon_hospitis_via("windows"),
            "silva/fontes/systema_posix_windows.h") == ZEPHYRUM);
    }
    CREDO_NIHIL (silva_lexicon_hospitis_via("ignotus"));
    CREDO_NIHIL (silva_lexicon_hospitis_via(NIHIL));
}


    /* ==================================================
     * SINE SUPPLEMENTO: textus communis ipse, nullo octeto mutato
     * ================================================== */

interior vacuum
_sectio_sine_supplemento (
    CredoContextus* c)
{
             character  causa[CCLVI];
    constans character* e;
                   i32  m       = XCIX;
                   i32  nondum  = XCIX;

    e = _componere(COMMUNE, NIHIL, c->piscina, &m, &nondum, causa);
    CREDO_VERUM (e == COMMUNE);
    CREDO_VERUM (m == (i32)strlen(COMMUNE));
    CREDO_VERUM (nondum == ZEPHYRUM);
    CREDO_VERUM (causa[ZEPHYRUM] == '\0');
}


    /* ==================================================
     * REGULA: substitutio, eadem, abest, nondum, occurrentia
     * ================================================== */

interior vacuum
_sectio_regula (
    CredoContextus* c)
{
             character  causa[CCLVI];
    constans character* e;
                   i32  m       = ZEPHYRUM;
                   i32  nondum  = XCIX;

    e = _componere(COMMUNE, SUPPLEMENTUM, c->piscina, &m, &nondum,
        causa);
    CREDO_NON_NIHIL (e);
    si (e == NIHIL)
    {
        redde;
    }
    CREDO_VERUM (m == (i32)strlen(e));
    CREDO_VERUM (causa[ZEPHYRUM] == '\0');
    CREDO_VERUM (nondum == I);

    /* praefatio communis manet, supplementi non intrat */
    CREDO_VERUM (_locus(e, m, "/* praefatio communis */") == ZEPHYRUM);
    CREDO_VERUM (!_continet(e, m, "praefatio supplementi"));

    /* eadem: textus communis manet */
    CREDO_VERUM (_continet(e, m, "BASIS_COMMUNIS"));
    CREDO_VERUM (_continet(e, m, "B_COMMUNIS"));

    /* substitutio: textus hospitis pro communi, commentarius
     * notans plurium linearum totus cedit */
    CREDO_VERUM (_continet(e, m, "A_HOSPITIS"));
    CREDO_VERUM (!_continet(e, m, "AAA_COMMUNIS"));
    CREDO_VERUM (!_continet(e, m, "===="));

    /* occurrentia: responsum primum u.h primam tangit (nondum),
     * secundum secundam (substitutio) */
    CREDO_VERUM (_continet(e, m, "U_PRIMA_COMMUNIS"));
    CREDO_VERUM (_continet(e, m, "U_SECUNDA_HOSPITIS"));
    CREDO_VERUM (!_continet(e, m, "U_SECUNDA_COMMUNIS"));

    /* abest: sectio tota omissa, cum signo suo; titulus eius in
     * SIGNO ABSENTIAE in fine stat (M6 II.6), nusquam alibi */
    CREDO_VERUM (!_continet(e, m, "MAC_COMMUNIS"));
    CREDO_VERUM (!_continet(e, m, "<sectio caput=\"mac.h\""));
    CREDO_VERUM (_continet(e, m,
        "/* <absentia capita=\"mac.h\"/> */\n"));
    CREDO_VERUM (   _locus(e, m, "<absentia")
                 > _locus(e, m, "U_SECUNDA_HOSPITIS"));

    /* signa responsorum nudorum (eadem, nondum, abest) non intrant */
    CREDO_VERUM (!_continet(e, m, "eadem="));
    CREDO_VERUM (!_continet(e, m, "nondum="));
    CREDO_VERUM (!_continet(e, m, "abest="));

    /* ordo textus communis servatur */
    CREDO_VERUM (   _locus(e, m, "BASIS_COMMUNIS")
                 < _locus(e, m, "A_HOSPITIS"));
    CREDO_VERUM (   _locus(e, m, "A_HOSPITIS")
                 < _locus(e, m, "U_PRIMA_COMMUNIS"));
    CREDO_VERUM (   _locus(e, m, "U_PRIMA_COMMUNIS")
                 < _locus(e, m, "B_COMMUNIS"));
    CREDO_VERUM (   _locus(e, m, "B_COMMUNIS")
                 < _locus(e, m, "U_SECUNDA_HOSPITIS"));

    /* textus compositus derivationi sectionum servit: sys/b.h
     * poscit sys/a.h, et a est NUNC textus hospitis */
    {
        constans character* plagula = "#include <sys/b.h>\n";
                 character* d;
                       i32  dm       = ZEPHYRUM;

        d = silva_lexicon_posix_derivare(e, m, plagula,
            (i32)strlen(plagula), c->piscina, &dm);
        CREDO_VERUM (_continet(d, dm, "B_COMMUNIS"));
        CREDO_VERUM (_continet(d, dm, "A_HOSPITIS"));
        CREDO_VERUM (_continet(d, dm, "BASIS_COMMUNIS"));
        CREDO_VERUM (!_continet(d, dm, "U_PRIMA_COMMUNIS"));
    }
}


    /* ==================================================
     * ERRORES: sectio sine responso, responsum sine sectione
     * ================================================== */

interior vacuum
_sectio_errores (
    CredoContextus* c)
{
             character  causa[CCLVI];
    constans character* e;
                   i32  m       = ZEPHYRUM;
                   i32  nondum  = ZEPHYRUM;

    /* u.h secunda responso caret */
    e = _componere(COMMUNE,
        "/* <sectio semper=\"verum\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/a.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/b.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"mac.h\" eadem=\"verum\"/> */\n",
        c->piscina, &m, &nondum, causa);
    CREDO_NIHIL (e);
    CREDO_VERUM (strcmp(causa, "sectio sine responso: u.h (2)")
        == ZEPHYRUM);

    /* basis (semper) responso caret */
    e = _componere(COMMUNE,
        "/* <sectio caput=\"sys/a.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/b.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"mac.h\" eadem=\"verum\"/> */\n",
        c->piscina, &m, &nondum, causa);
    CREDO_NIHIL (e);
    CREDO_VERUM (strcmp(causa, "sectio sine responso: semper (1)")
        == ZEPHYRUM);

    /* responsum sectioni quae in communi non est */
    e = _componere(COMMUNE,
        "/* <sectio semper=\"verum\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/a.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/b.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"mac.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"aliena.h\" eadem=\"verum\"/> */\n",
        c->piscina, &m, &nondum, causa);
    CREDO_NIHIL (e);
    CREDO_VERUM (strcmp(causa, "responsum sine sectione: aliena.h (1)")
        == ZEPHYRUM);

    /* responsum tertium u.h, sectiones duae */
    e = _componere(COMMUNE,
        "/* <sectio semper=\"verum\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/a.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/b.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"mac.h\" eadem=\"verum\"/> */\n",
        c->piscina, &m, &nondum, causa);
    CREDO_NIHIL (e);
    CREDO_VERUM (strcmp(causa, "responsum sine sectione: u.h (3)")
        == ZEPHYRUM);

    /* supplementum vacuum: sectio prima nominatur */
    e = _componere(COMMUNE, "", c->piscina, &m, &nondum, causa);
    CREDO_NIHIL (e);
    CREDO_VERUM (strcmp(causa, "sectio sine responso: semper (1)")
        == ZEPHYRUM);

    /* signum 'eadem' CUM textu: ambiguum, recusatur */
    e = _componere(COMMUNE,
        "/* <sectio semper=\"verum\" eadem=\"verum\"/> */\n"
        "typedef int FURTIVUS;\n"
        "/* <sectio caput=\"sys/a.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/b.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"mac.h\" eadem=\"verum\"/> */\n",
        c->piscina, &m, &nondum, causa);
    CREDO_NIHIL (e);
    CREDO_VERUM (strcmp(causa, "responsum nudum cum textu: semper (1)")
        == ZEPHYRUM);
}


    /* ==================================================
     * REALE: systema_posix.h cum systema_linux.h
     * ================================================== */

interior vacuum
_sectio_reale (
    CredoContextus* c)
{
       chorda commune     =
           filum_legere_totum("silva/fontes/systema_posix.h",
                              c->piscina);
       chorda supplementum  =
           filum_legere_totum("silva/fontes/systema_linux.h",
                              c->piscina);
             character  causa[CCLVI];
    constans character* e;
                   i32  m       = ZEPHYRUM;
                   i32  nondum  = XCIX;

    CREDO_VERUM (commune.mensura > ZEPHYRUM);
    CREDO_VERUM (supplementum.mensura > ZEPHYRUM);
    si (commune.mensura <= ZEPHYRUM || supplementum.mensura <= ZEPHYRUM)
    {
        redde;
    }
    causa[ZEPHYRUM] = '\0';
    e = silva_lexicon_hospitis_componere(c->piscina,
        (constans character*)commune.datum, (i32)commune.mensura,
        (constans character*)supplementum.datum,
        (i32)supplementum.mensura, &m, &nondum, causa, CCLVI);
    CREDO_NON_NIHIL (e);
    CREDO_VERUM (causa[ZEPHYRUM] == '\0');
    si (e == NIHIL)
    {
        imprimere("  causa: %s\n", causa);
        redde;
    }
    /* opus 4 turma I (typi fundamentales, tempora, stat; et
     * postulata_atomica, quam gcc aliter recusat): septem sectiones
     * responsum habent, XLVI 'nondum' manent. Numerus cum turma
     * quaque decrescit, ad zephyrum in fine operis 4. */
    /* turma II (fcntl, *at, errno, access, wait): septem sectiones
     * amplius, turma III tres, turma IV quattuor, turma V sex,
     * turma VI una, turma VII XXV: NULLA manet (finis operis 4) */
    CREDO_VERUM (nondum == ZEPHYRUM);
    /* hospes ipse: bracchia domus '#ifdef __linux__' eligit */
    CREDO_VERUM (_continet(e, m, "#define __linux__ 1"));
    /* stat Linux: membra temporum glibc, nulla Darwin (commentaria
     * nomina Darwin memorant, ergo declarationes quaeruntur) */
    CREDO_VERUM (_continet(e, m, "struct timespec st_mtim;"));
    CREDO_VERUM (!_continet(e, m, "struct timespec st_mtimespec;"));
    CREDO_VERUM (!_continet(e, m, "struct timespec st_birthtimespec;"));
    CREDO_VERUM (_continet(e, m, "typedef unsigned long      dev_t;"));
    CREDO_VERUM (_continet(e, m, "#define CLOCK_MONOTONIC 1"));
    CREDO_VERUM (!_continet(e, m, "CLOCK_UPTIME_RAW"));
    /* sectio 'eadem' (sys/time.h) textum communem servat */
    CREDO_VERUM (_continet(e, m, "int gettimeofday(struct timeval* tp,"
        " void* tzp);"));
    /* turma II: valores Linux, nulli Darwin */
    CREDO_VERUM (_continet(e, m, "#define AT_FDCWD   -100"));
    CREDO_VERUM (!_continet(e, m, "#define AT_FDCWD   -2"));
    CREDO_VERUM (_continet(e, m, "#define O_CREAT    0x0040"));
    CREDO_VERUM (_continet(e, m, "#define EAGAIN      11"));
    CREDO_VERUM (!_continet(e, m, "#define EAGAIN      35"));
    CREDO_VERUM (_continet(e, m, "#define ENAMETOOLONG 36"));
    CREDO_VERUM (!_continet(e, m, "#define O_EVTONLY"));
    /* atomica: declarationes etiam sub gcc celatae */
    CREDO_VERUM (_continet(e, m,
        "#if !defined(__clang__) && !defined(__GNUC__)"));
    /* turma III: dirent glibc, nfds_t et fd_set longa */
    CREDO_VERUM (!_continet(e, m, "d_seekoff"));
    CREDO_VERUM (!_continet(e, m, "d_namlen"));
    CREDO_VERUM (_continet(e, m, "char d_name[256];"));
    CREDO_VERUM (_continet(e, m, "typedef struct __dirstream DIR;"));
    CREDO_VERUM (_continet(e, m, "typedef unsigned long nfds_t;"));
    CREDO_VERUM (!_continet(e, m, "typedef unsigned int nfds_t;"));
    CREDO_VERUM (_continet(e, m, "long __opacum[16];"));
    CREDO_VERUM (!_continet(e, m, "int __opacum[32];"));
    /* turma IV: signa, sigaction, contextus, termios, ioctl */
    CREDO_VERUM (_continet(e, m, "#define SIGUSR1  10"));
    CREDO_VERUM (!_continet(e, m, "#define SIGUSR1  30"));
    CREDO_VERUM (_continet(e, m, "#define SA_SIGINFO  0x0004"));
    CREDO_VERUM (!_continet(e, m, "#define SA_SIGINFO  0x0040"));
    CREDO_VERUM (_continet(e, m, "unsigned long __val[16];"));
    CREDO_VERUM (_continet(e, m, "gregs[23];"));
    CREDO_VERUM (!_continet(e, m, "struct __darwin_ucontext"));
    CREDO_VERUM (_continet(e, m, "unsigned char c_cc[32];"));
    CREDO_VERUM (!_continet(e, m, "unsigned char c_cc[20];"));
    CREDO_VERUM (_continet(e, m, "#define TIOCGWINSZ 0x5413UL"));
    CREDO_VERUM (!_continet(e, m, "#define TIOCGWINSZ 0x40087468UL"));
    /* sectio 'eadem' (signal.h prima) textum communem servat */
    CREDO_VERUM (_continet(e, m, "#define SIGPIPE 13"));
    /* turma V: socketa et nomina */
    CREDO_VERUM (_continet(e, m, "#define SOL_SOCKET   1"));
    CREDO_VERUM (!_continet(e, m, "#define SOL_SOCKET   0xffff"));
    CREDO_VERUM (_continet(e, m, "#define AF_INET6    10"));
    CREDO_VERUM (_continet(e, m, "#define MSG_NOSIGNAL 0x4000"));
    CREDO_VERUM (!_continet(e, m, "#define SO_NOSIGPIPE"));
    CREDO_VERUM (_continet(e, m, "unsigned short sa_family;"));
    CREDO_VERUM (!_continet(e, m, "unsigned char sa_len;"));
    CREDO_VERUM (!_continet(e, m, "unsigned char sin_len;"));
    CREDO_VERUM (_continet(e, m, "sun_path[108];"));
    CREDO_VERUM (!_continet(e, m, "sun_path[104];"));
    CREDO_VERUM (_continet(e, m, "#define AI_NUMERICSERV  0x00000400"));
    CREDO_VERUM (_continet(e, m, "#define EAI_NONAME      -2"));
    /* sectio 'eadem' (ifaddrs.h) textum communem servat */
    CREDO_VERUM (_continet(e, m, "int  getifaddrs(struct ifaddrs**"
        " tabulatum);"));
    /* turma VI: mmap */
    CREDO_VERUM (_continet(e, m, "#define MAP_ANON    0x20"));
    CREDO_VERUM (!_continet(e, m, "#define MAP_ANON    0x1000"));
    CREDO_VERUM (!_continet(e, m, "#define MAP_JIT"));
    CREDO_VERUM (_continet(e, m, "#define PROT_EXEC   0x04"));
    /* turma VII: reliqua. Nulla sectio 'nondum' manet, ergo nullus
     * textus Darwin solius in compositione Linux */
    CREDO_VERUM (!_continet(e, m, "pthread_jit_write_protect_np"));
    CREDO_VERUM (_continet(e, m, "pthread_atfork"));
    CREDO_VERUM (!_continet(e, m, "sys_icache_invalidate"));
    CREDO_VERUM (_continet(e, m, "sigjmp_buf[25];"));
    CREDO_VERUM (!_continet(e, m, "sigjmp_buf[49];"));
    CREDO_VERUM (_continet(e, m, "sysname[65];"));
    CREDO_VERUM (!_continet(e, m, "_SYS_NAMELEN"));
    CREDO_VERUM (!_continet(e, m, "getpeereid"));
    CREDO_VERUM (_continet(e, m, "#define _SC_NPROCESSORS_ONLN 84"));
    CREDO_VERUM (_continet(e, m, "#define RTLD_GLOBAL 0x100"));
    CREDO_VERUM (!_continet(e, m, "#define RTLD_GLOBAL 0x8"));
    CREDO_VERUM (!_continet(e, m, "openpty"));
    CREDO_VERUM (_continet(e, m, "#define RLIMIT_CORE 4"));
    CREDO_VERUM (!_continet(e, m, "rusage_info_v4"));
    CREDO_VERUM (!_continet(e, m, "struct kevent"));
    CREDO_VERUM (!_continet(e, m, "proc_pid_rusage"));
    CREDO_VERUM (!_continet(e, m, "__ARM_FEATURE_SHA2"));
    CREDO_VERUM (!_continet(e, m, "ANativeActivity"));
    CREDO_VERUM (!_continet(e, m, "__android_log"));
    /* sectiones 'eadem' (utime.h, stdio.h) textum communem servant */
    CREDO_VERUM (_continet(e, m, "struct utimbuf"));
    CREDO_VERUM (_continet(e, m, "snprintf"));
}


    /* ==================================================
     * REALE C89: systema_c89.h cum supplementis hospitum (officina
     * M6 II.2). Valores in machinis veris mensi (clang, gcc, cl).
     * ================================================== */

/* systema_c89.h pro hospite compositum; NIHIL si quid deest */


    /* ==================================================
     * PROPRIA: sectio quam hospes solus habet (M6 II.6)
     * ================================================== */

hic_manens constans character SUPPLEMENTUM_PROPRIUM[] =
    "/* <sectio semper=\"verum\" eadem=\"verum\"/> */\n"
    "/* <sectio caput=\"sys/a.h\" abest=\"verum\"/> */\n"
    "/* <sectio caput=\"u.h\" abest=\"verum\"/> */\n"
    "/* <sectio caput=\"sys/b.h\" eadem=\"verum\"/> */\n"
    "/* <sectio caput=\"u.h\"/> */\n"
    "int U_SECUNDA_HOSPITIS(void);\n"
    "/* <sectio caput=\"win.h\" propria=\"verum\"/> caput hospitis */\n"
    "int WIN_PROPRIA(void);\n"
    "/* <sectio caput=\"mac.h\" abest=\"verum\"/> */\n"
    "/* <sectio caput=\"vetitum.h\" propria=\"verum\""
    " abest=\"verum\"/> */\n";

interior vacuum
_sectio_propria (
    CredoContextus* c)
{
             character  causa[CCLVI];
    constans character* e;
                   i32  m       = ZEPHYRUM;
                   i32  nondum  = XCIX;

    e = _componere(COMMUNE, SUPPLEMENTUM_PROPRIUM, c->piscina, &m,
        &nondum, causa);
    CREDO_NON_NIHIL (e);
    si (e == NIHIL)
    {
        imprimere("  causa: %s\n", causa);
        redde;
    }
    CREDO_VERUM (m == (i32)strlen(e));
    CREDO_VERUM (nondum == ZEPHYRUM);

    /* propria: textus cum signo suo additur, POST omnes communes */
    CREDO_VERUM (_continet(e, m, "int WIN_PROPRIA(void);"));
    CREDO_VERUM (_continet(e, m, "<sectio caput=\"win.h\""));
    CREDO_VERUM (   _locus(e, m, "WIN_PROPRIA")
                 > _locus(e, m, "U_SECUNDA_HOSPITIS"));
    /* propria absens: nihil praeter titulum in signo absentiae */
    CREDO_VERUM (!_continet(e, m, "<sectio caput=\"vetitum.h\""));

    /* signum absentiae: omnes tituli absentes, ordine supplementi;
     * u.h ibi stat QUAMQUAM sectio altera u.h vivit (consumptor
     * subtrahit) */
    CREDO_VERUM (_continet(e, m,
        "/* <absentia capita=\"sys/a.h,u.h,mac.h,vetitum.h\"/> */\n"));
    CREDO_VERUM (_locus(e, m, "<absentia") > _locus(e, m,
        "WIN_PROPRIA"));

    /* derivatio capitis proprii ex textu composito */
    {
        constans character* plagula = "#include <win.h>\n";
                 character* d;
                       i32  dm       = ZEPHYRUM;

        d = silva_lexicon_posix_derivare(e, m, plagula,
            (i32)strlen(plagula), c->piscina, &dm);
        CREDO_VERUM (_continet(d, dm, "WIN_PROPRIA"));
        CREDO_VERUM (!_continet(d, dm, "U_SECUNDA_HOSPITIS"));
    }

    /* 'propria' cum sectione communi eiusdem tituli: mendacium */
    e = _componere(COMMUNE,
        "/* <sectio semper=\"verum\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/a.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/b.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"mac.h\" propria=\"verum\"/> */\n"
        "int MAC_FALSA(void);\n",
        c->piscina, &m, &nondum, causa);
    CREDO_NIHIL (e);
    CREDO_VERUM (strcmp(causa,
        "responsum proprium cum sectione communi: mac.h (1)")
        == ZEPHYRUM);

    /* sine absentibus signum deest: textus octetim ut olim */
    e = _componere(COMMUNE,
        "/* <sectio semper=\"verum\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/a.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"sys/b.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"u.h\" eadem=\"verum\"/> */\n"
        "/* <sectio caput=\"mac.h\" eadem=\"verum\"/> */\n",
        c->piscina, &m, &nondum, causa);
    CREDO_NON_NIHIL (e);
    si (e != NIHIL)
    {
        CREDO_VERUM (m == (i32)strlen(COMMUNE));
        CREDO_VERUM (memcmp(e, COMMUNE, (memoriae_index)m)
            == ZEPHYRUM);
    }
}


    /* ==================================================
     * REALE WINDOWS: supplementum POSIX verum pro Windows (M6 II.6)
     * ================================================== */

interior vacuum
_sectio_reale_windows (
    CredoContextus* c)
{
       chorda commune     =
           filum_legere_totum("silva/fontes/systema_posix.h",
                              c->piscina);
       chorda supplementum  =
           filum_legere_totum("silva/fontes/systema_posix_windows.h",
                              c->piscina);
             character  causa[CCLVI];
    constans character* e;
                   i32  m       = ZEPHYRUM;
                   i32  nondum  = XCIX;

    CREDO_VERUM (commune.mensura > ZEPHYRUM);
    CREDO_VERUM (supplementum.mensura > ZEPHYRUM);
    si (commune.mensura <= ZEPHYRUM || supplementum.mensura <= ZEPHYRUM)
    {
        redde;
    }
    causa[ZEPHYRUM] = '\0';
    e = silva_lexicon_hospitis_componere(c->piscina,
        (constans character*)commune.datum, (i32)commune.mensura,
        (constans character*)supplementum.datum,
        (i32)supplementum.mensura, &m, &nondum, causa, CCLVI);
    CREDO_NON_NIHIL (e);
    si (e == NIHIL)
    {
        imprimere("  causa: %s\n", causa);
        redde;
    }
    /* numerus apertarum ZEPHYRUS: nihil tacite Darwin manet */
    CREDO_VERUM (nondum == ZEPHYRUM);

    /* valores et formae bibliothecae C Microsoft (cl certificat) */
    CREDO_VERUM (_continet(e, m, "#define O_CREAT    0x0100"));
    CREDO_VERUM (!_continet(e, m, "#define O_CREAT    0x0200"));
    CREDO_VERUM (_continet(e, m, "#define ENAMETOOLONG 38"));
    CREDO_VERUM (_continet(e, m, "#define EAGAIN      11"));
    CREDO_VERUM (_continet(e, m, " long st_size;"));
    CREDO_VERUM (!_continet(e, m, "st_birthtimespec"));
    CREDO_VERUM (_continet(e, m,
        "typedef long long          int64_t;"));
    CREDO_VERUM (!_continet(e, m,
        "typedef long               int64_t;"));

    /* capita propria Windows */
    CREDO_VERUM (_continet(e, m, "<sectio caput=\"io.h\""));
    CREDO_VERUM (_continet(e, m, "<sectio caput=\"direct.h\""));
    CREDO_VERUM (_continet(e, m, "<sectio caput=\"process.h\""));
    /* (forma formatoris: nomen in linea sua) */
    CREDO_VERUM (_continet(e, m, "\ngetpid (void);"));
    CREDO_VERUM (_continet(e, m, "\nmkdir (\n    const char* via);"));

    /* nihil POSIX solius: nec declarationes nec sectiones */
    CREDO_VERUM (!_continet(e, m, "fork(void)"));
    CREDO_VERUM (!_continet(e, m, "struct sigaction"));
    CREDO_VERUM (!_continet(e, m, "struct dirent"));
    CREDO_VERUM (!_continet(e, m, "<sectio caput=\"unistd.h\""));
    CREDO_VERUM (!_continet(e, m, "__ARM_NEON"));

    /* signum absentiae: capita POSIX nominata. windows.h ab M6 2b.2
     * ABEST ex signo: sectionem propriam habet (nucleus declaratus) */
    CREDO_VERUM (_continet(e, m, "<sectio caput=\"windows.h\""));
    {
        s32 signum = _locus(e, m, "<absentia capita=\"");

        CREDO_VERUM (signum > ZEPHYRUM);
        si (signum > ZEPHYRUM)
        {
            constans character* cauda  = e + signum;
                           i32  mc     = m - (i32)signum;

            CREDO_VERUM (_continet(cauda, mc, "unistd.h"));
            CREDO_VERUM (_continet(cauda, mc, "dirent.h"));
            CREDO_VERUM (_continet(cauda, mc, "sys/socket.h"));
            CREDO_VERUM (!_continet(cauda, mc, "windows.h"));
            CREDO_VERUM (!_continet(cauda, mc, "sys/stat.h"));
            CREDO_VERUM (!_continet(cauda, mc, "io.h"));
        }
    }
}


interior constans character*
_c89_componere (
         CredoContextus* c,
    constans character* hospes,
                   i32* m)
{
    constans character* via = silva_lexicon_hospitis_via_c89(hospes);
                chorda  commune =
                    filum_legere_totum("silva/fontes/systema_c89.h",
                              c->piscina);
                chorda  supplementum;
             character  causa[CCLVI];
    constans character* e;
                   i32  nondum = XCIX;

    CREDO_NON_NIHIL (via);
    CREDO_VERUM (commune.mensura > ZEPHYRUM);
    si (via == NIHIL || commune.mensura <= ZEPHYRUM)
    {
        redde NIHIL;
    }
    supplementum = filum_legere_totum(via, c->piscina);
    CREDO_VERUM (supplementum.mensura > ZEPHYRUM);
    si (supplementum.mensura <= ZEPHYRUM)
    {
        redde NIHIL;
    }
    causa[ZEPHYRUM] = '\0';
    e = silva_lexicon_hospitis_componere(c->piscina,
        (constans character*)commune.datum, (i32)commune.mensura,
        (constans character*)supplementum.datum,
        (i32)supplementum.mensura, m, &nondum, causa, CCLVI);
    CREDO_NON_NIHIL (e);
    si (e == NIHIL)
    {
        imprimere("  causa: %s\n", causa);
        redde NIHIL;
    }
    /* supplementum dictum TOTUM est: nulla sectio 'nondum' */
    CREDO_VERUM (nondum == ZEPHYRUM);
    redde e;
}

interior vacuum
_sectio_reale_c89 (
    CredoContextus* c)
{
       chorda commune =
           filum_legere_totum("silva/fontes/systema_c89.h",
                              c->piscina);
    constans character* t   = (constans character*)commune.datum;
                   i32  tm  = (i32)commune.mensura;
    constans character* e;
                   i32  m = ZEPHYRUM;

    /* viae supplementorum: macos textu communi utitur */
    CREDO_NIHIL (silva_lexicon_hospitis_via_c89("macos"));
    CREDO_NIHIL (silva_lexicon_hospitis_via_c89("ignotus"));
    CREDO_NIHIL (silva_lexicon_hospitis_via_c89(NIHIL));
    si (silva_lexicon_hospitis_via_c89("linux") != NIHIL)
    {
        CREDO_VERUM (strcmp(silva_lexicon_hospitis_via_c89("linux"),
            "silva/fontes/systema_c89_linux.h") == ZEPHYRUM);
    }
    si (silva_lexicon_hospitis_via_c89("windows") != NIHIL)
    {
        CREDO_VERUM (strcmp(silva_lexicon_hospitis_via_c89("windows"),
            "silva/fontes/systema_c89_windows.h") == ZEPHYRUM);
    }

    /* textus communis = macos: duo errores veteres correcti, cetera
     * ut erant */
    CREDO_VERUM (tm > ZEPHYRUM);
    CREDO_VERUM (_continet(t, tm, "typedef unsigned long size_t;"));
    CREDO_VERUM (_continet(t, tm, "#define LONG_MAX   "
        "9223372036854775807L"));
    CREDO_VERUM (_continet(t, tm, "typedef unsigned long clock_t;"));
    CREDO_VERUM (_continet(t, tm, "#define TMP_MAX      308915776"));
    CREDO_VERUM (_continet(t, tm, "typedef int jmp_buf[48];"));
    CREDO_VERUM (_continet(t, tm, "#define BUFSIZ       1024"));

    /* WINDOWS x64 */
    e = _c89_componere(c, "windows", &m);
    si (e != NIHIL)
    {
        CREDO_VERUM (_continet(e, m,
            "typedef unsigned long long size_t;"));
        CREDO_VERUM (!_continet(e, m, "typedef unsigned long size_t;"));
        CREDO_VERUM (_continet(e, m, "typedef long long          "
            "ptrdiff_t;"));
        CREDO_VERUM (_continet(e, m, "typedef unsigned short     "
            "wchar_t;"));
        CREDO_VERUM (_continet(e, m, "#define LONG_MAX   2147483647L"));
        CREDO_VERUM (_continet(e, m,
            "#define ULONG_MAX  4294967295UL"));
        CREDO_VERUM (!_continet(e, m, "9223372036854775807L"));
        CREDO_VERUM (_continet(e, m, "typedef long long fpos_t;"));
        CREDO_VERUM (_continet(e, m, "#define BUFSIZ       512"));
        CREDO_VERUM (_continet(e, m, "#define FILENAME_MAX 260"));
        CREDO_VERUM (_continet(e, m, "#define L_tmpnam     260"));
        CREDO_VERUM (_continet(e, m,
            "#define TMP_MAX      2147483647"));
        CREDO_VERUM (_continet(e, m, "#define _IOLBF       64"));
        CREDO_VERUM (_continet(e, m, "#define _IONBF       4"));
        CREDO_VERUM (_continet(e, m, "#define RAND_MAX     32767"));
        CREDO_VERUM (_continet(e, m, "typedef long      clock_t;"));
        CREDO_VERUM (_continet(e, m, "typedef long long time_t;"));
        CREDO_VERUM (_continet(e, m, "#define CLOCKS_PER_SEC 1000L"));
        CREDO_VERUM (_continet(e, m, "typedef long long jmp_buf[32];"));
        CREDO_VERUM (_continet(e, m, "#define SIGABRT 22"));
        CREDO_VERUM (!_continet(e, m, "#define SIGABRT 6"));
        /* sectiones 'eadem' textum communem servant */
        CREDO_VERUM (_continet(e, m, "#define LC_CTYPE    2"));
        CREDO_VERUM (_continet(e, m, "#define INT_MAX    2147483647"));
        CREDO_VERUM (_continet(e, m, "#define SIGTERM 15"));
        CREDO_VERUM (_continet(e, m, "struct lconv {"));
        CREDO_VERUM (_continet(e, m, "#define assert(expressio)"));
        CREDO_VERUM (_continet(e, m, "titulus=\"remove\""));
    }

    /* LINUX x86-64 */
    e = _c89_componere(c, "linux", &m);
    si (e != NIHIL)
    {
        CREDO_VERUM (_continet(e, m, "typedef unsigned long size_t;"));
        CREDO_VERUM (_continet(e, m, "#define LONG_MAX   "
            "9223372036854775807L"));
        CREDO_VERUM (_continet(e, m, "} fpos_t;"));
        CREDO_VERUM (!_continet(e, m, "typedef long fpos_t;"));
        CREDO_VERUM (_continet(e, m, "#define BUFSIZ       8192"));
        CREDO_VERUM (_continet(e, m, "#define FILENAME_MAX 4096"));
        CREDO_VERUM (_continet(e, m, "#define FOPEN_MAX    16"));
        CREDO_VERUM (_continet(e, m, "#define L_tmpnam     20"));
        CREDO_VERUM (_continet(e, m, "#define TMP_MAX      238328"));
        CREDO_VERUM (_continet(e, m, "typedef long clock_t;"));
        CREDO_VERUM (_continet(e, m, "typedef long jmp_buf[25];"));
        CREDO_VERUM (_continet(e, m, "#define LC_ALL      6"));
        CREDO_VERUM (_continet(e, m, "#define LC_CTYPE    0"));
        CREDO_VERUM (!_continet(e, m, "#define LC_CTYPE    2"));
        CREDO_VERUM (_continet(e, m, "#define SIGABRT 6"));
        CREDO_VERUM (_continet(e, m,
            "#define RAND_MAX     2147483647"));
        CREDO_VERUM (_continet(e, m, "struct lconv {"));
    }
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "hospes", _sectio_hospes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sine supplemento", _sectio_sine_supplemento, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "regula", _sectio_regula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "errores", _sectio_errores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reale", _sectio_reale, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reale c89", _sectio_reale_c89, NIHIL, NIHIL, NIHIL, NIHIL },
    { "propria", _sectio_propria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reale windows", _sectio_reale_windows, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("silva_lexicon_hospitis", SECTIONES);
}
