/* libc_altera.c - aedificata libc altera (M5b II.6): sscanf,
 * clock_gettime, strncat, strpbrk, log, log10, atan2, calloc, ungetc,
 * tmpfile, fsync. Quaeque functio 0 reddit si omnia tenent, alioquin
 * numerum gradus qui cecidit. Declarationes et valores (Darwin) hic
 * manu, ut lexicon eas habet - fixurae demissionis capita systematis
 * non includunt. via_areae a probatione ante cursum impletur.
 *
 * Aureum: libc_altera.medulla (probatio_officina_demissio pingit,
 * probatio_officina_machinula currit). */

#define HOROLOGIUM_VERUM     0
#define SCRIBERE_SOLUM 0x0001
/* valores per hospitem: Darwin, aut Linux x86-64 sub HOSPES_LINUX
 * (probatio demissionis ante fontem definit; aureum alterum
 * libc_altera.linux.medulla) */
#ifdef HOSPES_LINUX
#define HOROLOGIUM_MONOTONUM 1
#define CREARE         0x0040
#define TRUNCARE       0x0200
#else
#define HOROLOGIUM_MONOTONUM 6
#define CREARE         0x0200
#define TRUNCARE       0x0400
#endif
#define ERROR_FOSSA    9
#define ERROR_INVALIDUM 22
#define CUSTOS         0x5a5a5a5a

struct tempus_spec { long tv_sec; long tv_nsec; };
struct plagula_c;

extern int errno;

int    sscanf(const char* fons, const char* forma, ...);
int    clock_gettime(int horologium, struct tempus_spec* tempus);
char*  strncat(char* meta, const char* fons, unsigned long mensura);
char*  strpbrk(const char* textus, const char* signa);
double log(double x);
double log10(double x);
double atan2(double y, double x);
void*  calloc(unsigned long numerus, unsigned long mensura);
void*  malloc(unsigned long mensura);
void   free(void* sedes);
struct plagula_c* tmpfile(void);
int    ungetc(int signum, struct plagula_c* plagula);
int    fgetc(struct plagula_c* plagula);
int    fputc(int signum, struct plagula_c* plagula);
int    fseek(struct plagula_c* plagula, long offset, int unde);
int    fclose(struct plagula_c* plagula);
int    open(const char* via, int vexilla, ...);
int    close(int fossa);
int    fsync(int fossa);

char via_areae[512];

/* %d %i %u %x: valores, et custodes utrimque integri (scriptura
 * latior quam IV octeti custodem posteriorem deleret) */
int
scansio_integrorum (void)
{
    struct { int ante; int v; int post; } d;
    struct { int ante; unsigned v; int post; } u;
    int sedecim, octo, decem;
    unsigned sedecimale;

    d.ante = CUSTOS; d.v = 0; d.post = CUSTOS;
    u.ante = CUSTOS; u.v = 0; u.post = CUSTOS;
    if (sscanf("-42", "%d", &d.v) != 1)             return 1;
    if (d.v != -42)                                 return 2;
    if (d.ante != CUSTOS || d.post != CUSTOS)       return 3;
    if (sscanf("4000000000", "%u", &u.v) != 1)      return 4;
    if (u.v != 4000000000u)                         return 5;
    if (u.ante != CUSTOS || u.post != CUSTOS)       return 6;
    if (sscanf("0x1f 017 19", "%i %i %i", &sedecim, &octo, &decem) != 3)
    {
        return 7;
    }
    if (sedecim != 31 || octo != 15 || decem != 19) return 8;
    if (sscanf("fF", "%x", &sedecimale) != 1)       return 9;
    if (sedecimale != 255)                          return 10;
    if (sscanf("+7", "%d", &d.v) != 1 || d.v != 7)  return 11;
    return 0;
}

/* %ld %lu %lld %llu: VIII octeti quisque */
int
scansio_longorum (void)
{
    long          a = 0;
    unsigned long b = 0;
    long          c = 0;
    unsigned long d = 0;

    if (sscanf("-5000000000 18446744073709551615",
            "%ld %lu", &a, &b) != 2)
    {
        return 1;
    }
    if (a != -5000000000L)                          return 2;
    if (b != 18446744073709551615UL)                return 3;
    if (sscanf("-9000000000000000000 9000000000000000001",
            "%lld %llu", &c, &d) != 2)
    {
        return 4;
    }
    if (c != -9000000000000000000L)                 return 5;
    if (d != 9000000000000000001UL)                 return 6;
    return 0;
}

/* %f IV octeti (custos post), %lf VIII */
int
scansio_fluitantium (void)
{
    struct { float v; int post; } f;
    double g = 0.0;
    double h = 0.0;

    f.v = 0.0f; f.post = CUSTOS;
    if (sscanf("1.5", "%f", &f.v) != 1)             return 1;
    if (f.v != 1.5f)                                return 2;
    if (f.post != CUSTOS)                           return 3;
    if (sscanf("-2.25e2 .5", "%lf %lf", &g, &h) != 2) return 4;
    if (g != -225.0 || h != 0.5)                    return 5;
    return 0;
}

