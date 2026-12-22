/* systema_c89_windows.h - supplementum hospitis ad systema_c89.h
 *
 * Windows x64 (cl, UCRT): longus IV octetorum, size_t longus longus.
 * Sectioni CUIQUE textus communis respondet (forma
 * silva_lexicon_hospitis.h): textus hic sectionem substituit, aut
 * 'eadem' textum communem servat. Numquam solum legitur - componitur
 * (silva_lexicon_hospitis_componere). Valores in machina vera mensi
 * et per officina/auspex_c89.sh certificati.
 */


/* ==================================================
 * <sectio caput="stddef.h"/>
 * Typi fundamentales (Windows x64: LLP64, wchar_t XVI bitorum)
 * ================================================== */

typedef unsigned long long size_t;
typedef long long          ptrdiff_t;
typedef unsigned short     wchar_t;

/* <sectio caput="stddef.h" eadem="verum"/> */

/* <sectio caput="limits.h"/> fines longi: XXXII bitorum */
#define LONG_MIN   (-2147483647L - 1L)
#define LONG_MAX   2147483647L
#define ULONG_MAX  4294967295UL

/* <sectio caput="limits.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="stdio.h"/>
 * stdio.h - typi et macra (Windows)
 * ================================================== */

typedef struct _systema_FILE FILE;
typedef long long fpos_t;

extern FILE* stdin;
extern FILE* stdout;
extern FILE* stderr;

#define EOF          (-1)
#define BUFSIZ       512
#define FILENAME_MAX 260
#define FOPEN_MAX    20
#define L_tmpnam     260
#define TMP_MAX      2147483647
#define SEEK_SET     0
#define SEEK_CUR     1
#define SEEK_END     2
#define _IOFBF       0
#define _IOLBF       64
#define _IONBF       4

/* <sectio caput="stdio.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="stdlib.h"/>
 * stdlib.h - typi et macra (Windows: RAND_MAX XV bitorum)
 * ================================================== */

typedef struct { int quot; int rem; }   div_t;
typedef struct { long quot; long rem; } ldiv_t;

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define RAND_MAX     32767
#define MB_CUR_MAX   1

/* <sectio caput="stdlib.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="time.h"/>
 * time.h - typi (Windows: clock_t longus IV octetorum, time_t LXIV
 * bitorum, mille ictus in secundo)
 * ================================================== */

typedef long      clock_t;
typedef long long time_t;

#define CLOCKS_PER_SEC 1000L

/* <sectio caput="time.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="setjmp.h"/>
 * setjmp.h - jmp_buf CCLVI octetorum. Ordinatio vera XVI est (C89
 * eam petere nequit): hic VIII, magnitudo sola certificatur.
 * ================================================== */

typedef long long jmp_buf[32];

/* <sectio caput="setjmp.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="signal.h"/>
 * signal.h - typi et numeri signorum (Windows: SIGABRT XXII)
 * ================================================== */

typedef int sig_atomic_t;
typedef void (*_systema_tractator_signi)(int);

#define SIG_DFL ((_systema_tractator_signi)0)
#define SIG_IGN ((_systema_tractator_signi)1)
#define SIG_ERR ((_systema_tractator_signi)-1)
#define SIGABRT 22
#define SIGFPE  8
#define SIGILL  4
#define SIGINT  2
#define SIGSEGV 11
#define SIGTERM 15

/* <sectio caput="signal.h" eadem="verum"/> */

/* <sectio caput="locale.h" eadem="verum"/> */

/* <sectio caput="locale.h" eadem="verum"/> */
