/* magnitudines.c - 'sizeof' operandi localis in locis quos analysis
 * fluxus visitat (M5b I.6): conditio, initiator, ternarius, ansa.
 * Olim 'magnitudo inaestimabilis' (typus operandi in typo erroris
 * versus). Functio quaeque valorem reddit quem clang pro eadem
 * plagula dat (probatio machinulae eos figit). */

struct Par { int a; char b[12]; double c; };

static const struct { const char* n; int v; } TABULA[] = {
    { "a", 1 }, { "b", 2 }, { "c", 3 }
};

static unsigned long
mensura_lit (
    const char* t)
{
    unsigned long n = 0;

    while (t[n] != 0)
    {
        n++;
    }
    return n;
}

/* conditio cum || (n = 0: 16) */
long
in_condicione_vel (
    int n)
{
    char b[16];

    if (n < 0 || n >= (int)sizeof(b))
    {
        return -1;
    }
    return (long)sizeof(b);
}

/* conditio cum vocatione sinistra: 24 */
long
in_condicione_vocationis (void)
{
    char b[24];

    if (mensura_lit("abc") >= sizeof(b))
    {
        return -1;
    }
    return (long)sizeof(b);
}

/* initiator declarationis: 40 */
long
in_initiatore (void)
{
    char b[40];
     int k = (int)sizeof(b);

    return k;
}

/* initiator ternarius: 256 */
long
in_ternario (void)
{
             char  m[256];
    unsigned long  n = 7;
             char* p = n <= sizeof(m) ? m : 0;

    return p != 0 ? (long)sizeof(m) : -1;
}

/* longitudo tabulae staticae in ansa: (1 + 2 + 3) * 100 + 3 = 603 */
long
tabulae_longitudo (void)
{
     int i;
    long s = 0;

    for (i = 0; i < (int)(sizeof(TABULA) / sizeof(TABULA[0])); i++)
    {
        s += TABULA[i].v;
    }
    return s * 100 + (long)(sizeof(TABULA) / sizeof(TABULA[0]));
}

/* litterae chordae: 6 */
long
litterae (void)
{
    if (mensura_lit("x") >= sizeof("salve"))
    {
        return -1;
    }
    return (long)sizeof("salve");
}

/* structura et membrum: 24 * 100 + 12 = 2412 */
long
structurae (void)
{
    struct Par p;
    unsigned long n = 3;

    if (n > sizeof(p))
    {
        return -1;
    }
    return (long)sizeof(p) * 100 + (long)sizeof(p.b);
}

/* per monstratorem: 24 + 12 = 36 */
long
per_monstratorem (void)
{
    struct Par q;
    struct Par* p    = &q;
    unsigned long n  = 3;

    if (n <= sizeof(p->b))
    {
        return (long)sizeof(*p) + (long)sizeof(p->b);
    }
    return -1;
}

/* acies statica localis ex litteris: 8 */
long
static_localis (void)
{
    static const char cauda[]  = "/paginae";
                  int c        = (int)(sizeof(cauda) - 1);

    return c;
}

/* conditio ansae 'while': 10 */
long
in_dum (void)
{
             char b[10];
    unsigned long i = 0;

    while (i < sizeof(b))
    {
        i++;
    }
    return (long)i;
}

/* elementa aciei in ansa 'for': 5 */
long
in_per (void)
{
     int v[5];
     int i;
    long s = 0;

    for (i = 0; i < (int)(sizeof(v) / sizeof(v[0])); i++)
    {
        s++;
    }
    return s;
}

/* ---- typus INTRA functionem declaratus (M5b I.6b): nomen typi
 * post analysim scopo clauso non solvebatur ---- */

/* typedef structurae localis: 12 */
long
typi_localis (void)
{
    typedef struct { int x; int i; int l; } Gradus;

    return (long)sizeof(Gradus);
}

/* idem in initiatore, cum variabili eiusdem typi: 12 + 1 = 13 */
long
typi_localis_initiator (void)
{
    typedef struct { int x; int i; int l; } Gradus;
    unsigned long n = sizeof(Gradus);
           Gradus g;

    g.x = 1;
    return (long)n + g.x;
}

/* typedef scalaris localis: 4 */
long
typi_scalaris_localis (void)
{
    typedef int Numerus;

    return (long)sizeof(Numerus);
}

/* signum structurae locale: 8 */
long
signi_localis (void)
{
    struct Loc { int a; char c; };

    return (long)sizeof(struct Loc);
}

/* typedef aciei localis: 12 */
long
aciei_localis (void)
{
    typedef char Buf[12];

    return (long)sizeof(Buf);
}

/* usus in blocco interiore: 16 */
long
in_blocco_interiore (void)
{
    typedef struct { double d; int x; } Gradus;

    {
        long s = (long)sizeof(Gradus);

        return s;
    }
}
