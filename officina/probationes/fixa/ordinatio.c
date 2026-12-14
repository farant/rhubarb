/* ordinatio.c - aedificatum qsort (M5b II.6b): aedificatum quod in
 * codicem interpretatum REVOCAT (comparator). Quaeque functio 0 reddit
 * si omnia tenent, alioquin numerum gradus qui cecidit. Declarationes
 * hic manu - fixurae demissionis capita systematis non includunt.
 *
 * Aureum: ordinatio.medulla (probatio_officina_demissio pingit,
 * probatio_officina_machinula currit). */

#define PARIA_NUMERUS 64

typedef int (*Comparator)(const void* a, const void* b);

struct par { int clavis; int index; };

void
qsort (
             void* basis,
    unsigned long  numerus,
    unsigned long  mensura,
       Comparator  comparator);
int
strcmp (
    const char* a,
    const char* b);
int
setjmp (
    long* sedes);
void
longjmp (
    long* sedes,
     int  valor);

/* a probatione legitur post paria_ordinat: ordo aequalium IDEM ac
 * qsort hospitis super eadem data */
struct par paria[PARIA_NUMERUS];

int  vocationes;
int  nihilum;
long sedes_saltus[48];

int
ignota_comparatio (
    const void* a,
    const void* b);

static int
integros_comparare (
    const void* a,
    const void* b)
{
    int x = *(const int*)a;
    int y = *(const int*)b;

    vocationes++;
    return (x > y) - (x < y);
}

static int
claves_comparare (
    const void* a,
    const void* b)
{
    return ((const struct par*)a)->clavis
        - ((const struct par*)b)->clavis;
}

int
integri_ascendentes (void)
{
    int v[9];
    int k;

    v[0] = 5; v[1] = -3; v[2] = 9; v[3] = 0; v[4]  = 5;
    v[5]                                           = 2147483647; v[6] =
                                                                     -2147483647; v[7] =
                                                                                      1; v[8] =
                                                                                             4;
    vocationes = 0;
    qsort(v, 9, sizeof(int), integros_comparare);
    for (k = 1; k < 9; k++)
    {
        if (v[k - 1] > v[k])                        return 1;
    }
    if (v[0] != -2147483647 || v[8] != 2147483647)  return 2;
    if (v[4] != 4 || v[5] != 5 || v[6] != 5)        return 3;
    if (vocationes < 8)                             return 4;
    return 0;
}

/* nulla aut una res: comparator numquam vocatur */
int
vacua_et_singula (void)
{
    int v[2];

    v[0] = 7; v[1] = 3;
    vocationes = 0;
    qsort(v, 0, sizeof(int), integros_comparare);
    qsort(v, 1, sizeof(int), integros_comparare);
    if (vocationes != 0)                            return 1;
    if (v[0] != 7 || v[1] != 3)                     return 2;
    return 0;
}

/* comparator AEDIFICATUM: strcmp directe traditum */
int
catenae_per_aedificatum (void)
{
          char  ordines[4][8];
           int  k;
    const char* fontes[4];

    fontes[0] = "pirum"; fontes[1] = "malum";
    fontes[2] = "uva";   fontes[3] = "ficus";
    for (k = 0; k < 4; k++)
    {
        int j = 0;

        while (fontes[k][j] != '\0')
        {
            ordines[k][j] = fontes[k][j];
            j++;
        }
        ordines[k][j] = '\0';
    }
    qsort(ordines, 4, 8, (Comparator)strcmp);
    if (ordines[0][0] != 'f' || ordines[1][0] != 'm') return 1;
    if (ordines[2][0] != 'p' || ordines[3][0] != 'u') return 2;
    if (ordines[3][2] != 'a' || ordines[3][3] != '\0') return 3;
    return 0;
}

/* qsort INTRA comparatorem: revocatio in revocatione */
static int
per_summam_ordinatam (
    const void* a,
    const void* b)
{
    int x[3];
    int y[3];
    int k;

    for (k = 0; k < 3; k++)
    {
        x[k] = ((const int*)a)[2 - k];
        y[k] = ((const int*)b)[2 - k];
    }
    qsort(x, 3, sizeof(int), integros_comparare);
    qsort(y, 3, sizeof(int), integros_comparare);
    /* minimum trium ordinat */
    return (x[0] > y[0]) - (x[0] < y[0]);
}