/* %c (spatia NON transilit, nullum finem scribit), %Nc, %Ns */
int
scansio_signorum (void)
{
    char a = 0;
    char b = 0;
    char tria[4];
    char verbum[8];

    tria[3] = '#';
    if (sscanf("x y", "%c%c", &a, &b) != 2)         return 1;
    if (a != 'x' || b != ' ')                       return 2;
    if (sscanf("abcdef", "%3c", tria) != 1)         return 3;
    if (tria[0] != 'a' || tria[2] != 'c')           return 4;
    if (tria[3] != '#')                             return 5;
    verbum[5] = '#';
    if (sscanf("  longumverbum", "%4s", verbum) != 1) return 6;
    if (verbum[0] != 'l' || verbum[3] != 'g')       return 7;
    if (verbum[4] != '\0' || verbum[5] != '#')      return 8;
    if (sscanf("duo tres", "%7s", verbum) != 1)     return 9;
    if (verbum[2] != 'o' || verbum[3] != '\0')      return 10;
    return 0;
}

/* formae mixtae ex arbore sumptae */
int
scansio_mixta (void)
{
    int    n = 0;
    double w[4];
    int    t[6];
    long   l[3];
    char   s = 0;
    char   titulus[32];

    if (sscanf("nodus 7 1.5 2.5 3.5 4.5", "nodus %d %lf %lf %lf %lf",
            &n, &w[0], &w[1], &w[2], &w[3]) != 5)
    {
        return 1;
    }
    if (n != 7 || w[0] != 1.5 || w[3] != 4.5)       return 2;
    if (sscanf("12:30-14:45@3-9", "%d:%d-%d:%d@%d-%d",
            &t[0], &t[1], &t[2], &t[3], &t[4], &t[5]) != 6)
    {
        return 3;
    }
    if (t[0] != 12 || t[3] != 45 || t[5] != 9)      return 4;
    if (sscanf("3\t40\t500\tx\tverbum", "%ld\t%ld\t%ld\t%c\t%31s",
            &l[0], &l[1], &l[2], &s, titulus) != 5)
    {
        return 5;
    }
    if (l[0] != 3 || l[2] != 500 || s != 'x')       return 6;
    if (titulus[0] != 'v' || titulus[6] != '\0')    return 7;
    if (sscanf("50% 3", "%d%% %d", &t[0], &t[1]) != 2) return 8;
    if (t[0] != 50 || t[1] != 3)                    return 9;
    return 0;
}

/* fons brevis: numerus assignationum hactenus; vacuus: -1 */
int
scansio_brevis (void)
{
    int a = 0;
    int b = CUSTOS;

    if (sscanf("7 x", "%d %d", &a, &b) != 1)        return 1;
    if (a != 7 || b != CUSTOS)                      return 2;
    if (sscanf("", "%d", &a) != -1)                 return 3;
    if (sscanf("   ", "%d", &a) != -1)              return 4;
    if (sscanf("abc", "%d", &a) != 0)               return 5;
    if (sscanf("7/8", "%d-%d", &a, &b) != 1)        return 6;
    if (b != CUSTOS)                                return 7;
    if (sscanf("-", "%d", &a) != 0)                 return 8;
    return 0;
}

/* %*d nihil assignat nec numerat; latitudo numeros secat */
int
scansio_omissa (void)
{
    int      a = 0;
    int      b = 0;
    unsigned x = 0;

    if (sscanf("5 6", "%*d %d", &a) != 1)           return 1;
    if (a != 6)                                     return 2;
    if (sscanf("1234", "%2d%2d", &a, &b) != 2)      return 3;
    if (a != 12 || b != 34)                         return 4;
    if (sscanf("ff00", "%2x", &x) != 1)             return 5;
    if (x != 255)                                   return 6;
    return 0;
}

/* conversiones non sustentae et pericula: halitus nominati */
int conversio_numeri (void)
{
    int a; int k;
    return sscanf("5", "%d%n", &a, &k);
}
int conversio_classis (void)
{
    char s[8];
    return sscanf("abc", "%7[a-z]", s);
}
int conversio_brevis (void)
{
    short s;
    return sscanf("5", "%hd", &s);
}
int verbum_sine_latitudine (void)
{
    char s[8];
    return sscanf("abc", "%s", s);
}
int argumenta_desunt (void)
{
    int a;
    return sscanf("5 6", "%d %d", &a);
}
int scansio_in_nihilum (void)
{
    return sscanf("5", "%d", (int*)8);
}

/* clock_gettime: monotonum non decrescit; verum epocham credibilem
 * dat; horologium ignotum -1 et EINVAL */
