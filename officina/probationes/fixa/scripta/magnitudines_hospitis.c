/* magnitudines_hospitis.c - scriptum paris (officina M6 II.8):
 * magnitudines, literalia et dispositiones quae inter hospites
 * MUTANTUR ('long' VIII octetorum in macOS et Linux, IV in Windows).
 * Effusio per hospitem alia est; nativa et interpretata in eodem
 * hospite OCTETIM eadem esse debet. Omnia hic definita sunt (nulla
 * superfluxio signata, nullus saltus ultra latitudinem). */

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <limits.h>

struct par_longum   { char c; long l; };
struct par_mensura  { char c; size_t n; };
struct mixta        { long a; char b; void* p; int d; };
struct campi_longi  { long a[3]; short s; };

static unsigned long
bis (unsigned long valor)
{
    return valor * 2UL;
}

int
main (void)
{
    unsigned long  unum   = 1UL;
    unsigned long  altum;
    long           longum;
    int            gradus = 20;

    printf("sizeof: char %d short %d int %d long %d\n",
        (int)sizeof(char), (int)sizeof(short), (int)sizeof(int),
        (int)sizeof(long));
    printf("sizeof: void* %d size_t %d ptrdiff_t %d double %d\n",
        (int)sizeof(void*), (int)sizeof(size_t),
        (int)sizeof(ptrdiff_t), (int)sizeof(double));

    /* literale decimale quod in 'int' non capitur: typus per
     * hospitem (long VIII: long; long IV: unsigned long) */
    printf("sizeof(2147483648) = %d\n", (int)sizeof(2147483648));
    printf("sizeof(2147483647) = %d\n", (int)sizeof(2147483647));
    printf("sizeof(1L) = %d\n", (int)sizeof(1L));
    /* hexadecimale: unsigned int capit, numquam negativum */
    printf("0x80000000 > 0: %d, sizeof %d\n", 0x80000000 > 0,
        (int)sizeof(0x80000000));

    /* limites */
    printf("LONG_MAX %ld\n", LONG_MAX);
    printf("ULONG_MAX %lu\n", ULONG_MAX);
    printf("INT_MAX %d UINT_MAX %u\n", INT_MAX, UINT_MAX);

    /* arithmetica insignata: revolutio definita, latitudine hospitis */
    altum = unum << 31;
    printf("1UL << 31 = %lu\n", altum);
    printf("bis: %lu\n", bis(altum));
    printf("bis bis: %lu\n", bis(bis(altum)));
    altum = (unum << gradus) * (unum << gradus);
    printf("(1UL << 20) quadratum = %lu\n", altum);
    printf("ULONG_MAX + 1 = %lu\n", ULONG_MAX + unum);
    printf("(unsigned long)-1 >> 28 = %lu\n", ((unsigned long)-1) >> 28);

    /* long signatum intra limites omnium hospitum */
    longum = 2147483647L;
    printf("long: %ld, dimidium %ld, negatum %ld\n", longum,
        longum / 2, -longum);
    printf("long per int: %ld\n", longum / 65536 * 3);

    /* strtol ultra limitem: LONG_MAX hospitis */
    printf("strtol(9999999999) = %ld\n",
        strtol("9999999999", (char**)0, 10));
    printf("strtoul(4294967295) = %lu\n",
        strtoul("4294967295", (char**)0, 10));

    /* dispositiones structurarum */
    printf("par_longum: %d, l ad %d\n", (int)sizeof(struct par_longum),
        (int)offsetof(struct par_longum, l));
    printf("par_mensura: %d, n ad %d\n",
        (int)sizeof(struct par_mensura),
        (int)offsetof(struct par_mensura, n));
    printf("mixta: %d, b ad %d, p ad %d, d ad %d\n",
        (int)sizeof(struct mixta), (int)offsetof(struct mixta, b),
        (int)offsetof(struct mixta, p), (int)offsetof(struct mixta, d));
    printf("campi_longi: %d, s ad %d\n",
        (int)sizeof(struct campi_longi),
        (int)offsetof(struct campi_longi, s));

    /* differentia monstratorum et acies longorum */
    {
        long  acies[4];
        long* finis = &acies[4];

        acies[0] = 1; acies[1] = 2; acies[2] = 3; acies[3] = 4;
        printf("acies: %d octeti, differentia %d, summa %ld\n",
            (int)sizeof(acies), (int)(finis - acies),
            acies[0] + acies[1] + acies[2] + acies[3]);
        printf("octeti inter: %d\n",
            (int)((char*)finis - (char*)acies));
    }
    return 0;
}
