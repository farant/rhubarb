/* systema_c89.h - Superficies bibliothecae normae ISO C89
 *
 * PLAGULA CONSILII OFFICINAE (silva-semantica-design.md DECISUS 1,
 * officina-spec-v2.md): UNUM documentum = superficies externa
 * semanticae = superficies aedificatorum machinulae (M2 eandem
 * leget). Manu scripta semel, in aeternum versionata (exemplar
 * latina.h). VANILLA C89 - a silva ipsa parsatur (numquam a clang
 * compilatur; haruspex de typis systematis solum OPACITATEM
 * asserit, numquam interna - partitio provenientiae, consilium
 * par VIII).
 *
 * Formae typorum SYNTHETICAE sunt (FILE incompleta, jmp_buf
 * simplex): machinula aedificata numquam interna systematis
 * dereferat (regula M2 nominata). Typi ordine definiuntur ne
 * quid ante definitionem usurpetur - parsura sine ambiguis.
 *
 * HOSPITES (officina M6 II.2): textus hic formas et valores Darwin
 * arm64 fert. Signa sectionum (forma silva_lexicon_hospitis.h)
 * partes quae ab hospite pendent a partibus communibus separant;
 * supplementa systema_c89_linux.h et systema_c89_windows.h sectioni
 * CUIQUE respondent. Signa commentaria sunt: qui textum hunc
 * crudum legit (examen, percursus) nihil mutatum videt. Valores
 * certificat officina/auspex_c89.sh contra capita vera hospitis.
 */


/* ==================================================
 * <sectio caput="stddef.h"/>
 * Typi fundamentales (stddef.h) - PARS HOSPITIS
 * ================================================== */

typedef unsigned long size_t;
typedef long          ptrdiff_t;
typedef int           wchar_t;

/* <sectio caput="stddef.h"/> pars communis: NULL, offsetof; stdarg,
 * errno, limits usque ad int */
#define NULL ((void*)0)

/* offsetof TYPUM accipit - vocatio functionis esse nequit, ergo sine
 * macro 'offsetof(T, m)' error syntaxis erat (silva-migratio T16a).
 * Definitio C89 classica. */
#define offsetof(typus, membrum) ((size_t)&(((typus*)0)->membrum))


/* ==================================================
 * stdarg.h - macra, ut in capite compilatoris
 *
 * va_arg TYPUM accipit: sine macro 'va_arg(va, char*)' vocatio
 * functionis cum typo in sede argumenti erat - ERROR syntaxis
 * (lapide bugs/009; silva-migratio T16a). Expansio C89 valida quae
 * sedes vocationis servat: ISO typum postulat 'cuius monstrator per
 * * postfixum fit', ergo (typus*) semper valet. va_start/va_end
 * antea 'vocatio implicita' suspecta falsa dabant (lib/silex.c).
 * Nota prior 'machinula eas specialiter tractabit' (audit
 * 2026-07-08) numquam aedificata est - machinula va_* non tangit.
 * ================================================== */

typedef char* va_list;

#define va_start(argumenta, ultimus) \
    ((void)((argumenta) = (va_list)&(ultimus)))
#define va_arg(argumenta, typus) (*(typus*)(argumenta))
#define va_end(argumenta) ((void)(argumenta))


/* ==================================================
 * errno.h
 * ================================================== */

extern int errno;

#define EDOM   33
#define ERANGE 34


/* ==================================================
 * limits.h (praecipua)
 * ================================================== */

#define CHAR_BIT   8
#define SCHAR_MIN  (-128)
#define SCHAR_MAX  127
#define UCHAR_MAX  255
#define CHAR_MIN   SCHAR_MIN
#define CHAR_MAX   SCHAR_MAX
#define SHRT_MIN   (-32768)
#define SHRT_MAX   32767
#define USHRT_MAX  65535
#define INT_MIN    (-2147483647 - 1)
#define INT_MAX    2147483647
#define UINT_MAX   4294967295U
/* <sectio caput="limits.h"/> PARS HOSPITIS: fines longi.
 * LP64 (arm64 Apple): longus = 64 bit - valores ILP32 falsi erant
 * (M0b Chunk A correctio; typos suffixa dant, valores hi) */
#define LONG_MIN   (-9223372036854775807L - 1L)
#define LONG_MAX   9223372036854775807L
#define ULONG_MAX  18446744073709551615UL