int
horologia (void)
{
    struct tempus_spec a;
    struct tempus_spec b;

    if (clock_gettime(HOROLOGIUM_MONOTONUM, &a) != 0) return 1;
    if (clock_gettime(HOROLOGIUM_MONOTONUM, &b) != 0) return 2;
    if (b.tv_sec < a.tv_sec)                        return 3;
    if (b.tv_sec == a.tv_sec && b.tv_nsec < a.tv_nsec) return 4;
    if (a.tv_nsec < 0 || a.tv_nsec > 999999999L)    return 5;
    if (clock_gettime(HOROLOGIUM_VERUM, &a) != 0)   return 6;
    if (a.tv_sec < 1700000000L || a.tv_sec > 4000000000L) return 7;
    errno = 0;
    if (clock_gettime(99, &a) != -1)                return 8;
    if (errno != ERROR_INVALIDUM)                   return 9;
    return 0;
}

int
catenae (void)
{
    char sedes[16];
    char* p;

    sedes[0] = 'a'; sedes[1] = 'b'; sedes[2] = '\0'; sedes[5] = '#';
    if (strncat(sedes, "cdef", 2) != sedes)         return 1;
    if (sedes[2] != 'c' || sedes[3] != 'd')         return 2;
    if (sedes[4] != '\0' || sedes[5] != '#')        return 3;
    strncat(sedes, "xy", 9);
    if (sedes[5] != 'y' || sedes[6] != '\0')        return 4;
    p = strpbrk("salve, munde", " ,");
    if (p == 0 || *p != ',')                        return 5;
    if (strpbrk("salve", "xyz") != 0)               return 6;
    return 0;
}

static int
prope (
    double a,
    double b)
{
    double d = a - b;

    return d < 1e-12 && d > -1e-12;
}

int
mathematica (void)
{
    if (log(1.0) != 0.0)                            return 1;
    if (!prope(log(2.718281828459045), 1.0))        return 2;
    if (!prope(log10(1000.0), 3.0))                 return 3;
    if (!prope(atan2(1.0, 1.0) * 4.0, 3.141592653589793)) return 4;
    if (!prope(atan2(0.0, -1.0), 3.141592653589793)) return 5;
    if (!prope(atan2(-1.0, 0.0) * 2.0, -3.141592653589793)) return 6;
    return 0;
}

/* calloc: memoria nulla; productum superfluens -> 0 */
int
memoria_nulla (void)
{
    char* sordes = (char*)malloc(128);
    long* p;
    int   k;

    /* bloccus sordidus liberatus: calloc eum purgatum reddat */
    if (sordes == 0)                                return 4;
    for (k = 0; k < 128; k++)
    {
        sordes[k] = (char)0x5a;
    }
    free(sordes);
    p = (long*)calloc(16, 8);
    if (p == 0)                                     return 1;
    for (k = 0; k < 16; k++)
    {
        if (p[k] != 0)                              return 2;
    }
    p[15] = 7;
    free(p);
    if (calloc(0x100000000UL, 0x100000000UL) != 0)  return 3;
    /* productum quod in II octetos revolvitur */
    if (calloc(0x8000000000000001UL, 2) != 0)       return 5;
    return 0;
}

/* tmpfile et ungetc: signum repositum primum relegitur */
int
plagula_temporaria (void)
{
    struct plagula_c* pl = tmpfile();

    if (pl == 0)                                    return 1;
    if (fputc('a', pl) != 'a')                      return 2;
    if (fputc('b', pl) != 'b')                      return 3;
    if (fseek(pl, 0L, 0) != 0)                      return 4;
    if (fgetc(pl) != 'a')                           return 5;
    if (ungetc('z', pl) != 'z')                     return 6;
    if (fgetc(pl) != 'z')                           return 7;
    if (fgetc(pl) != 'b')                           return 8;
    if (ungetc(-1, pl) != -1)                       return 9;
    if (fclose(pl) != 0)                            return 10;
    return 0;
}

/* fsync: plagula in area 0; fossa insana -1 et EBADF */
int
firmatio (void)
{
    char via[600];
    int  k = 0;
    int  fossa;

    while (via_areae[k] != '\0')
    {
        via[k] = via_areae[k];
        k++;
    }
    via[k++] = '/'; via[k++] = 'f'; via[k++] = '\0';
    fossa = open(via, SCRIBERE_SOLUM | CREARE | TRUNCARE, 0644);
    if (fossa < 0)                                  return 1;
    if (fsync(fossa) != 0)                          return 2;
    if (close(fossa) != 0)                          return 3;
    errno = 0;
    if (fsync(-1) != -1)                            return 4;
    if (errno != ERROR_FOSSA)                       return 5;
    return 0;
}

/* singula pro recusationibus sessionis */
int horologium_legit (void)
{
    struct tempus_spec t;
    return clock_gettime(HOROLOGIUM_MONOTONUM, &t);
}
int firmat (void)        { return fsync(-1); }
int temporariam_aperit (void) { return tmpfile() != 0; }
