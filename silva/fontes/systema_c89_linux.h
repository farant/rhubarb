/* systema_c89_linux.h - supplementum hospitis ad systema_c89.h
 *
 * Linux x86-64 (glibc): LP64 ut Darwin; stdio, clock_t, jmp_buf,
 * categoriae locales differunt.
 * Sectioni CUIQUE textus communis respondet (forma
 * silva_lexicon_hospitis.h): textus hic sectionem substituit, aut
 * 'eadem' textum communem servat. Numquam solum legitur - componitur
 * (silva_lexicon_hospitis_componere). Valores in machina vera mensi
 * et per officina/auspex_c89.sh certificati.
 */

/* <sectio caput="stddef.h" eadem="verum"/> */

/* <sectio caput="stddef.h" eadem="verum"/> */

/* <sectio caput="limits.h" eadem="verum"/> */

/* <sectio caput="limits.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="stdio.h"/>
 * stdio.h - typi et macra (glibc: fpos_t XVI octetorum)
 * ================================================== */

typedef struct _systema_FILE FILE;
typedef struct {
    long _systema_positio;
    long _systema_status;
} fpos_t;

extern FILE* stdin;
extern FILE* stdout;
extern FILE* stderr;

#define EOF          (-1)
#define BUFSIZ       8192
#define FILENAME_MAX 4096
#define FOPEN_MAX    16
#define L_tmpnam     20
#define TMP_MAX      238328
#define SEEK_SET     0
#define SEEK_CUR     1
#define SEEK_END     2
#define _IOFBF       0
#define _IOLBF       1
#define _IONBF       2

/* <sectio caput="stdio.h" eadem="verum"/> */

/* <sectio caput="stdlib.h" eadem="verum"/> */

/* <sectio caput="stdlib.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="time.h"/>
 * time.h - typi (glibc: clock_t SIGNATUS)
 * ================================================== */

typedef long clock_t;
typedef long time_t;

#define CLOCKS_PER_SEC 1000000L

/* <sectio caput="time.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="setjmp.h"/>
 * setjmp.h - jmp_buf glibc x86-64: CC octeti
 * ================================================== */

typedef long jmp_buf[25];

/* <sectio caput="setjmp.h" eadem="verum"/> */

/* <sectio caput="signal.h" eadem="verum"/> */

/* <sectio caput="signal.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="locale.h"/>
 * locale.h - categoriae glibc (omnes a Darwin differunt)
 * ================================================== */

#define LC_ALL      6
#define LC_COLLATE  3
#define LC_CTYPE    0
#define LC_MONETARY 4
#define LC_NUMERIC  1
#define LC_TIME     2

/* <sectio caput="locale.h" eadem="verum"/> */