/* <sectio caput="limits.h"/> pars communis: ctype.h, string.h */


/* ==================================================
 * ctype.h
 * ================================================== */

int
isalnum (
    int c);
int
isalpha (
    int c);
int
iscntrl (
    int c);
int
isdigit (
    int c);
int
isgraph (
    int c);
int
islower (
    int c);
int
isprint (
    int c);
int
ispunct (
    int c);
int
isspace (
    int c);
int
isupper (
    int c);
int
isxdigit (
    int c);
int
tolower (
    int c);
int
toupper (
    int c);


/* ==================================================
 * string.h
 * ================================================== */

void*
memcpy (
          void* destinatio,
    const void* fons,
        size_t  n);
void*
memmove (
          void* destinatio,
    const void* fons,
        size_t  n);
char*
strcpy (
          char* destinatio,
    const char* fons);
char*
strncpy (
          char* destinatio,
    const char* fons,
        size_t  n);
char*
strcat (
          char* destinatio,
    const char* fons);
char*
strncat (
          char* destinatio,
    const char* fons,
        size_t  n);
int
memcmp (
    const void* a,
    const void* b,
        size_t  n);
int
strcmp (
    const char* a,
    const char* b);
int
strcoll (
    const char* a,
    const char* b);
int
strncmp (
    const char* a,
    const char* b,
        size_t  n);
size_t
strxfrm (
          char* destinatio,
    const char* fons,
        size_t  n);
void*
memchr (
    const void* s,
           int  c,
        size_t  n);
char*
strchr (
    const char* s,
           int  c);
size_t
strcspn (
    const char* s,
    const char* reicienda);
char*
strpbrk (
    const char* s,
    const char* accipienda);
char*
strrchr (
    const char* s,
           int  c);
size_t
strspn (
    const char* s,
    const char* accipienda);
char*
strstr (
    const char* s,
    const char* quaesitum);
char*
strtok (
          char* s,
    const char* separatores);
void*
memset (
      void* s,
       int  c,
    size_t  n);
char*
strerror (
    int errnum);
size_t
strlen (
    const char* s);


/* ==================================================
 * <sectio caput="stdio.h"/>
 * stdio.h - PARS HOSPITIS: typi et macra
 * ================================================== */

typedef struct _systema_FILE FILE;
typedef long fpos_t;

extern FILE* stdin;
extern FILE* stdout;
extern FILE* stderr;

#define EOF          (-1)
#define BUFSIZ       1024
#define FILENAME_MAX 1024
#define FOPEN_MAX    20
#define L_tmpnam     1024
#define TMP_MAX      308915776
#define SEEK_SET     0
#define SEEK_CUR     1
#define SEEK_END     2
#define _IOFBF       0
#define _IOLBF       1
#define _IONBF       2

/* <sectio caput="stdio.h"/> pars communis: functiones */

/* scriptura cruda extra canalem (codex 97, fabrica-8): liber lectionum
 * deletionem et motum per filum solum videt */
/* <gradus titulus="remove" genus="scriptura"
 *  pro="filum_delere (directorium vacuum quoque)"/> (codex 97) */
int
remove (
    const char* via);
/* <gradus titulus="rename" genus="scriptura" pro="filum_movere"/>
 * (codex 97) */
int
rename (
    const char* vetus,
    const char* novum);
FILE*
tmpfile (void);
char*
tmpnam (
    char* s);
int
fclose (
    FILE* fluxus);
int
fflush (
    FILE* fluxus);
/* canalis lectionum (codex 96): vocatio cruda liber lectionum non
 * videt - plagulae per filum (include/filum.h) leguntur et
 * scribuntur. */
/* <gradus titulus="fopen" genus="canalis" pro="lectiones_fopen (eadem forma), filum_legere_totum, filum_lector_aperire, filum_scriptor_aperire"/> */
FILE*
fopen (
    const char* via,
    const char* modus);
/* <gradus titulus="freopen" genus="canalis" pro="lectiones_fopen, filum_lector_aperire, filum_scriptor_aperire"/> */
FILE*
freopen (
    const char* via,
    const char* modus,
          FILE* fluxus);
void
setbuf (
    FILE* fluxus,
    char* buffer);
int
setvbuf (
      FILE* fluxus,
      char* buffer,
       int  modus,
    size_t  n);
