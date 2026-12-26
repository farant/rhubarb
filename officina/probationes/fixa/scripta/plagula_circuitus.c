/* plagula_circuitus.c - scriptum paris (officina M6 II.8): vita
 * plagulae tota per bibliothecam C solam - scribere, legere,
 * addere, quaerere, stat, renominare, delere. Effusio nativa et
 * interpretata OCTETIM eadem esse debet (officina/scripta_paria.sh).
 * Via sub officina/build/ (CWD = radix repositorii). */

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#define VIA_PRIMA   "officina/build/scripta_paria_circuitus.tmp"
#define VIA_ALTERA  "officina/build/scripta_paria_circuitus.alt"

static long
octetos_numerare (const char* via)
{
    FILE* plagula = fopen(via, "rb");
    long  numerus = 0;
    int   littera;

    if (plagula == NULL)
    {
        return -1;
    }
    while ((littera = fgetc(plagula)) != EOF)
    {
        numerus++;
    }
    fclose(plagula);
    return numerus;
}

int
main (void)
{
    struct stat  status;
    FILE*        plagula;
    char         sedes[64];
    long         locus;
    size_t       lecta;
    int          k;

    remove(VIA_PRIMA);
    remove(VIA_ALTERA);

    /* scriptura binaria: tres lineae, LF nudum */
    plagula = fopen(VIA_PRIMA, "wb");
    if (plagula == NULL)
    {
        printf("aperire non potui\n");
        return 1;
    }
    for (k = 0; k < 3; k++)
    {
        fprintf(plagula, "linea %d\n", k);
    }
    locus = ftell(plagula);
    fclose(plagula);
    printf("post scripturam binariam: locus %ld, octeti %ld\n", locus,
        octetos_numerare(VIA_PRIMA));

    /* additio modo TEXTUS: finis lineae hospitis est */
    plagula = fopen(VIA_PRIMA, "a");
    fputs("addita\n", plagula);
    fclose(plagula);
    printf("post additionem textus: octeti %ld\n",
        octetos_numerare(VIA_PRIMA));

    /* stat: magnitudo eadem quam numeratio */
    if (stat(VIA_PRIMA, &status) != 0)
    {
        printf("stat defecit\n");
        return 2;
    }
    printf("stat: magnitudo %ld, aequalis %d\n", (long)status.st_size,
        (long)status.st_size == octetos_numerare(VIA_PRIMA));

    /* lectio per fread et fseek */
    plagula = fopen(VIA_PRIMA, "rb");
    memset(sedes, 0, sizeof(sedes));
    lecta = fread(sedes, 1, 7, plagula);
    printf("fread: %d octeti [%s]\n", (int)lecta, sedes);
    fseek(plagula, -3L, SEEK_END);
    locus = ftell(plagula);
    memset(sedes, 0, sizeof(sedes));
    lecta = fread(sedes, 1, 16, plagula);
    printf("cauda: %d octeti ab loco %ld, ultimus %d, feof %d\n",
        (int)lecta, locus, (int)sedes[lecta - 1], feof(plagula) != 0);
    rewind(plagula);
    if (fgets(sedes, (int)sizeof(sedes), plagula) != NULL)
    {
        printf("fgets: longitudo %d\n", (int)strlen(sedes));
    }
    fclose(plagula);

    /* renominare et delere */
    printf("rename: %d\n", rename(VIA_PRIMA, VIA_ALTERA));
    printf("vetus adest: %d, nova octeti %ld\n",
        octetos_numerare(VIA_PRIMA) >= 0, octetos_numerare(VIA_ALTERA));
    /* vocationes SEPARATAE: ordo argumentorum unius printf non
     * definitur */
    k = remove(VIA_ALTERA);
    printf("remove: %d\n", k);
    k = remove(VIA_ALTERA) != 0;
    printf("remove iterum defecit: %d\n", k);
    printf("stat absentis: %d\n", stat(VIA_ALTERA, &status) != 0);
    return 0;
}
