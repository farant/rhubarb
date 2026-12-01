/* inscriptiones.c - constantes inscriptionis in initiatoribus
 * staticis (M5b II.1): forma offsetof et acies plus integer. Valores
 * in probatio_officina_machinula.c = quos clang dat. */

#define LOCUS(T, m) ((unsigned long)&(((T*)0)->m))

typedef struct { float a; float b; float c; } Tres;
typedef struct { char signum; struct { short s; int acies[4]; } intus; }
    Nidus;
typedef struct { const char* titulus; unsigned long locus; float imum; }
    Campus;
typedef struct { int genus; const unsigned char* datum; int mensura; }
    Segmentum;

static const unsigned long locus_solus = LOCUS(Tres, c);
static const Campus campi[] = {
    { "a", LOCUS(Tres, a), 1.0f },
    { "b", LOCUS(Tres, b), 2.0f },
    { "c", LOCUS(Tres, c), 3.0f }
};
static const unsigned long locus_nidi = LOCUS(Nidus, intus.acies[2]);

static const unsigned char octeti[] = { 10, 11, 12, 13, 14, 15, 16, 17 };
static const Segmentum segmenta[] = {
    { 1, octeti, 2 },
    { 2, octeti + 3, 2 },
    { 3, 5 + octeti, 1 },
    { 4, octeti + 7 - 1, 1 }
};
static const unsigned char* const ad_quintum = octeti + 5;

/* 8 */
long
loci_solius (void)
{
    return (long)locus_solus;
}

/* 0 + 4 + 8 = 12 */
long
campi_summa (void)
{
    return (long)(campi[0].locus + campi[1].locus + campi[2].locus);
}

/* imum post locum integrum manet: 3 */
long
campi_imum (void)
{
    return (long)campi[2].imum;
}

/* 16 */
long
loci_nidi (void)
{
    return (long)locus_nidi;
}

/* in functione (iam recte): 8 */
long
loci_in_functione (void)
{
    return (long)LOCUS(Tres, c);
}

/* 10 + 13 + 15 + 16 = 54 */
long
segmentorum_summa (void)
{
    return (long)(segmenta[0].datum[0] + segmenta[1].datum[0]
        + segmenta[2].datum[0] + segmenta[3].datum[0]);
}

/* secundum elementum segmenti II: 14 */
long
segmenti_secundum (void)
{
    return (long)segmenta[1].datum[1];
}

/* 15 */
long
ad_quintum_legere (void)
{
    return (long)*ad_quintum;
}

/* inscriptio statici LOCALIS in initiatore statici localis: 22 */
long
statici_localis (void)
{
    static const unsigned char parvi[] = { 21, 22, 23 };
    static const Segmentum unum[] = {
        { 1, parvi, 3 },
        { 2, parvi + 1, 2 }
    };

    return (long)unum[1].datum[0];
}