int
fprintf (
          FILE* fluxus,
    const char* forma, ...);
int
fscanf (
          FILE* fluxus,
    const char* forma, ...);
int
printf (
    const char* forma, ...);
int
scanf (
    const char* forma, ...);
int
sprintf (
          char* s,
    const char* forma, ...);
int
sscanf (
    const char* s,
    const char* forma, ...);
int
vfprintf (
          FILE* fluxus,
    const char* forma,
       va_list  arg);
int
vprintf (
    const char* forma,
       va_list  arg);
int
vsprintf (
          char* s,
    const char* forma,
       va_list  arg);
int
fgetc (
    FILE* fluxus);
char*
fgets (
    char* s,
     int  n,
    FILE* fluxus);
int
fputc (
     int  c,
    FILE* fluxus);
int
fputs (
    const char* s,
          FILE* fluxus);
int
getc (
    FILE* fluxus);
int
getchar (void);
char*
gets (
    char* s);
int
putc (
     int  c,
    FILE* fluxus);
int
putchar (
    int c);
int
puts (
    const char* s);
int
ungetc (
     int  c,
    FILE* fluxus);
size_t
fread (
      void* datum,
    size_t  magnitudo_elementi,
    size_t  n,
      FILE* fluxus);
size_t
fwrite (
    const void* datum,
        size_t  magnitudo_elementi,
        size_t  n,
          FILE* fluxus);
int
fgetpos (
      FILE* fluxus,
    fpos_t* positio);
int
fseek (
    FILE* fluxus,
    long  offset,
     int  unde);
int
fsetpos (
            FILE* fluxus,
    const fpos_t* positio);
long
ftell (
    FILE* fluxus);
void
rewind (
    FILE* fluxus);
void
clearerr (
    FILE* fluxus);
int
feof (
    FILE* fluxus);
int
ferror (
    FILE* fluxus);
void
perror (
    const char* s);


/* ==================================================
 * <sectio caput="stdlib.h"/>
 * stdlib.h - PARS HOSPITIS: typi et macra
 * ================================================== */

typedef struct { int quot; int rem; }   div_t;
typedef struct { long quot; long rem; } ldiv_t;

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define RAND_MAX     2147483647
#define MB_CUR_MAX   1

/* <sectio caput="stdlib.h"/> pars communis: functiones; math.h */

double
atof (
    const char* s);
int
atoi (
    const char* s);
long
atol (
    const char* s);
double
strtod (
    const char*  s,
          char** finis);
long
strtol (
    const char*  s,
          char** finis,
           int   basis);
unsigned long
strtoul (
    const char*  s,
          char** finis,
           int   basis);
int
rand (void);
void
srand (
    unsigned int semen);
void*
calloc (
    size_t n,
    size_t magnitudo_elementi);
void
free (
    void* monstrator);
void*
malloc (
    size_t magnitudo_petita);
void*
realloc (
      void* monstrator,
    size_t  magnitudo_petita);
void
abort (void);
int
atexit (
    void (*functio)(void));
void
exit (
    int conditio);
char*
getenv (
    const char* titulus);
int
system (
    const char* imperium);
void*
bsearch (
    const void* clavis,
    const void* basis,
    size_t n,
    size_t magnitudo_elementi,
    int (*comparator)(const void*, const void*));
void
qsort (
    void* basis,
    size_t n,
    size_t magnitudo_elementi,
    int (*comparator)(const void*, const void*));
int
abs (
    int valor);
div_t
div (
    int numerator,
    int denominator);
long
labs (
    long valor);
ldiv_t
ldiv (
    long numerator,
    long denominator);
int
mblen (
    const char* s,
        size_t  n);
int
mbtowc (
       wchar_t* pwc,
    const char* s,
        size_t  n);
int
wctomb (
       char* s,
    wchar_t  wc);
size_t
mbstowcs (
       wchar_t* pwcs,
    const char* s,
        size_t  n);
size_t
wcstombs (
             char* s,
    const wchar_t* pwcs,
           size_t  n);


/* ==================================================
 * math.h
 * ================================================== */

/* infinitum positivum: productum superfluens (littera extra ambitum,
 * ut 1e999, in C89 vetita est). Olim 1e308 - finitum, unde
 * aequalitas cum fructu strtod superfluentis cadebat. */
#define HUGE_VAL (1e300 * 1e300)

double
acos (
    double x);