int
ordinatio_interior (void)
{
    int t[4][3];

    /* ordo per MINIMUM (4, 3, 2, 0) inversus est ordini per
     * elementum primum (4, 5, 7, 8): comparator interior, si post
     * ordinationem interiorem maneret, hic deprehenditur */
    t[0][0] = 4; t[0][1] = 9; t[0][2]  = 8;
    t[1][0]                            = 5; t[1][1] = 3; t[1][2]  = 6;
    t[2][0]                                                       =
        7; t[2][1] = 2; t[2][2] = 9;
    t[3][0] =
        8; t[3][1] = 9; t[3][2] = 0;
    qsort(t, 4, 3 * sizeof(int), per_summam_ordinatam);
    if (t[0][0] != 8 || t[1][0] != 7)               return 1;
    if (t[2][0] != 5 || t[3][0] != 4)               return 2;
    if (t[1][1] != 2 || t[1][2] != 9)               return 3;
    return 0;
}

/* multa: MM res pseudo-fortuitae */
int
multa_ordinata (void)
{
    static int v[2000];
      unsigned semen = 12345u;
           int k;

    for (k = 0; k < 2000; k++)
    {
        semen  = semen * 1103515245u + 12345u;
        v[k]   = (int)((semen >> 8) & 0xffff) - 30000;
    }
    qsort(v, 2000, sizeof(int), integros_comparare);
    for (k = 1; k < 2000; k++)
    {
        if (v[k - 1] > v[k])                        return 1;
    }
    return 0;
}

/* paria cum clavibus aequalibus: probatio ordinem cum hospite
 * confert (clavis = (k * 7) % 5, index = k) */
int
paria_ordinat (void)
{
    int k;

    for (k = 0; k < PARIA_NUMERUS; k++)
    {
        paria[k].clavis  = (k * 7) % 5;
        paria[k].index   = k;
    }
    qsort(paria, PARIA_NUMERUS, sizeof(struct par), claves_comparare);
    return 0;
}

/* comparator qui ruit: halitus nominatus, interpres superest */
static int
comparator_ruens (
    const void* a,
    const void* b)
{
    vocationes++;
    return *(const int*)a / nihilum + *(const int*)b;
}

/* numerat ANTE lectionem: vocatio ipsa videtur etsi lectio ruit */
static int
comparator_numerans (
    const void* a,
    const void* b)
{
    vocationes++;
    return *(const int*)a - *(const int*)b;
}

int
comparator_ruit (void)
{
    int v[4];

    v[0] = 4; v[1] = 3; v[2] = 2; v[3] = 1;
    vocationes = 0;
    qsort(v, 4, sizeof(int), comparator_ruens);
    return 77;
}

/* comparator absens: decipula nominata */
int
comparator_abest (void)
{
    int v[2];

    v[0] = 2; v[1] = 1;
    qsort(v, 2, sizeof(int), ignota_comparatio);
    return 77;
}

/* longjmp ex comparatore: halitus nominatus */
static int
comparator_saliens (
    const void* a,
    const void* b)
{
    (void)a; (void)b;
    longjmp(sedes_saltus, 5);
    return 0;
}

int
comparator_salit (void)
{
    int v[2];

    v[0] = 2; v[1] = 1;
    if (setjmp(sedes_saltus) != 0)                  return 78;
    qsort(v, 2, sizeof(int), comparator_saliens);
    return 77;
}

/* tabula non mappata: vitium memoriae ante comparationem ullam */
int
tabula_insana (void)
{
    vocationes = 0;
    qsort((void*)8, 4, sizeof(int), comparator_numerans);
    return 77;
}

/* numerus * mensura superfluens (in II octetos revolutum) */
int
mensura_superfluens (void)
{
    int v[2];

    v[0] = 2; v[1] = 1;
    qsort(v, 0x8000000000000001UL, 2, integros_comparare);
    return 77;
}

/* post halitum in comparatore machinula iterum currit */
int
post_ruinam (void)
{
    return integri_ascendentes();
}
