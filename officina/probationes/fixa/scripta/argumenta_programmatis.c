/* argumenta_programmatis.c - scriptum paris (officina M6 III.1): argc
 * et argv. Optiones legit ut instrumentum domus, argumenta in loco
 * mutat et ordinat. argv[0] non imprimitur (nativa via exe est,
 * interpretata via plagulae). */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int
per_textum (const void* a, const void* b)
{
    return strcmp(*(char* const*)a, *(char* const*)b);
}

int
main (int argc, char** argv)
{
    int vices = 1;
    int i;
    int k;

    printf("argc %d, argv[0] %s, finis %s\n", argc,
        argv[0][0] != '\0' ? "adest" : "deest",
        argv[argc] == NULL ? "NULL" : "malus");
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            i++;
            vices = atoi(argv[i]);
        }
    }
    for (k = 0; k < vices; k++) {
        for (i = 1; i < argc; i++) {
            argv[i][0] = (char)toupper((unsigned char)argv[i][0]);
            printf("%d:%s ", i, argv[i]);
        }
        printf("\n");
    }
    qsort(argv + 1, (size_t)(argc - 1), sizeof(char*), per_textum);
    for (i = 1; i < argc; i++) {
        printf("%s\n", argv[i]);
    }
    return argc;
}