double
asin (
    double x);
double
atan (
    double x);
double
atan2 (
    double y,
    double x);
double
cos (
    double x);
double
sin (
    double x);
double
tan (
    double x);
double
cosh (
    double x);
double
sinh (
    double x);
double
tanh (
    double x);
double
exp (
    double x);
double
frexp (
    double  valor,
       int* exponens);
double
ldexp (
    double x,
       int exponens);
double
log (
    double x);
double
log10 (
    double x);
double
modf (
    double  valor,
    double* pars_integra);
double
pow (
    double x,
    double y);
double
sqrt (
    double x);
double
ceil (
    double x);
double
fabs (
    double x);
double
floor (
    double x);
double
fmod (
    double x,
    double y);


/* ==================================================
 * <sectio caput="time.h"/>
 * time.h - PARS HOSPITIS: typi et CLOCKS_PER_SEC
 * ================================================== */

typedef unsigned long clock_t;
typedef long time_t;

#define CLOCKS_PER_SEC 1000000L

/* <sectio caput="time.h"/> pars communis: struct tm, functiones */
struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
};

clock_t
clock (void);
double
difftime (
    time_t finis,
    time_t initium);
time_t
mktime (
    struct tm* tempus);
time_t
time (
    time_t* sedes);
char*
asctime (
    const struct tm* tempus);
char*
ctime (
    const time_t* tempus);
struct tm*
gmtime (
    const time_t* tempus);
struct tm*
localtime (
    const time_t* tempus);
size_t
strftime (
    char* s,
    size_t maximum,
    const char* forma,
    const struct tm* tempus);


/* ==================================================
 * <sectio caput="setjmp.h"/>
 * setjmp.h - PARS HOSPITIS: magnitudo jmp_buf
 * ================================================== */

typedef int jmp_buf[48];

/* <sectio caput="setjmp.h"/> pars communis: functiones */

int
setjmp (
    jmp_buf ambitus);
void
longjmp (
    jmp_buf ambitus,
        int valor);


/* ==================================================
 * <sectio caput="signal.h"/>
 * signal.h - PARS HOSPITIS: typi et numeri signorum
 * ================================================== */

typedef int sig_atomic_t;
typedef void (*_systema_tractator_signi)(int);

#define SIG_DFL ((_systema_tractator_signi)0)
#define SIG_IGN ((_systema_tractator_signi)1)
#define SIG_ERR ((_systema_tractator_signi)-1)
#define SIGABRT 6
#define SIGFPE  8
#define SIGILL  4
#define SIGINT  2
#define SIGSEGV 11
#define SIGTERM 15

/* <sectio caput="signal.h"/> pars communis: functiones */

_systema_tractator_signi
signal (
                         int signum,
    _systema_tractator_signi tractator);
int
raise (
    int signum);


/* ==================================================
 * <sectio caput="locale.h"/>
 * locale.h - PARS HOSPITIS: categoriae
 * ================================================== */

#define LC_ALL      0
#define LC_COLLATE  1
#define LC_CTYPE    2
#define LC_MONETARY 3
#define LC_NUMERIC  4
#define LC_TIME     5

/* <sectio caput="locale.h"/> pars communis: struct lconv,
 * functiones; assert.h */
struct lconv {
    char* decimal_point;
    char* thousands_sep;
    char* grouping;
    char* int_curr_symbol;
    char* currency_symbol;
    char* mon_decimal_point;
    char* mon_thousands_sep;
    char* mon_grouping;
    char* positive_sign;
    char* negative_sign;
    char  int_frac_digits;
    char  frac_digits;
    char  p_cs_precedes;
    char  p_sep_by_space;
    char  n_cs_precedes;
    char  n_sep_by_space;
    char  p_sign_posn;
    char  n_sign_posn;
};

char*
setlocale (
           int  categoria,
    const char* locale);
struct lconv*
localeconv (void);


/* ==================================================
 * assert.h (macro - machinula specialiter; hic pro completudine)
 * ================================================== */

void
_systema_assertio_fracta (
    const char* expressio,
    const char* via,
           int  linea);

/* assert ut macrum (T16a): antea solum auxilium declaratum, et
 * 'assert(x)' vocatio implicita erat */
#define assert(expressio) \
    ((expressio) ? (void)0 \
        : _systema_assertio_fracta(#expressio, __FILE__, __LINE__))
