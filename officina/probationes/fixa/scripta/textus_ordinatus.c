/* textus_ordinatus.c - scriptum paris (officina M6 II.8): textus
 * tractatus per bibliothecam C solam - lineas scindere, numeros
 * legere (strtod, strtol), ordinare (qsort), formare (sprintf).
 * Effusio nativa et interpretata OCTETIM eadem esse debet. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ITEMS_MAXIMA 16

struct res {
    char    titulus[16];
    double  pondus;
    long    numerus;
};

static const char FONS[] =
    "ferrum 7.874 26\n"
    "aurum 19.32 79\n"
    "plumbum 11.34 82\n"
    "cuprum 8.96 29\n"
    "argentum 10.49 47\n"
    "stannum 7.31 50\n"
    "zincum 7.14 30\n"
    "aurum 19.32 79\n";

static int
per_pondus (const void* a, const void* b)
{
    const struct res* x = (const struct res*)a;
    const struct res* y = (const struct res*)b;

    if (x->pondus < y->pondus) { return -1; }
    if (x->pondus > y->pondus) { return 1; }
    return strcmp(x->titulus, y->titulus);
}

static int
per_titulum_retro (const void* a, const void* b)
{
    const struct res* x = (const struct res*)a;
    const struct res* y = (const struct res*)b;
    int               ordo = strcmp(y->titulus, x->titulus);

    if (ordo != 0) { return ordo; }
    return (int)(x->numerus - y->numerus);
}

int
main (void)
{
    struct res   res[ITEMS_MAXIMA];
    const char*  cursor = FONS;
    char         linea[64];
    char         forma[96];
    double       summa = 0.0;
    int          numerus = 0;
    int          k;

    while (*cursor != '\0' && numerus < ITEMS_MAXIMA)
    {
        const char* finis = strchr(cursor, '\n');
        size_t      longitudo;
        char*       spatium;
        char*       post;

        if (finis == NULL)
        {
            break;
        }
        longitudo = (size_t)(finis - cursor);
        if (longitudo >= sizeof(linea))
        {
            longitudo = sizeof(linea) - 1;
        }
        memcpy(linea, cursor, longitudo);
        linea[longitudo] = '\0';
        cursor = finis + 1;

        spatium = strchr(linea, ' ');
        if (spatium == NULL)
        {
            continue;
        }
        *spatium = '\0';
        strncpy(res[numerus].titulus, linea,
            sizeof(res[numerus].titulus) - 1);
        res[numerus].titulus[sizeof(res[numerus].titulus) - 1] = '\0';
        res[numerus].pondus  = strtod(spatium + 1, &post);
        res[numerus].numerus = strtol(post, (char**)0, 10);
        summa += res[numerus].pondus;
        numerus++;
    }
    printf("lectae: %d, summa ponderum %.4f, media %.6f\n", numerus,
        summa, summa / (double)numerus);

    qsort(res, (size_t)numerus, sizeof(res[0]), per_pondus);
    printf("-- per pondus\n");
    for (k = 0; k < numerus; k++)
    {
        int scripta = sprintf(forma, "%-10s|%8.3f|%5ld|%e|%g",
            res[k].titulus, res[k].pondus, res[k].numerus,
            res[k].pondus * 1000.0, res[k].pondus / 3.0);

        printf("%2d %s (%d)\n", k, forma, scripta);
    }

    qsort(res, (size_t)numerus, sizeof(res[0]), per_titulum_retro);
    printf("-- per titulum retro\n");
    for (k = 0; k < numerus; k++)
    {
        char   maiuscula[16];
        size_t i;

        for (i = 0; res[k].titulus[i] != '\0'; i++)
        {
            maiuscula[i] = (char)toupper((unsigned char)res[k].titulus[i]);
        }
        maiuscula[i] = '\0';
        printf("%s %c%c %d %05ld %+.2f %x\n", maiuscula,
            res[k].titulus[0], res[k].titulus[strlen(res[k].titulus) - 1],
            strstr(res[k].titulus, "um") != NULL, res[k].numerus,
            -res[k].pondus, (unsigned int)res[k].numerus * 255u);
    }
    printf("memcmp: %d, strncmp: %d\n",
        memcmp(res[0].titulus, res[1].titulus, 3) != 0,
        strncmp("aurum", "aurora", 3));
    return 0;
}
