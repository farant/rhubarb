/* constantes.c - constans fluitans quae in alium typum convertitur
 * (M6 2b.6): in integrum per conversionem scriptam aut tacitam, et
 * float in double cum rotundatione sua. Olim conversio constantis
 * OMISSA est: (int)8.0f nihil dabat. Functio quaeque valorem reddit
 * quem clang pro eadem plagula dat. */

#define PARS 8.0f

static double latus_f      = 0.1f;
static double latus_scr    = (float)0.1;
static double latus_neg    = -0.1f;
static double truncatum    = (int)8.9;
static double divisum      = 1 / 2;
static double plenum       = 0.1;
static float  angustum     = 0.1;

/* conversio scripta */
int scripta_f (void) { return (int)8.0f; }
int scripta_d (void) { return (int)8.9; }
int scripta_negativa (void) { return 10 + (int)-2.5f; }
int scripta_signo_carens (void) { return (int)(540u / (unsigned)PARS); }
int scripta_brevis (void) { return (unsigned char)65.2; }
int scripta_duplex (void) { return (int)(float)8.9; }

/* conversio tacita: initiator, assignatio, argumentum, fructus */
int tacita_initiator (void) { int a = 8.9; return a; }

int
tacita_assignatio (void)
{
    int a;

    a = 5.5f;
    return a;
}

static int idem (int x) { return x; }

int tacita_argumentum (void) { return idem(3.7); }
int tacita_fructus (void) { return 7.9f; }

int
tacita_composita (void)
{
    int a = 5;

    a += 1.5;
    return a;
}

/* float in double: valor rotundatus manet */
int
dilatata (void)
{
    float  f = 0.1f;
    double d = f;
    double e = 0.1f;

    return d == e && e == (double)0.1f && 0.1f != 0.1;
}

int
dilatata_statica (void)
{
    float  f = 0.1f;
    double d = f;

    return latus_f == d && latus_scr == d && latus_neg == -d
        && plenum != d && angustum == f;
}

int
integra_statica (void)
{
    return truncatum == 8.0 && divisum == 0.0;
}
